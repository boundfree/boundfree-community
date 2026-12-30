#include "ui/ica_workspace_launcher.h"

#include "acquisition/control/acquisition_controller.h"
#include "controller/eeg_separation_controller.h"
#include "controller/export_controller.h"
#include "controller/live_ica_controller.h"
#include "i18n/i18n_service.h"
#include "ui/eeg_separation_workspace.h"

#include <QAction>
#include <QDir>
#include <QEvent>
#include <QFileInfo>
#include <QKeySequence>
#include <QMainWindow>
#include <QMenuBar>
#include <QTemporaryDir>
#include <QUuid>

#include <algorithm>
#include <cmath>
#include <numeric>
#include <utility>

namespace bf {
namespace {
constexpr auto kFeature = "analysis.ica";
constexpr auto kRequired = "analysis.pro_required";
constexpr double kMinimumSeconds = 5.0;
constexpr double kMaximumSeconds = 120.0;

SignalRange longestSpan(const WaveformSlice& raw) {
    std::vector<int> channels(raw.data.size());
    std::iota(channels.begin(), channels.end(), 0);
    SignalRange result;
    // For equal lengths prefer the most recent segment.
    for (const auto& span : signalContinuousRanges(raw, channels))
        if (span.last - span.first >= result.last - result.first) result = span;
    return result;
}
}

IcaWorkspaceLauncher::IcaWorkspaceLauncher(QMainWindow* owner, QMenu* menu, I18nService* i18n,
    QString root, VersionInfo version, AcquisitionController* acquisition, ExportController* proAccess,
    std::function<WaveformSlice()> browserSource)
    : QObject(owner), owner_(owner), i18n_(i18n), root_(std::move(root)), version_(std::move(version)),
      acquisition_(acquisition), proAccess_(proAccess), browserSource_(std::move(browserSource)),
      entry_(menu->addAction(QString())) {
    entry_->setObjectName("eegOpenSeparation");
    connect(entry_, &QAction::triggered, this, &IcaWorkspaceLauncher::open);
    connect(menu, &QMenu::aboutToShow, this, &IcaWorkspaceLauncher::refreshEntitlement);
    connect(i18n_, &I18nService::languageChanged, this, &IcaWorkspaceLauncher::retranslate);
    connect(proAccess_, &ExportController::proLicenseChanged, this, &IcaWorkspaceLauncher::refreshEntitlement);
    connect(&entitlementTimer_, &QTimer::timeout, this, &IcaWorkspaceLauncher::refreshEntitlement);
    entitlementTimer_.setInterval(15000);
    refreshEntitlement();
}

IcaWorkspaceLauncher::~IcaWorkspaceLauncher() {
    if (window_) window_->removeEventFilter(this);
    delete window_;
    delete live_;
    delete exporter_;
    delete analysis_;
}

bool IcaWorkspaceLauncher::authorized() const {
    return proAccess_->hasProFeature(QString::fromLatin1(kFeature));
}

void IcaWorkspaceLauncher::refreshEntitlement() {
    const bool allowed = authorized();
    const bool losingAccess = !allowed && entry_->isEnabled();
    entry_->setEnabled(allowed);
    if (allowed && !entitlementTimer_.isActive()) entitlementTimer_.start();
    if (!allowed) {
        entitlementTimer_.stop();
        if (window_ && losingAccess) {
            window_->hide();
            cancelSnapshot();
            live_->stop();
            analysis_->clearSource();
        }
    }
    retranslate();
}

void IcaWorkspaceLauncher::retranslate() {
    const auto title = i18n_->text("app.ica.title");
    const auto pro = i18n_->text("error.analysis.pro_required");
    entry_->setText(entry_->isEnabled() ? title
        : i18n_->text("app.pro.locked_feature", {{"feature", title}}));
    entry_->setToolTip(entry_->isEnabled() ? QString() : pro);
    if (!window_) return;
    window_->setWindowTitle(title);
    window_->menuBar()->actions().first()->setText(i18n_->text("app.menu.file"));
    chooseFile_->setText(i18n_->text("app.separation.open"));
    teaching_->setText(i18n_->text("app.separation.open_teaching"));
    useBrowser_->setText(i18n_->text("app.ica.use_browser"));
}

void IcaWorkspaceLauncher::open() {
    refreshEntitlement();
    if (!entry_->isEnabled()) return;
    if (!window_) createWindow();
    workspace_->setDarkTheme(dark_);
    refreshDevice();
    window_->show();
    window_->raise();
    window_->activateWindow();
}

void IcaWorkspaceLauncher::setDarkTheme(bool dark) {
    dark_ = dark;
    if (workspace_) workspace_->setDarkTheme(dark);
}

bool IcaWorkspaceLauncher::eventFilter(QObject* watched, QEvent* event) {
    if (watched == window_ && event->type() == QEvent::Hide) live_->stop();
    return QObject::eventFilter(watched, event);
}

void IcaWorkspaceLauncher::createWindow() {
    window_ = new QMainWindow(owner_, Qt::Window);
    window_->setObjectName("eegIcaWindow");
    window_->setAttribute(Qt::WA_WindowPropagation);
    window_->menuBar()->setNativeMenuBar(false);
    window_->resize(1150, 760);
    analysis_ = new EegSeparationController(root_, version_, this);
    exporter_ = new ExportController(root_, version_, this);
    live_ = new LiveIcaController(acquisition_, this);
    analysis_->setEntitlementCheck([this] { return authorized(); });
    live_->setEntitlementCheck([this] { return authorized(); });
    workspace_ = new EegSeparationWorkspace(analysis_, i18n_, window_);
    window_->setCentralWidget(workspace_);
    window_->installEventFilter(this);
    auto* input = window_->menuBar()->addMenu(QString());
    chooseFile_ = input->addAction(QString());
    chooseFile_->setShortcut(QKeySequence::Open);
    teaching_ = input->addAction(QString());
    teaching_->setObjectName("openTeachingRecording");
    useBrowser_ = input->addAction(QString());
    connect(chooseFile_, &QAction::triggered, workspace_, &EegSeparationWorkspace::chooseSource);
    connect(teaching_, &QAction::triggered, workspace_, &EegSeparationWorkspace::openTeachingSource);
    connect(useBrowser_, &QAction::triggered, this, &IcaWorkspaceLauncher::useBrowserSource);
    workspace_->inputActionsChanged = [this] {
        const bool canChange = workspace_->canChangeInput();
        for (auto* action : {chooseFile_, teaching_, useBrowser_}) action->setEnabled(canChange);
    };
    workspace_->deviceSnapshotRequested = [this](const QString& stream) { readDevice(stream); };
    workspace_->inputCancellationRequested = [this] { cancelSnapshot(); };
    workspace_->liveToggleRequested = [this] {
        if (live_->isActive()) live_->stop();
        else if (analysis_->isConfirmed()) live_->start(analysis_->output(), analysis_->labels());
    };
    connect(live_, &LiveIcaController::activeChanged, workspace_, &EegSeparationWorkspace::setLiveActive);
    connect(live_, &LiveIcaController::frameReady, workspace_, &EegSeparationWorkspace::setLiveFrame);
    connect(live_, &LiveIcaController::failed, workspace_, &EegSeparationWorkspace::showInputError);
    connect(analysis_, &EegSeparationController::resultChanged, this, [this] { live_->stop(); refreshDevice(); });
    connect(analysis_, &EegSeparationController::labelsChanged, this, [this] { live_->setLabels(analysis_->labels()); });
    connect(analysis_, &EegSeparationController::stateChanged, this, [this] {
        if (analysis_->isBusy()) live_->stop();
    });
    connect(acquisition_, &AcquisitionController::stateChanged, this, &IcaWorkspaceLauncher::refreshDevice);
    collectTimer_.setSingleShot(true);
    collectTimer_.setInterval(500);
    connect(&collectTimer_, &QTimer::timeout, this, [this] {
        if (pending_) acquisition_->requestRawSignalWindow(request_, collectStream_);
    });
    connect(acquisition_, &AcquisitionController::rawSignalWindowReady, this,
        [this](quint64 id, const WaveformSlice& raw) {
            if (!pending_ || id != request_) return;
            if (raw.sourceId != deviceSource_) {
                failSnapshot(makeError("signal.no_samples"));
                return;
            }
            const auto span = longestSpan(raw);
            const double seconds = raw.fs > 0.0 ? (span.last - span.first) / raw.fs : 0.0;
            if (seconds < kMinimumSeconds && collectClock_.elapsed() < 30000) {
                workspace_->setInputProgress(seconds);
                collectTimer_.start();
            } else {
                writeSnapshot(raw, acquisition_->snapshot().deviceName);
            }
        });
    connect(acquisition_, &AcquisitionController::rawSignalWindowFailed, this, [this](quint64 id, const AppError& error) {
        if (pending_ && id == request_) failSnapshot(error);
    });
    connect(exporter_, &ExportController::completed, this, [this](const SidecarExportResult& result) {
        const bool current = pending_ && exportRequest_ == request_;
        pending_ = false;
        workspace_->setInputPending(false);
        if (!current) return;
        if (!deviceSource_.isEmpty() && (deviceSource_ != acquisition_->signalSourceId() ||
            acquisition_->snapshot().connection != DeviceConnectionState::Connected)) {
            workspace_->showInputError(makeError("signal.no_samples"));
        } else {
            analysis_->openSource(result.path, {}, true);
        }
    });
    connect(exporter_, &ExportController::failed, this, [this](const AppError& error) {
        const bool current = pending_ && exportRequest_ == request_;
        pending_ = false;
        workspace_->setInputPending(false);
        if (current) workspace_->showInputError(error);
    });
    retranslate();
}

void IcaWorkspaceLauncher::refreshDevice() {
    const auto state = acquisition_->snapshot();
    const bool connected = state.connection == DeviceConnectionState::Connected;
    workspace_->setDeviceInput(state.deviceName, acquisition_->signalStreams(), connected && state.samples > 0);
    const auto model = analysis_->output();
    const bool compatible = connected && state.acquisition == DeviceAcquisitionState::Streaming &&
        model && liveIcaModelCompatible(*model, acquisition_->signalSourceId());
    workspace_->setLiveAvailable(compatible);
    if (live_->isActive() && !compatible) live_->stop();
}

bool IcaWorkspaceLauncher::beginSnapshot() {
    if (!authorized()) {
        refreshEntitlement();
        return false;
    }
    if (!workspace_->canChangeInput() || exporter_->isBusy()) return false;
    ++request_;
    pending_ = true;
    workspace_->setInputPending(true);
    return true;
}

void IcaWorkspaceLauncher::readDevice(const QString& stream) {
    if (!beginSnapshot()) return;
    collectStream_ = stream;
    deviceSource_ = acquisition_->signalSourceId();
    collectClock_.start();
    acquisition_->requestRawSignalWindow(request_, stream);
}

void IcaWorkspaceLauncher::useBrowserSource() {
    if (!beginSnapshot()) return;
    deviceSource_.clear();
    const auto raw = browserSource_();
    if (raw.data.empty()) {
        failSnapshot(makeError("signal.no_samples"));
        return;
    }
    writeSnapshot(raw, QFileInfo(raw.sourceId).fileName());
}

void IcaWorkspaceLauncher::writeSnapshot(const WaveformSlice& raw, const QString& name) {
    if (!authorized()) { failSnapshot(makeError(kRequired)); return; }
    if (raw.displayOnly || raw.processed || !std::isfinite(raw.fs) || raw.fs <= 0) {
        failSnapshot(makeError("signal.invalid_window"));
        return;
    }
    if (raw.unit == "mixed") { failSnapshot(makeError("signal.incompatible_units")); return; }
    const auto span = longestSpan(raw);
    const double seconds = (span.last - span.first) / raw.fs;
    if (seconds < kMinimumSeconds) { failSnapshot(makeError("signal.insufficient_continuous_data")); return; }
    if (!snapshots_) snapshots_ = std::make_unique<QTemporaryDir>(QDir::tempPath() + "/boundfree-ica-XXXXXX");
    if (!snapshots_->isValid()) { failSnapshot(makeError("signal.invalid_window")); return; }
    const double end = span.start + seconds;
    const double start = end - std::min(seconds, kMaximumSeconds);
    auto snapshot = signalWindowRange(raw, start, end);
    snapshot.sampleTimes.clear();
    const auto path = snapshots_->filePath(QUuid::createUuid().toString(QUuid::WithoutBraces) + ".h5");
    const QJsonObject provenance{
        {"signal_metadata", snapshot.metadata}, {"source_id", snapshot.sourceId}, {"source_name", name},
        {"stream_id", snapshot.streamId}, {"simulated", snapshot.simulated},
        {"channel_ids", QJsonArray::fromStringList(snapshot.channelIds)},
        {"channel_units", QJsonArray::fromStringList(snapshot.channelUnits)},
        {"source_start_seconds", start}, {"source_end_seconds", end},
        {"input_precision", "float32_projection"}, {"signal_role", "original_analysis_snapshot"},
    };
    exportRequest_ = request_;
    if (!exporter_->exportSignalAsync(snapshot, path, {}, provenance))
        failSnapshot(makeError("signal.invalid_window"));
}

void IcaWorkspaceLauncher::failSnapshot(const AppError& error) {
    cancelSnapshot();
    workspace_->showInputError(error);
}

void IcaWorkspaceLauncher::cancelSnapshot() {
    ++request_;
    pending_ = false;
    collectTimer_.stop();
    workspace_->setInputPending(exporter_->isBusy());
}
}  // namespace bf
