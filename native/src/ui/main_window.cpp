#include "ui/fluent_controls.h"
#include "ui/floating_parameter_panel.h"
#include "ui/paper_icons.h"
#include "ui/workspace_splitter.h"
#include "ui/main_window.h"
#include "acquisition/control/acquisition_view.h"
#include "ui/preset_spin_box.h"
#include "ui/analysis_panel.h"
#include "ui/resource_usage_widget.h"
#include "ui/record_metadata_dialog.h"
#include "ui/export_segment_dialog.h"
#include "ui/export_settings_widget.h"
#include "ui/video_dock.h"
#include "ui/help_center.h"
#include "ui/ica_workspace_launcher.h"
#include "ui/app_wordmark.h"
#include "ui/workbench_typography.h"
#include "ui/collapsible_panel.h"

#include "render/processing_view_state.h"
#include "render/waveform_slice.h"
#include "render/signal_processor.h"

#include <QActionGroup>
#include <QPalette>
#include <QCheckBox>
#include <QComboBox>
#include <QCloseEvent>
#include <QDoubleSpinBox>
#include <QFileDialog>
#include <QFormLayout>
#include <QFileInfo>
#include <QDesktopServices>
#include <QProcess>
#include <QDir>
#include <QUrl>
#include <QCoreApplication>
#include <QHBoxLayout>
#include <QJsonObject>
#include <QJsonArray>
#include <QJsonDocument>
#include <QKeySequence>
#include <QSignalBlocker>
#include <QScopedValueRollback>
#include <QHeaderView>
#include <QInputDialog>
#include <QIcon>
#include <QLineEdit>
#include <QMessageBox>
#include <QSpinBox>
#include <QMenuBar>
#include <QStatusBar>
#include <QStorageInfo>
#include <QResizeEvent>
#include <QSplitterHandle>
#include <QPainter>
#include <QEnterEvent>
#include <QMouseEvent>
#include <QTime>
#include <QStyle>
#include <QToolBar>
#include <QToolTip>
#include <QVBoxLayout>

#include <algorithm>
#include <cmath>
#include <utility>

namespace bf {
namespace {
class RecordingStatusLabel final : public QLabel {
public:
    explicit RecordingStatusLabel(QWidget* parent) : QLabel(parent) {
        setMinimumWidth(0);
        setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Preferred);
        setTextFormat(Qt::PlainText);
    }
    QSize minimumSizeHint() const override { return QSize(0, fontMetrics().height() + 2); }
    QSize sizeHint() const override { return QSize(QLabel::sizeHint().width(), fontMetrics().height() + 2); }
protected:
    void paintEvent(QPaintEvent*) override {
        QPainter painter(this);
        painter.setFont(font()); painter.setPen(palette().color(QPalette::WindowText));
        painter.drawText(contentsRect(), Qt::AlignLeading | Qt::AlignVCenter | Qt::TextSingleLine,
            fontMetrics().elidedText(text(), Qt::ElideMiddle, std::max(0, contentsRect().width())));
    }
};
}
MainWindow::MainWindow(const VersionInfo& version, I18nService* i18n, const QString& repoRoot, QWidget* parent)
    : QMainWindow(parent), version_(version), repoRoot_(repoRoot), i18n_(i18n) {
    QCoreApplication::setApplicationVersion(version.version);
    applyWorkbenchTypography(i18n_->locale());
    initializeWorkbenchTheme();
    setFont(workbenchFont());
    setMenuBar(new fluent::menus_toolbars::FluentMenuBar(this));
    menuBar()->setStyleSheet(QStringLiteral("QMenuBar { font-weight: bold; }"));
    setWindowIcon(QIcon(QStringLiteral(":/branding/app_icon.png")));
    centralStack_ = new QStackedWidget(this);
    centralStack_->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Ignored);
    centralStack_->setMinimumSize(240, 180);
    emptyPage_ = new QWidget(centralStack_);
    emptyPage_->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Ignored);
    auto* emptyLayout = new QVBoxLayout(emptyPage_);
    emptyLayout->setAlignment(Qt::AlignCenter);
    const auto wordmarkText = i18n_->text("app.brand.wordmark");
    welcomeWordmark_ = new AppWordmark(wordmarkText, AppWordmark::Placement::Welcome, emptyPage_);
    centralLabel_ = new QLabel(emptyPage_);
    centralLabel_->setAlignment(Qt::AlignCenter);
    centralLabel_->setFont(workbenchHeadingFont());
    openButton_ = new ActionButton(emptyPage_);
    openButton_->setProperty("devicePrimary", true);
    openButton_->setMinimumWidth(140);
    emptyLayout->addWidget(welcomeWordmark_, 0, Qt::AlignCenter);
    emptyLayout->addSpacing(12);
    emptyLayout->addWidget(centralLabel_, 0, Qt::AlignCenter);
    emptyLayout->addWidget(openButton_, 0, Qt::AlignCenter);
    waveformWidget_ = new WaveformWidget(this);
    centralStack_->addWidget(emptyPage_);
    centralStack_->addWidget(waveformWidget_);
    waveformWidget_->setMinimumSize(240, 180);
    // Keep the menu bar inside the Qt widget hierarchy on Windows so palette,
    // stylesheet and action geometry are deterministic.
    menuBar()->setNativeMenuBar(false);
    menuBar()->setAttribute(Qt::WA_StyledBackground, true);
    menuBar()->setCornerWidget(new AppWordmark(wordmarkText, AppWordmark::Placement::MenuBar, menuBar()),
                               Qt::TopRightCorner);

    buildBrowserControls();
    buildProcessingControls();
    buildAnalysisDock();
    buildPlaybackControls();
    buildMarkerPage();
    buildRecordControls();
    buildFixedWorkspace();
    connect(waveformWidget_, &WaveformWidget::timeZoomRequested, this, [this](int steps, double anchor) {
        if (deviceWaveformActive_) { deviceWorkspace_->zoomViewTime(steps, anchor); return; }
        if (!hasCurrentFile_ || openingFile_ || playbackPanel_->isProgressSliderDown()) return;
        const auto range = waveformWidget_->timeRange();
        const double seconds = std::clamp(std::round((range.second - range.first) * std::pow(1.25, -steps) * 100) / 100,
            timeWindowSpin_->minimum(), timeWindowSpin_->maximum());
        if (std::abs(seconds - (range.second - range.first)) < 1e-9) return;
        setFileViewport(range.first + anchor * (range.second - range.first - seconds), seconds);
    });
    connect(waveformWidget_, &WaveformWidget::viewPanRequested, this, [this](double seconds) {
        if (deviceWaveformActive_) { deviceWorkspace_->panView(seconds); return; }
        if (!hasCurrentFile_ || openingFile_ || playback_.isPlaying()) return;
        setFileViewport(waveformWidget_->timeRange().first - seconds, viewState_.windowSeconds);
    });
    connect(waveformWidget_, &WaveformWidget::pauseViewRequested, this, [this] {
        if (deviceWaveformActive_) deviceWorkspace_->toggleViewPause();
        else if (hasCurrentFile_ && !openingFile_) togglePlayback();
    });
    connect(waveformWidget_, &WaveformWidget::resetViewRequested, this, &MainWindow::resetWaveformView);
    // Build all top-level menus consecutively after toolbar/dock layout is
    // complete. This keeps their mouse regions in one stable QMenuBar layout.
    buildFileMenu();
    buildViewMenu();
    buildDeviceMenu();
    buildToolsMenu();
    buildLanguageMenu();
    buildThemeMenu();
    auto* helpMenu = HelpCenter::installMenu(this, i18n_, version_);
    helpMenu->addSeparator();
    auto* proActivation = helpMenu->addAction(i18n_->text("app.pro.activate"));
    proActivation->setObjectName("proActivationAction");
    connect(proActivation, &QAction::triggered, exportSettings_, [this] { exportSettings_->activatePro(this); });
    connect(i18n_, &I18nService::languageChanged, proActivation, [this, proActivation] {
        proActivation->setText(i18n_->text("app.pro.activate"));
    });
    // 订阅 I18nService 语言切换信号，统一刷新常驻 UI；避免在各回调里手工 retranslate。
    connect(i18n_, &I18nService::languageChanged, this, [this]() {
        applyWorkbenchTypography(i18n_->locale());
        retranslateUi();
    });
    recordUiTimer_.setInterval(500);
    connect(&recordUiTimer_, &QTimer::timeout, this, [this]() {
        if (recordController_ == nullptr || !recordController_->isActive()) return;
        recordBlinkVisible_ = !recordBlinkVisible_;
        recordAction_->setText((recordBlinkVisible_ ? QStringLiteral("● ") : QString()) + i18n_->text("app.record.stop"));
        const qint64 freeBytes = QStorageInfo(recordOutputDir_).bytesAvailable();
        const QString elapsed = QTime::fromMSecsSinceStartOfDay(static_cast<int>(recordElapsed_.elapsed() % 86400000)).toString("HH:mm:ss");
        statusBar()->showMessage(i18n_->text(
            freeBytes >= 0 && freeBytes < 500LL * 1024LL * 1024LL ? "app.record.low_disk" : "app.record.status",
            {{"elapsed", elapsed}, {"samples", lastRecordSummary_.samplesWritten}, {"dropped", lastRecordSummary_.sourceDroppedChunks + lastRecordSummary_.droppedChunks}}));
    });
    playbackTimer_.setInterval(25);
    connect(&playbackTimer_, &QTimer::timeout, this, &MainWindow::advancePlayback);
    connect(waveformWidget_, &WaveformWidget::markerRequested, this, &MainWindow::addMarkerAt);
    connect(openButton_, &QPushButton::clicked, this, &MainWindow::chooseFile);
    statusFileLabel_ = new QLabel(this);
    statusModeLabel_ = new QLabel(this);
    statusFileLabel_->setMinimumWidth(40);
    statusModeLabel_->setMinimumWidth(40);
    statusBar()->addPermanentWidget(statusFileLabel_);
    statusBar()->addPermanentWidget(statusModeLabel_);
    deviceStatusButton_ = new ActionButton(this);
    deviceStatusButton_->setObjectName("deviceGlobalStatus");
    deviceStatusButton_->hide();
    statusBar()->addPermanentWidget(deviceStatusButton_);
    recordingStatusLabel_ = new RecordingStatusLabel(statusBar());
    recordingStatusLabel_->setObjectName("deviceRecordingStatusBar");
    statusBar()->insertWidget(0, recordingStatusLabel_, 1);
    recordingStatusLabel_->hide();
    connect(statusBar(), &QStatusBar::messageChanged, this, [this](const QString& message) {
        recordingStatusLabel_->setVisible(recordingStatusVisible_ && message.isEmpty());
    });
    deviceWorkspace_->recordingStatusChanged = [this](const QString& message, bool visible) {
        const bool began = visible && !recordingStatusVisible_;
        recordingStatusVisible_ = visible;
        recordingStatusLabel_->setText(message);
        recordingStatusLabel_->setToolTip(message);
        recordingStatusLabel_->setAccessibleDescription(message);
        if (began && statusKey_ != "app.status.file_failed" && statusKey_ != "app.status.sidecar_failed")
            statusBar()->clearMessage();
        recordingStatusLabel_->setVisible(visible && statusBar()->currentMessage().isEmpty());
    };
    deviceWorkspace_->setLiveViewActive(deviceWaveformActive_);

    connect(deviceStatusButton_, &QPushButton::clicked, this, &MainWindow::showDeviceWaveform);
    connect(acquisitionController_, &AcquisitionController::stateChanged, this, &MainWindow::refreshDeviceStatus);
    connect(acquisitionController_, &AcquisitionController::logLocationRequested, this, [this](const QString& path) {
        bool opened = false;
        if (logLocationHandler_) opened = logLocationHandler_(path);
        else if (!path.isEmpty() && QFileInfo::exists(path)) {
#ifdef Q_OS_WIN
            if (QFileInfo(path).isFile()) {
                const auto explorer = QDir(qEnvironmentVariable("WINDIR", "C:/Windows")).filePath("explorer.exe");
                opened = QProcess::startDetached(explorer, {"/select,", QDir::toNativeSeparators(path)});
            } else opened = QDesktopServices::openUrl(QUrl::fromLocalFile(path));
#else
            opened = QDesktopServices::openUrl(QUrl::fromLocalFile(QFileInfo(path).isDir() ? path : QFileInfo(path).absolutePath()));
#endif
        }
        if (!opened) statusBar()->showMessage(i18n_->text("app.device.logs_unavailable", {{"path", path}}), 10000);
    });
    connect(acquisitionController_, &AcquisitionController::shutdownFinished, this, [this](bool success) {
        if (!deviceShutdownPending_) return;
        deviceShutdownPending_ = false;
        if (!success && QMessageBox::question(this, i18n_->text("app.device.exit_failed_title"),
                i18n_->text("app.device.exit_failed"), QMessageBox::Yes | QMessageBox::Cancel,
                QMessageBox::Cancel) != QMessageBox::Yes) return;
        deviceShutdownApproved_ = true;
        close();
    });
    resize(1280, 800);
    retranslateUi();
    // Apply theme only after menu titles/actions are translated, otherwise the
    // first QMenuBar items can stay blank under stylesheet on Windows.
    applyTheme(darkTheme_);
}

void MainWindow::refreshDeviceStatus() {
    if (!deviceStatusButton_ || !acquisitionController_) return;
    const auto view = acquisitionController_->snapshot();
    const bool warning = view.recording.state == CaptureRecordState::Failed || view.acquisition == DeviceAcquisitionState::Faulted;
    if (deviceLiveControls_) deviceLiveControls_->setVisible(deviceWaveformActive_ ||
        view.connection == DeviceConnectionState::Connected || acquisitionController_->hasActiveTasks() || warning ||
        view.recording.state == CaptureRecordState::Saved || view.recording.state == CaptureRecordState::Partial);
    deviceStatusButton_->setVisible((view.connection == DeviceConnectionState::Connected || acquisitionController_->hasActiveTasks() || warning) &&
        !deviceWaveformActive_);
    deviceStatusButton_->setText(i18n_->text(warning ? "app.device.global_warning" :
        view.recording.state == CaptureRecordState::Recording ? "app.device.global_recording" :
        view.recording.state == CaptureRecordState::Finalizing ? "app.device.global_saving" : "app.device.global_active"));
    deviceStatusButton_->setAccessibleName(deviceStatusButton_->text());
    const QString deviceErrorKey = QStringLiteral("error.") + view.error.code;
    if (deviceWaveformActive_) {
        statusFileLabel_->setText(view.deviceName);
        statusModeLabel_->setText(i18n_->text(view.connection == DeviceConnectionState::Faulted || view.acquisition == DeviceAcquisitionState::Faulted ?
            acquisitionFailureStatusKey(view) : view.connection != DeviceConnectionState::Connected ? "app.device.status_disconnected" :
            view.acquisition == DeviceAcquisitionState::Streaming ? view.simulated ? "app.device.status_streaming" : "app.device.status_streaming_live" : "app.device.status_idle"));
        statusBar()->showMessage(!view.error.code.isEmpty() ? i18n_->text(deviceErrorKey, view.error.params) : QString());
    }
}

void MainWindow::openDeviceConnections() {
    deviceWorkspace_->openConnections();
    deviceDialog_->show(); deviceDialog_->raise(); deviceDialog_->activateWindow();
}

void MainWindow::showDeviceWaveform() {
    if (!deviceWaveformActive_) {
        // Device and file browsing have one active source. Discard the old
        // file instead of keeping a second view/cache to restore later.
        cancelScrubPreview();
        if (closeFileHandler_) closeFileHandler_();
        if (recordController_ && recordController_->isActive()) recordController_->stop();
        currentFile_ = {}; rawWaveform_ = {}; hasCurrentFile_ = false;
        waveformWidget_->setSlice({}); waveformWidget_->clearTimeRange();
        openingFile_ = false; setLoading(false);
        playbackPrefetchPending_ = windowRequestPending_ = waitingForPlaybackData_ = false;
        playbackViewportActive_ = false; signalDurationSeconds_ = 0;
        playback_ = PlaybackState{};
        videoPanel_->clear();
        markerStore_.replaceFromEvents({});
        processingState_.clearAllChannelBandpass(); processingState_.perChannelNotch.clear();
        viewState_ = WaveformViewState{};
        const QSignalBlocker block(processingModeCombo_);processingModeCombo_->setCurrentIndex(1);
        viewState_=WaveformViewState{};viewState_.setWindowSeconds(2);
    }
    playback_.pause();playbackTimer_.stop();cancelScrubPreview();analysisPanel_->invalidate();syncVideoToPlayback();
    deviceWaveformActive_=true;setProperty("deviceWaveformActive",true);
    signalToolColumn_->show();
    parameterPanel_->setVisible(toggleChannelsAction_->isChecked());
    toggleAnalysisAction_->setChecked(true);
    updateAnalysisSidebar();
    videoDock_->hide();playbackBar_->hide();browserToolbar_->show();deviceLiveControls_->show();
    centralStack_->setCurrentWidget(waveformWidget_);
    for(auto* action:{toggleChannelsAction_,toggleAnalysisAction_,toggleVideoAction_})action->setEnabled(true);
    exportSegmentAction_->setEnabled(hasActiveSignal());openVideoAction_->setEnabled(true);recordAction_->setEnabled(true);
    refreshWaveformInteractions();
    deviceWorkspace_->setLiveViewActive(true);
    refreshSignalTools();refreshBrowserControls();refreshDeviceStatus();
    setWindowTitle(acquisitionController_->snapshot().deviceName+" — "+version_.productName+" "+version_.version);
}

void MainWindow::buildFixedWorkspace() {
    auto* root = new QWidget(this);
    auto* layout = new QVBoxLayout(root);
    layout->setContentsMargins(10, 8, 10, 4);
    layout->setSpacing(6);

    auto* workbench = new QWidget(root);
    auto* workbenchLayout = new QVBoxLayout(workbench);
    workbenchLayout->setContentsMargins(0, 0, 0, 0);
    auto* workspace = new WorkspaceSplitter(workbench);
    workbenchLayout->addWidget(workspace);
    signalWorkspaceSplitter_=workspace;
    workspace->setObjectName("eegWorkspaceSplitter");
    workspace->setChildrenCollapsible(false);
    signalToolColumn_ = new WorkspaceSplitter(Qt::Vertical, workspace);
    signalToolColumn_->setObjectName("eegToolColumn");
    signalToolColumn_->hide();
    auto* analysisSplit = new WorkspaceSplitter(Qt::Vertical, signalToolColumn_);
    analysisSplit->setObjectName("eegAnalysisSplitter");
    analysisSplit->hide(); // The complete data sidebar becomes visible after the first successful open.
    analysisSplit->setChildrenCollapsible(false);
    const auto fixedPanel = [](QDockWidget* panel, const char* name) {
        panel->setObjectName(name);
        panel->setFeatures(QDockWidget::NoDockWidgetFeatures);
        panel->setAllowedAreas(Qt::NoDockWidgetArea);
        panel->setTitleBarWidget(new QWidget(panel));
    };
    fixedPanel(channelDock_, "eegChannelPanel");
    fixedPanel(analysisDock_, "eegAnalysisPanel");
    analysisSplit->addWidget(analysisDock_);
    markerTable_->setMinimumHeight(60);
    markerTable_->setMaximumHeight(QWIDGETSIZE_MAX);
    markerPanel_->setHeaderVisible(false);
    analysisPanel_->addMarkerPage(markerPanel_);
    // Keep waveform browsing beside the analysis and shared signal tools.
    auto* signalPage = new QWidget(workspace);signalPage_=signalPage;signalAnalysisPane_=analysisSplit;
    signalPage->setObjectName("eegSignalPage");
    auto* signalLayout = new QVBoxLayout(signalPage);
    signalLayout->setContentsMargins(0, 0, 0, 0);
    signalLayout->setSpacing(6);
    signalLayout->addWidget(browserToolbar_);
    auto* captureControls = new ControlBar(signalPage); captureControls->setWrappedMinimum(true);
    captureBar_ = captureControls; captureBar_->setObjectName("captureReplayControls"); captureBar_->hide();
    captureStreamLabel_ = new QLabel(captureBar_);
    captureStreamCombo_ = new ChoiceBox(captureBar_); captureStreamCombo_->setObjectName("captureReplayStream");
    captureStreamCombo_->setSizeAdjustPolicy(QComboBox::AdjustToContents); captureStreamCombo_->setMinimumContentsLength(8);
    captureStreamLabel_->setBuddy(captureStreamCombo_);
    captureSummary_ = new QLabel(captureBar_); captureSummary_->setWordWrap(true); captureSummary_->setObjectName("captureReplaySummary");
    captureControls->addPair(captureStreamLabel_, captureStreamCombo_); captureControls->addWidget(captureSummary_);
    // Source details belong with channels, leaving the familiar waveform toolbar compact.
    processingPanel_->addSourceControls(captureBar_);
    captureControls->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Maximum);
    captureStreamCombo_->setSizeAdjustPolicy(QComboBox::AdjustToMinimumContentsLengthWithIcon);
    captureStreamCombo_->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Fixed);
    connect(captureStreamCombo_, &QComboBox::currentIndexChanged, this, [this] {
        if(deviceWaveformActive_) {
            liveStreamKey_=captureStreamCombo_->currentData().toString();liveRawSignal_={};liveProcessedSignal_={};
            acquisitionController_->cancelSignalWindow();liveReadElapsed_.invalidate();analysisPanel_->invalidate();return;
        }
        if (!isCaptureReplay() || !openCaptureHandler_ || openingFile_) return;
        const auto key = captureStreamCombo_->currentData().toString();
        if (key == currentFile_.session.capture.value("stream_key").toString()) return;
        const auto path = currentFile_.session.path;
        showFileOpenLoading(path); openCaptureHandler_(path, key);
    });
    // A dedicated dock host keeps the video attached to the waveform area.
    auto* signalDockHost = new QMainWindow(signalPage);
    signalDockHost->setWindowFlags(Qt::Widget);
    signalDockHost->setObjectName("eegSignalDockHost");
    signalDockHost->setAnimated(false);
    signalDockHost->setCentralWidget(centralStack_);
    buildVideoDock(signalDockHost);
    signalLayout->addWidget(signalDockHost, 1);
    workspace->addWidget(signalPage);
    workspace->addWidget(signalToolColumn_);
    workspace->setStretchFactor(0, 1);
    workspace->setStretchFactor(1, 0);
    workspace->setSizes({860, 420});
    auto* parameterDock = new QWidget(signalToolColumn_);
    parameterDock->setMinimumSize(250, 240);
    parameterDock->hide();
    signalToolColumn_->addWidget(analysisSplit);
    signalToolColumn_->addWidget(parameterDock);
    signalToolColumn_->setStretchFactor(0, 1);
    signalToolColumn_->setStretchFactor(1, 0);
    signalToolColumn_->setSizes({400, 310});
    parameterPanel_ = new FloatingParameterPanel(workbench, parameterDock, channelDock_);
    parameterPanel_->hide();
    compactSignalTabs_=new QTabWidget(workspace);compactSignalTabs_->setObjectName("signalCompactTools");
    compactSignalTabs_->setDocumentMode(true);compactSignalTabs_->setMinimumSize(240,180);compactSignalTabs_->hide();
    layout->addWidget(workbench, 1);
    playbackBar_ = new QFrame(root);
    playbackBar_->setObjectName("eegPlaybackBar");
    auto* playbackLayout = new QVBoxLayout(playbackBar_);
    playbackLayout->setContentsMargins(8, 4, 8, 4);
    playbackLayout->setSpacing(2);
    playbackLayout->addWidget(playbackToolbar_);
    playbackLayout->addWidget(progressRow_);
    layout->addWidget(playbackBar_);
    playbackBar_->hide();
    const QString resourceRoot = repoRoot_.isEmpty() ? QStringLiteral(BF_REPO_ROOT) : repoRoot_;
    acquisitionController_ = new AcquisitionController(resourceRoot, version_, this);
    deviceDialog_ = new QDialog(this, Qt::Window);
    deviceDialog_->setObjectName("deviceConnectionWindow"); deviceDialog_->resize(640, 480);
    deviceDialog_->setMinimumSize(600, 420);
    auto* connectionLayout = new QVBoxLayout(deviceDialog_); connectionLayout->setContentsMargins(0,0,0,0);
    deviceWorkspace_ = new DeviceWorkspace(acquisitionController_, i18n_, deviceDialog_, waveformWidget_);
    deviceWorkspace_->setProperty("appVersion", version_.version);
    connectionLayout->addWidget(deviceWorkspace_);
    deviceWorkspace_->signalChannelNames=[this]{return activeSignal().channelNames;};
    deviceWorkspace_->signalViewRequested=[this](double start,double end,bool frozen,int channel,double seconds){refreshLiveSignal(start,end,frozen,channel,seconds);};
    connect(acquisitionController_,&AcquisitionController::signalWindowReady,this,[this](const WaveformSlice& raw,const WaveformSlice& processed){
        if(!deviceWaveformActive_ || liveFrozen_)return;
        const bool changed=liveRawSignal_.sourceId!=raw.sourceId || liveRawSignal_.streamId!=raw.streamId || liveRawSignal_.channelNames!=raw.channelNames || liveRawSignal_.channelIds!=raw.channelIds || liveRawSignal_.channelUnits!=raw.channelUnits || liveRawSignal_.fs!=raw.fs;
        if(changed){analysisPanel_->invalidate();liveStreamKey_=raw.streamId;processingState_.clearAllChannelBandpass();
            processingState_.perChannelNotch.clear();processingPanel_->clearChannels();resetBrowserChannelSelections();
            const auto markerSource=raw.sourceId+"/"+raw.streamId;
            if(liveMarkerSource_!=markerSource){liveMarkerSource_=markerSource;markerStore_.replaceFromEvents({});}
        }
        const bool wasProcessed = waveformProcessed_;
        liveRawSignal_ = raw;
        liveProcessedSignal_ = processed;
        if(processed.data.empty()){liveProcessedSignal_=raw;waveformProcessed_=false;const QSignalBlocker block(waveformDataCombo_);waveformDataCombo_->setCurrentIndex(0);}
        if(changed || waveformProcessed_ != wasProcessed){refreshSignalTools();analysisPanel_->refreshInputControls();refreshBrowserControls();}
        displayLiveSignal();
        analysisPanel_->requestRefresh(true);
    });
    connect(acquisitionController_,&AcquisitionController::signalWindowFailed,this,[this](const AppError& error){
        if (deviceWaveformActive_)
            statusBar()->showMessage(i18n_->text(QString("error.%1").arg(error.code)), 5000);
    });
    deviceWorkspace_->liveRequested = [this] { showDeviceWaveform(); deviceDialog_->hide(); };
    deviceWorkspace_->connectionsRequested = [this] { openDeviceConnections(); };
    deviceWorkspace_->captureOpenRequested = [this](const QString& path) { openPathForBrowser(path); };
    deviceLiveControls_ = deviceWorkspace_->takeLiveControls();
    // Keep transport actions below the three-column workbench, like file playback.
    deviceLiveControls_->setProperty("sharedDeviceControls", true);
    deviceLiveControls_->hide();
    auto* workspaceRoot = new QWidget(this);
    auto* workspaceLayout = new QVBoxLayout(workspaceRoot);
    workspaceLayout->setContentsMargins(0, 0, 0, 0);
    workspaceLayout->setSpacing(0);
    workspaceLayout->addWidget(root, 1);
    workspaceLayout->addWidget(deviceLiveControls_);
    deviceWorkspace_->viewControlsOverride = [this]() -> std::optional<DeviceWorkspace::ViewControls> {
        if (!deviceWaveformActive_ && hasCurrentFile_)
            return DeviceWorkspace::ViewControls{!playback_.isPlaying(), !openingFile_,
                i18n_->text(playback_.isPlaying() ? "app.playback.pause" : "app.playback.play"),
                i18n_->text(playback_.isPlaying() ? "app.status.mode.playback" : "app.device.view_paused"),
                i18n_->text("app.browser.view_hint"), true};
        return std::nullopt;
    };
    deviceWorkspace_->pauseViewOverride = [this] {
        if (deviceWaveformActive_ || !hasCurrentFile_) return false;
        togglePlayback();
        return true;
    };
    deviceWorkspace_->resetViewOverride = [this] {
        if (deviceWaveformActive_ || !hasCurrentFile_) return false;
        resetWaveformView();
        return true;
    };
    deviceWorkspace_->viewHelpOverride = [this] {
        if (deviceWaveformActive_ || !hasCurrentFile_) return false;
        QToolTip::showText(QCursor::pos(), i18n_->text("app.browser.view_hint"), waveformWidget_);
        return true;
    };
    setCentralWidget(workspaceRoot);
}

void MainWindow::resizeEvent(QResizeEvent* event){QMainWindow::resizeEvent(event);updateSignalWorkspaceLayout();}
void MainWindow::updateSignalWorkspaceLayout(){
    if(!compactSignalTabs_ || !signalWorkspaceSplitter_)return;
    compactSignalTabs_->setTabText(0,i18n_->text("app.workspace.waveform"));
    compactSignalTabs_->setTabText(1,i18n_->text("app.analysis.panel"));
    const bool compact = width() < 1000;
    if (compact == compactSignalLayout_) return;
    compactSignalLayout_ = compact;
    if (compact) {
        compactSignalTabs_->addTab(signalPage_, i18n_->text("app.workspace.waveform"));
        compactSignalTabs_->addTab(signalAnalysisPane_, i18n_->text("app.analysis.panel"));
        compactSignalTabs_->setTabVisible(1, !analysisDock_->isHidden());
        compactSignalTabs_->show();
        compactSignalTabs_->setCurrentIndex(0);
    } else {
        while (compactSignalTabs_->count()) compactSignalTabs_->removeTab(0);
        signalWorkspaceSplitter_->insertWidget(0, signalPage_);
        signalToolColumn_->insertWidget(0, signalAnalysisPane_);
        signalToolColumn_->setStretchFactor(0, 1);
        signalToolColumn_->setStretchFactor(1, 0);
        signalToolColumn_->setSizes({400, 310});
        compactSignalTabs_->hide();
        signalPage_->show();
        signalAnalysisPane_->setVisible(!analysisDock_->isHidden());
    }
    signalWorkspaceSplitter_->insertWidget(0, compact ? compactSignalTabs_ : signalPage_);
    signalWorkspaceSplitter_->insertWidget(1, signalToolColumn_);
    signalWorkspaceSplitter_->setStretchFactor(0, 1);
    signalWorkspaceSplitter_->setStretchFactor(1, 0);
    const int toolWidth = compact ? 280 : 420;
    signalWorkspaceSplitter_->setSizes({width() - toolWidth, toolWidth, 0});
}

void MainWindow::closeEvent(QCloseEvent* event) {
    if (deviceShutdownApproved_ || !acquisitionController_ || !acquisitionController_->hasActiveTasks()) {
        QMainWindow::closeEvent(event);
        return;
    }
    event->ignore();
    if (deviceShutdownPending_) return;
    if (QMessageBox::question(this, i18n_->text("app.device.exit_title"), i18n_->text("app.device.exit_confirm"),
            QMessageBox::Yes | QMessageBox::Cancel, QMessageBox::Cancel) != QMessageBox::Yes) return;
    deviceShutdownPending_ = true;
    acquisitionController_->requestShutdown();
}

void MainWindow::buildFileMenu() {
    fileMenu_ = new fluent::menus_toolbars::FluentMenu(i18n_->text("app.menu.file"), menuBar());
    fileMenu_->setObjectName("fileMenu");
    menuBar()->addMenu(fileMenu_);
    openAction_ = fileMenu_->addAction(style()->standardIcon(QStyle::SP_DialogOpenButton), QString());
    openAction_->setObjectName("openCurrentWorkspaceFile");
    openAction_->setShortcut(QKeySequence::Open);
    connect(openAction_, &QAction::triggered, this, &MainWindow::chooseFile);
    openCaptureAction_ = fileMenu_->addAction(QString()); openCaptureAction_->setObjectName("openCaptureRecording");
    connect(openCaptureAction_, &QAction::triggered, this, &MainWindow::chooseCapture);
    openVideoAction_ = fileMenu_->addAction(QString());
    openVideoAction_->setShortcut(QKeySequence(Qt::CTRL | Qt::SHIFT | Qt::Key_O));
    connect(openVideoAction_, &QAction::triggered, this, &MainWindow::chooseVideo);
    fileMenu_->addSeparator();
    exportSegmentAction_ = fileMenu_->addAction(QString());
    exportSegmentAction_->setObjectName("fileExportAction");
    connect(exportSegmentAction_, &QAction::triggered, this, &MainWindow::exportSegment);
    exportSettings_ = new ExportSettingsWidget(i18n_, exportController_, this);
    exportSettings_->hide();
    fileMenu_->addSeparator();
    quitAction_ = fileMenu_->addAction(style()->standardIcon(QStyle::SP_DialogCloseButton), QString());
    quitAction_->setShortcut(QKeySequence::Quit);
    connect(quitAction_, &QAction::triggered, this, &QWidget::close);
}

void MainWindow::buildDeviceMenu() {
    deviceMenu_ = new fluent::menus_toolbars::FluentMenu(i18n_->text("app.menu.device"), menuBar());
    menuBar()->addMenu(deviceMenu_);
    deviceMenu_->setObjectName("deviceMenu");
    deviceManageAction_ = deviceMenu_->addAction(i18n_->text("app.device.connections"));
    deviceManageAction_->setObjectName("deviceManageConnections");
    connect(deviceManageAction_, &QAction::triggered, this, &MainWindow::openDeviceConnections);
    deviceOpenLogsAction_ = deviceMenu_->addAction(i18n_->text("app.device.open_logs"));
    deviceOpenLogsAction_->setObjectName("deviceOpenLogsAction");
    connect(deviceOpenLogsAction_, &QAction::triggered, acquisitionController_, &AcquisitionController::requestOpenLogs);
}

void MainWindow::buildToolsMenu() {
    auto* toolsMenu = new fluent::menus_toolbars::FluentMenu(i18n_->text("app.menu.tools"), menuBar());
    toolsMenu->setObjectName("toolsMenu");
    menuBar()->addMenu(toolsMenu);
    waveformPreviewAction_ = toolsMenu->addAction(i18n_->text("app.signal.preview_settings"));
    waveformPreviewAction_->setObjectName("eegWaveformPreviewAction");
    waveformPreviewAction_->setEnabled(false);

    const QString root = repoRoot_.isEmpty() ? QStringLiteral(BF_REPO_ROOT) : repoRoot_;
    icaLauncher_ = new IcaWorkspaceLauncher(this, toolsMenu, i18n_, root, version_,
        acquisitionController_, exportController_, [this] { return activeRawSignal(); });
    auto* sleepAnalysis = toolsMenu->addAction(QString());
    sleepAnalysis->setObjectName("eegSleepAnalysisAction");
    sleepAnalysis->setEnabled(false);

    auto* preview = new QDialog(this);
    preview->setObjectName("signalPreviewSettings");
    preview->setMinimumWidth(360);
    preview->resize(440, 250);
    auto* layout = new QVBoxLayout(preview);
    layout->addWidget(processingPanel_->buildReferenceWidget(preview));
    auto* form = new QFormLayout;
    form->setRowWrapPolicy(QFormLayout::WrapLongRows);
    form->setFieldGrowthPolicy(QFormLayout::AllNonFixedFieldsGrow);
    form->addRow(waveformDataLabel_, waveformDataCombo_);
    auto* executionLabel = new QLabel(preview);
    executionLabel->setBuddy(processingModeCombo_);
    form->addRow(executionLabel, processingModeCombo_);
    layout->addLayout(form);
    auto* filteringHint = new QLabel(preview);
    filteringHint->setObjectName("signalFilteringHint");
    filteringHint->setTextFormat(Qt::PlainText);
    filteringHint->setWordWrap(true);
    layout->addWidget(filteringHint);
    layout->addStretch(1);
    auto* close = new ActionButton(preview);
    layout->addWidget(close, 0, Qt::AlignRight);
    connect(close, &QPushButton::clicked, preview, &QDialog::close);

    const auto updateHint = [this, filteringHint] {
        const auto text = i18n_->text(processingModeCombo_->currentIndex() == 1
            ? "app.signal.causal_mode_hint" : "app.signal.offline_mode_hint");
        filteringHint->setText(text);
        processingModeCombo_->setToolTip(text);
        processingModeCombo_->setAccessibleDescription(text);
    };
    connect(processingModeCombo_, &QComboBox::currentIndexChanged, filteringHint, updateHint);
    const auto retranslate = [this, toolsMenu, preview, sleepAnalysis, executionLabel, close, updateHint] {
        toolsMenu->setTitle(i18n_->text("app.menu.tools"));
        sleepAnalysis->setText(i18n_->text("app.pro.locked_feature", {{"feature", i18n_->text("app.sleep.title")}}));
        const auto title = i18n_->text("app.signal.preview_settings");
        waveformPreviewAction_->setText(title);
        preview->setWindowTitle(title);
        executionLabel->setText(i18n_->text("app.signal.execution_mode"));
        close->setText(i18n_->text("app.help.close"));
        updateHint();
    };
    connect(i18n_, &I18nService::languageChanged, preview, retranslate);
    retranslate();
    connect(waveformPreviewAction_, &QAction::triggered, preview, [preview] {
        preview->show();
        preview->raise();
        preview->activateWindow();
    });
}

void MainWindow::buildLanguageMenu() {
    languageMenu_ = new fluent::menus_toolbars::FluentMenu(i18n_->text("app.menu.language"), menuBar());
    menuBar()->addMenu(languageMenu_);
    // 语言选项互斥；stable 菜单仅展示 supportedLocales（zh_CN/en_US/ja_JP/zh_TW），
    // pseudo 与非 stable locale 不在此列表，不暴露给用户。
    languageGroup_ = new QActionGroup(this);
    languageGroup_->setExclusive(true);
    const QStringList locales = i18n_->supportedLocales();
    for (const QString& locale : locales) {
        auto* action = languageMenu_->addAction(QString());
        action->setCheckable(true);
        action->setActionGroup(languageGroup_);
        action->setData(locale);
        // 用户菜单切换走持久化 setLocale；失败时保留当前语言，不产生半切换状态。
        // languageChanged 信号会统一触发 retranslateUi，此处不再手工刷新。
        QObject::connect(action, &QAction::triggered, this, [this, locale]() {
            if (locale == i18n_->locale()) {
                return;
            }
            QString error;
            if (!i18n_->setLocale(locale, &error)) {
                // 切换失败：恢复原选中项，避免勾选状态与实际语言不一致。
                QSignalBlocker block(languageGroup_);
                for (QAction* a : languageActions_) {
                    a->setChecked(a->data().toString() == i18n_->locale());
                }
                qWarning("语言切换失败 locale=%s err=%s",
                         qPrintable(locale), qPrintable(error));
            }
        });
        languageActions_.append(action);
    }
}

void MainWindow::buildViewMenu() {
    viewMenu_ = new fluent::menus_toolbars::FluentMenu(i18n_->text("app.menu.view"), menuBar());
    menuBar()->addMenu(viewMenu_);
    toggleChannelsAction_ = viewMenu_->addAction(QString());
    toggleChannelsAction_->setObjectName("eegToggleChannels");
    toggleAnalysisAction_ = viewMenu_->addAction(QString());
    toggleAnalysisAction_->setObjectName("eegToggleAnalysis");
    toggleVideoAction_ = viewMenu_->addAction(QString());
    toggleVideoAction_->setObjectName("eegToggleVideo");
    auto wireToggle = [this](QAction* action, QDockWidget* dock) {
        action->setCheckable(true);
        action->setChecked(!dock->isHidden());
        action->setEnabled(hasCurrentFile_);
        connect(action, &QAction::triggered, dock, &QDockWidget::setVisible);
        connect(dock, &QDockWidget::visibilityChanged, action, &QAction::setChecked);
    };
    toggleChannelsAction_->setCheckable(true);
    toggleChannelsAction_->setChecked(true);
    toggleChannelsAction_->setEnabled(hasCurrentFile_);
    connect(toggleChannelsAction_, &QAction::triggered, parameterPanel_, &QWidget::setVisible);
    toggleAnalysisAction_->setCheckable(true);
    toggleAnalysisAction_->setEnabled(hasCurrentFile_);
    connect(toggleAnalysisAction_, &QAction::triggered, this, [this](bool visible) {
        updateAnalysisSidebar();
        if (visible) analysisPanel_->requestRefresh();
        else analysisPanel_->invalidate();
    });
    wireToggle(toggleVideoAction_, videoDock_);
}

void MainWindow::updateAnalysisSidebar() {
    const bool visible = toggleAnalysisAction_->isChecked();
    analysisDock_->setVisible(visible);
    if (compactSignalLayout_) compactSignalTabs_->setTabVisible(1, visible);
    else signalAnalysisPane_->setVisible(visible);
}

void MainWindow::buildThemeMenu() {
    themeMenu_ = new fluent::menus_toolbars::FluentMenu(i18n_->text("app.menu.theme"), menuBar());
    menuBar()->addMenu(themeMenu_);
    themeGroup_ = new QActionGroup(this);
    themeGroup_->setExclusive(true);
    lightThemeAction_ = themeMenu_->addAction(QString());
    lightThemeAction_->setCheckable(true);
    darkThemeAction_ = themeMenu_->addAction(QString());
    darkThemeAction_->setCheckable(true);
    themeGroup_->addAction(lightThemeAction_);
    themeGroup_->addAction(darkThemeAction_);
    lightThemeAction_->setChecked(true);
    connect(lightThemeAction_, &QAction::triggered, this, [this]() { applyTheme(false); });
    connect(darkThemeAction_, &QAction::triggered, this, [this]() { applyTheme(true); });
    // Do not applyTheme here: menu titles are still empty until retranslateUi().
}

void MainWindow::applyTheme(bool dark) {
    fluent::FluentElement::setTheme(dark ? fluent::FluentElement::Dark : fluent::FluentElement::Light);
    darkTheme_ = dark;
    previousWindowAction_->setIcon(paperIcon(PaperIcon::Previous, dark));
    nextWindowAction_->setIcon(paperIcon(PaperIcon::Next, dark));
    playAction_->setIcon(paperIcon(playback_.isPlaying() ? PaperIcon::Pause : PaperIcon::Play, dark));
    parameterPanel_->setDarkTheme(dark);
    const QPalette palette = fluentPalette();
    openButton_->setIcon(paperIcon(PaperIcon::Folder, dark));
    setPalette(palette);
    for (QWidget* child : findChildren<QWidget*>()) {
        // Palette propagation is enough. Forcing autoFillBackground on every
        // descendant breaks QMenuBar action painting on Windows.
        child->setAutoFillBackground(false);
        child->setPalette(palette);
    }
    setStyleSheet(nativeFluentStyle());
    const QString arrowTone = dark ? QStringLiteral("light") : QStringLiteral("dark");
    const QString resourceFrame = dark
        ? QStringLiteral("QFrame#eegResourceUsage { border: 1px solid white; }") : QString();
    setStyleSheet(styleSheet() + resourceFrame + QString(
        "QSpinBox::up-arrow, QDoubleSpinBox::up-arrow { image: url(:/controls/up-%1.xpm); width: 9px; height: 5px; }"
        "QSpinBox::down-arrow, QDoubleSpinBox::down-arrow { image: url(:/controls/down-%1.xpm); width: 9px; height: 5px; }").arg(arrowTone));
    // Stylesheets can rematerialize some palette roles on Fusion/Windows; re-apply
    // the intended palette after setStyleSheet so Highlight/Text stay correct.
    setPalette(palette);
    for (QWidget* child : findChildren<QWidget*>()) {
        if (qobject_cast<QMenuBar*>(child) != nullptr || qobject_cast<QMenu*>(child) != nullptr) {
            child->setAutoFillBackground(false);
        }
        child->setPalette(palette);
    }
    // Menu actions are created with translated, non-empty titles after the
    // complete window layout. Theme application must not mutate or rebind them.
    if (menuBar() != nullptr) {
        menuBar()->setPalette(palette);
        menuBar()->updateGeometry();
        menuBar()->update();
    }

    if (waveformWidget_ != nullptr) {
        waveformWidget_->setPalette(palette);
        waveformWidget_->setDarkTheme(darkTheme_);
    }
    if (deviceWorkspace_) deviceWorkspace_->setDarkTheme(darkTheme_);
    if (analysisPanel_ != nullptr) analysisPanel_->setDarkTheme(darkTheme_);
    welcomeWordmark_->setDarkTheme(dark);
    static_cast<AppWordmark*>(menuBar()->cornerWidget(Qt::TopRightCorner))->setDarkTheme(dark);
    icaLauncher_->setDarkTheme(dark);
    if (auto* help = findChild<HelpCenter*>()) help->refreshTheme();
    update();
}

void MainWindow::refreshPersistentStatus() {
    if (deviceWaveformActive_) { refreshDeviceStatus(); return; }
    if (statusFileLabel_ == nullptr || statusModeLabel_ == nullptr) {
        return;
    }
    int visibleChannels = 0;
    for (int channel = std::clamp(viewState_.firstVisibleChannel, 0, channelCount()); channel < channelCount(); ++channel)
        if (viewState_.isChannelVisible(channel)) ++visibleChannels;
    statusFileLabel_->setText(hasCurrentFile_ ? i18n_->text("app.status.signal_info", {
        {"format", currentFile_.session.format},
        {"channels", visibleChannels},
        {"fs", i18n_->formatNumber(currentFile_.waveform.fs, 0)},
    }) : QString());
    statusModeLabel_->setText(i18n_->text(currentModeKey()));
}

QString MainWindow::processingDescription() const {
    const char* reference = processingState_.referenceMode == dsp::ReferenceMode::Car ? "app.processing.ref.car"
        : processingState_.referenceMode == dsp::ReferenceMode::Bipolar ? "app.processing.ref.bipolar" : "app.processing.ref.raw";
    QStringList stages{i18n_->text(reference)};
    if (processingState_.applyGlobalFiltersToAllChannels) {
        stages << i18n_->text("app.processing.all_channels");
        const auto& band = processingState_.allChannelBandpass;
        if (band.enabled && band.highpassEnabled)
            stages << QString("%1 %2 Hz").arg(i18n_->text("app.processing.highpass"), i18n_->formatNumber(band.low, 2));
        if (band.enabled && band.lowpassEnabled)
            stages << QString("%1 %2 Hz").arg(i18n_->text("app.processing.lowpass"), i18n_->formatNumber(band.high, 2));
        const auto& notch = processingState_.allChannelNotch;
        if (notch.enabled) {
            const auto frequency = QString("%1 Hz ×%2").arg(i18n_->formatNumber(notch.fundamental, 2)).arg(notch.maxMultiple);
            stages << i18n_->text("app.processing.notch_summary", {{"frequencies", frequency}});
        }
        return stages.join(" · ");
    }
    QStringList channelNotches;
    for (const auto& [channel, notch] : processingState_.perChannelNotch) {
        if (!notch.enabled) continue;
        channelNotches << QString("%1 %2 Hz ×%3")
            .arg(activeSignal().channelNames.value(channel, QString("Ch%1").arg(channel + 1)),
                 i18n_->formatNumber(notch.fundamental, 2)).arg(notch.maxMultiple);
    }
    if (!channelNotches.isEmpty())
        stages << i18n_->text("app.processing.notch_summary", {{"frequencies", channelNotches.join(" / ")}});
    if (processingState_.notchEnabled) {
        QStringList frequencies;
        for (const auto& band : processingState_.notchBands)
            if (band.enabled) frequencies << i18n_->formatNumber(band.frequency, 1);
        if (!frequencies.isEmpty()) stages << i18n_->text("app.processing.notch_summary", {{"frequencies", frequencies.join(" / ")}});
        if (!frequencies.isEmpty() && processingState_.notchHarmonics)
            stages << i18n_->text("app.processing.harmonics_summary", {{"multiple", processingState_.notchHarmonicMultiple}});
    }
    if (processingState_.globalBandpassEnabled)
        stages << i18n_->text("app.processing.bandpass_summary", {
            {"low", i18n_->formatNumber(processingState_.bandpassLow, 1)},
            {"high", i18n_->formatNumber(processingState_.bandpassHigh, 1)}});
    if (!processingState_.perChannelBandpass.empty())
        stages << i18n_->text("app.processing.overrides_summary", {{"count", processingState_.channelBandpassOverrideCount()}});
    if (processingState_.filterSelectedOnly)
        stages << i18n_->text("app.processing.checked_scope_summary", {{"count", int(processingState_.filterChannels.size())}});
    return stages.join(" · ");
}

QString MainWindow::currentModeKey() const {
    if (recordController_ != nullptr && recordController_->isActive()) {
        return QStringLiteral("app.status.mode.recording");
    }
    if (playback_.isPlaying()) {
        return QStringLiteral("app.status.mode.playback");
    }
    return QStringLiteral("app.status.mode.idle");
}

void MainWindow::buildBrowserControls() {
    browserToolbar_ = new ControlBar(this);
    browserToolbar_->setObjectName("eegSignalToolbar");
    browserToolbar_->setWrappedMinimum(true);
    waveformDataLabel_ = new QLabel(this);
    waveformDataCombo_ = new ChoiceBox(this);
    waveformDataCombo_->setObjectName("eegWaveformDataMode");
    waveformDataCombo_->addItems({QString(), QString()});
    waveformDataCombo_->setCurrentIndex(1);
    waveformDataCombo_->setSizeAdjustPolicy(QComboBox::AdjustToContents);
    waveformDataLabel_->setBuddy(waveformDataCombo_);

    connect(waveformDataCombo_, qOverload<int>(&QComboBox::currentIndexChanged), this, [this](int index) {
        waveformProcessed_ = index == 1;
        rebuildChannelControls();
        applyProcessingAndDisplay();
    });
    processingModeCombo_=new ChoiceBox(this);processingModeCombo_->setObjectName("signalProcessingMode");
    processingModeCombo_->addItem(QString(),0);processingModeCombo_->addItem(QString(),1);

    connect(processingModeCombo_,&QComboBox::currentIndexChanged,this,[this]{applyProcessingAndDisplay();});
    playbackToolbar_ = new ControlBar(this);
    playbackToolbar_->setWrappedMinimum(true);
    progressRow_ = new QWidget(this);
    auto* progressLayout = new QHBoxLayout(progressRow_);
    progressLayout->setContentsMargins(4, 0, 4, 0);

    previousWindowAction_ = playbackToolbar_->addAction(paperIcon(PaperIcon::Previous, darkTheme_), QString());
    connect(previousWindowAction_, &QAction::triggered, this, [this]() {
        requestWindow(waveformWidget_->timeRange().first - viewState_.windowSeconds);
    });

    positionLabel_ = new QLabel(this);
    positionSpin_ = new QDoubleSpinBox(this);
    positionSpin_->setObjectName("eegPlaybackPosition");
    positionSpin_->setRange(0.0, 0.0);
    positionSpin_->setDecimals(3);
    positionSpin_->setSingleStep(1.0);
    positionSpin_->setSuffix(" s");
    positionSpin_->setMinimumWidth(100);
    playbackPanel_ = new EegPlaybackPanel(this);

    progressLayout->addWidget(positionLabel_);
    progressLayout->addWidget(positionSpin_);
    progressLayout->addWidget(playbackPanel_->progressSlider(), 1);
    scrubPreviewTimer_.setSingleShot(true);
    scrubPreviewTimer_.setInterval(80);
    connect(&scrubPreviewTimer_, &QTimer::timeout, this, &MainWindow::requestScrubPreview);
    connect(playbackPanel_->progressSlider(), &QSlider::sliderPressed, this, [this]() {
        scrubPreviewPosition_ = playback_.position();
        scrubPreviewDisplayed_ = false;
        scrubRequestPending_ = playbackPrefetchPending_ || windowRequestPending_;
        analysisPanel_->invalidate();
        syncVideoToPlayback();
    });
    connect(positionSpin_, &QDoubleSpinBox::editingFinished, this, [this]() {
        if (!refreshingBrowserControls_ && !openingFile_) {
            playback_.seek(positionSpin_->value());
            playbackElapsed_.restart();
            requestWindow(playback_.position());
            syncVideoToPlayback();
            refreshPlaybackControls();
        }
    });

    connect(playbackPanel_, &EegPlaybackPanel::progressPreviewed, this, [this](double fraction) {
        if (!hasCurrentFile_ || openingFile_) return;
        previewScrubPosition(playback_.duration() * fraction);
    });
    connect(playbackPanel_, &EegPlaybackPanel::progressMoved, this, [this](double fraction) {
        if (!hasCurrentFile_ || openingFile_) {
            return;
        }
        const double position = playback_.duration() * fraction;
        playback_.seek(position);
        playbackElapsed_.restart();
        requestWindow(position);
        syncVideoToPlayback();
        refreshPlaybackControls();
    });
    timeWindowLabel_ = new QLabel(this);
    timeWindowSpin_ = new PresetDoubleSpinBox({.25, .5, 1, 2, 5, 10, 20, 30, 60, 120}, this);
    timeWindowSpin_->setObjectName("eegWindowSeconds");
    timeWindowSpin_->setKeyboardTracking(false);
    timeWindowSpin_->setRange(.25, 120.0);
    timeWindowSpin_->setDecimals(2);
    timeWindowSpin_->setValue(viewState_.windowSeconds);
    timeWindowSpin_->setSuffix(" s");

    autoAmplitudeCheck_ = new CheckOption(this);
    autoAmplitudeCheck_->setObjectName("eegAutoAmplitude");
    autoAmplitudeCheck_->setChecked(true);
    connect(autoAmplitudeCheck_, &QCheckBox::toggled, this, [this](bool enabled) {
        waveformWidget_->setAutoScaleEnabled(enabled);
        amplitudeSpin_->setEnabled(!enabled);
        applyBrowserStateToWaveform();
    });
    amplitudeLabel_ = new QLabel(this);
    amplitudeSpin_ = new PresetDoubleSpinBox({50, 100, 200, 500, 1000, 2000, 5000}, this);
    amplitudeSpin_->setKeyboardTracking(false);
    amplitudeSpin_->setSingleStep(50);
    amplitudeSpin_->setObjectName("eegManualAmplitude");
    amplitudeSpin_->setEnabled(false);
    amplitudeSpin_->setRange(50.0, 5000.0);
    amplitudeSpin_->setDecimals(0);
    amplitudeSpin_->setValue(viewState_.amplitudeUv);
    amplitudeSpin_->setSuffix(" uV");

    browserToolbar_->addSeparator();
    browserToolbar_->addPair(timeWindowLabel_, timeWindowSpin_);
    browserToolbar_->addSeparator();
    browserToolbar_->addWidget(autoAmplitudeCheck_);
    browserToolbar_->addPair(amplitudeLabel_, amplitudeSpin_);
    browserToolbar_->addSeparator();
    browserToolbar_->hide();

    connect(timeWindowSpin_, qOverload<double>(&QDoubleSpinBox::valueChanged), this, [this](double value) {
        if (refreshingBrowserControls_) {
            return;
        }
        if (!deviceWaveformActive_ && hasCurrentFile_) {
            setFileViewport(playback_.position(), value);
        } else {
            viewState_.setWindowSeconds(value);
            if(deviceWaveformActive_)deviceWorkspace_->setViewSeconds(value);
            applyBrowserStateToWaveform();
        }
    });
    connect(amplitudeSpin_, qOverload<double>(&QDoubleSpinBox::valueChanged), this, [this](double value) {
        if (refreshingBrowserControls_) {
            return;
        }
        if(hasActiveSignal() && activeSignal().unit!="uV")viewState_.amplitudeUv=std::clamp(value,1e-6,1e12);else viewState_.setAmplitudeUv(value);
        applyBrowserStateToWaveform();
    });
}

void MainWindow::buildPlaybackControls() {
    playAction_ = playbackToolbar_->addAction(paperIcon(PaperIcon::Play, darkTheme_), QString());
    playAction_->setObjectName("filePlaybackAction");
    for (auto* button : playbackToolbar_->findChildren<QToolButton*>())
        if (button->defaultAction() == playAction_) button->setProperty("playbackPrimary", true);
    connect(playAction_, &QAction::triggered, this, &MainWindow::togglePlayback);
    nextWindowAction_ = playbackToolbar_->addAction(paperIcon(PaperIcon::Next, darkTheme_), QString());
    connect(nextWindowAction_, &QAction::triggered, this, [this]() {
        requestWindow(waveformWidget_->timeRange().first + viewState_.windowSeconds);
    });

    playbackPanel_->buildInto(playbackToolbar_);
    connect(playbackPanel_, &EegPlaybackPanel::speedChanged, this, [this](double speed) {
        playback_.setSpeed(speed);
        if (videoPanel_ != nullptr) {
            videoPanel_->setRate(playback_.speed());
            syncVideoToPlayback();
        }
    });
    browserToolbar_->addWidget(new ResourceUsageWidget(i18n_, browserToolbar_));
}

void MainWindow::buildRecordControls() {
    const QString root = repoRoot_.isEmpty() ? QStringLiteral(BF_REPO_ROOT) : repoRoot_;
    recordController_ = new RecordController(root, version_, this);
    exportController_ = new ExportController(root, version_, this);
    recordAction_ = playbackToolbar_->addAction(QString());
    recordAction_->setObjectName("fileRecordAction");
    connect(recordAction_, &QAction::triggered, this, &MainWindow::toggleRecording);
    connect(recordController_, &RecordController::started, this, [this](const RecordSummary& summary) {
        lastRecordSummary_ = summary;
        recordElapsed_.restart();
        recordBlinkVisible_ = true;
        recordUiTimer_.start();
        recordAction_->setText(i18n_->text("app.record.stop"));
        statusBar()->showMessage(i18n_->text("app.record.started"));
        refreshPersistentStatus();
    });
    connect(recordController_, &RecordController::progress, this, [this](const RecordSummary& summary) {
        lastRecordSummary_ = summary;
    });
    connect(recordController_, &RecordController::stopped, this, [this](const RecordSummary& summary) {
        lastRecordSummary_ = summary;
        recordAction_->setText(i18n_->text("app.record.start"));
        statusBar()->showMessage(i18n_->text("app.record.completed", {{"samples", summary.samplesWritten}}), 5000);
        recordUiTimer_.stop();
        recordBlinkVisible_ = false;
        refreshPersistentStatus();
    });
    connect(recordController_, &RecordController::failed, this, [this](const AppError& error) {
        recordAction_->setText(i18n_->text("app.record.start"));
        recordUiTimer_.stop();
        recordBlinkVisible_ = false;
        refreshPersistentStatus();
        statusBar()->showMessage(i18n_->text(QString("error.%1").arg(error.code), error.params), 5000);
    });
    connect(exportController_, &ExportController::completed, this, [this](const SidecarExportResult& result) {
        exportRunning_ = false;
        lastExportResult_ = result;
        exportSegmentAction_->setEnabled(hasActiveSignal());
        statusBar()->showMessage(i18n_->text("app.export.completed", {{"path", result.path}}), 5000);
    });
    connect(exportController_, &ExportController::failed, this, [this](const AppError& error) {
        exportRunning_ = false;
        exportSegmentAction_->setEnabled(hasActiveSignal());
        if (error.code == "export.pro_required") exportSettings_->refreshEntitlement();
        statusBar()->showMessage(i18n_->text(QString("error.%1").arg(error.code), error.params), 5000);
    });
}

void MainWindow::toggleRecording() {
    if(deviceWaveformActive_){auto* button=findChild<QPushButton*>("deviceRecord");if(button)button->click();return;}
    if (recordController_->isActive()) {
        recordController_->stop();
        recordAction_->setEnabled(false);
        QTimer::singleShot(250, this, [this]() { recordAction_->setEnabled(hasActiveSignal()); });
        return;
    }
    if (!hasCurrentFile_) {
        statusBar()->showMessage(i18n_->text("app.record.no_file"), 3000);
        return;
    }
    RecordMetadataDialog dialog(i18n_, recordOutputDir_, this);
    if (dialog.exec() != QDialog::Accepted) return;
    QJsonObject metadata = dialog.metadata();
    metadata.insert("signal_unit",activeRawSignal().unit);
    metadata.insert("signal_channel_units",QString::fromUtf8(QJsonDocument(QJsonArray::fromStringList(activeRawSignal().channelUnits)).toJson(QJsonDocument::Compact)));
    metadata.insert("signal_stream",currentFile_.session.capture.value("stream_key").toString());
    metadata.insert("signal_provenance",QString::fromUtf8(QJsonDocument(QJsonObject{{"source_id",activeRawSignal().sourceId},
        {"stream_id",activeRawSignal().streamId},{"simulated",activeRawSignal().simulated},{"projection_dtype","float32"}}).toJson(QJsonDocument::Compact)));
    const QString outputDir = dialog.outputDirectory();
    recordOutputDir_ = outputDir;
    recordSourceStart_ = std::min(playback_.position(), std::max(0.0, currentFile_.session.duration - 1.0 / currentFile_.session.fs));
    if (!recordController_->startFromFile(currentFile_.session.path, currentFile_.session.fs, currentFile_.session.chNames, currentFile_.session.duration, recordSourceStart_, outputDir, metadata)) {
        statusBar()->showMessage(i18n_->text("error.record.invalid_state", {{"state", "busy"}}), 3000);
    }
}

void MainWindow::exportSegment() {
    if (!hasActiveSignal() || exportController_->isBusy()) {
        statusBar()->showMessage(i18n_->text(exportController_->isBusy() ? "error.export.busy" : "app.record.no_file"), 3000);
        return;
    }
    exportSettings_->refreshEntitlement();
    const auto rawInput=activeRawSignal();
    const bool liveInput=deviceWaveformActive_;
    const auto sourcePath=currentFile_.session.path;
    const auto streamKey=currentFile_.session.capture.value("stream_key").toString();
    const auto& processed = liveInput ? liveProcessedSignal_ : activeSignal();
    const auto filteredInput = exportController_->canExportFiltered() && processed.processed ? processed : WaveformSlice{};
    const bool causalMode=processingModeCombo_->currentIndex()==1;
    const auto range = waveformWidget_->timeRange();
    const ProcessingViewState exportState = processingState_;
    const double contextStart = rawInput.t0;
    const double contextEnd = rawInput.t1;
    const auto summary = processingDescription();
    const double duration = liveInput ? rawInput.t1 : signalDurationSeconds_;
    ExportSegmentDialog dialog(i18n_, duration, range.first, range.second, exportSettings_->filteredSelected(), summary, this);
    connect(exportSettings_, &ExportSettingsWidget::filteredSelectionChanged, &dialog, &ExportSegmentDialog::setProcessed);
    dialog.setOptionsWidget(exportSettings_);
    const int result = dialog.exec();
    const bool filtered = dialog.processed();
    // Keep the format and data choice available for the next export.
    exportSettings_->hide();
    exportSettings_->setParent(this);
    if (result != QDialog::Accepted) return;
    const double t0 = dialog.startTime();
    const double t1 = dialog.endTime();
    const QString outputPath = exportSettings_->chooseOutputPath(this);
    if (outputPath.isEmpty()) return;
    QVector<SidecarEvent> events;
    for (const Marker& marker : markerStore_.markers()) events.push_back({marker.time, marker.label});
    std::optional<ExportProcessingOptions> processing;
    if (filtered) {
        const bool inCache = t0 >= contextStart && t1 <= contextEnd;
        processing = ExportProcessingOptions{exportState, inCache ? contextStart : t0, inCache ? contextEnd : t1};
    }
    if(!streamKey.isEmpty() && !processing){processing=ExportProcessingOptions{};processing->applyProcessing=false;}
    if(processing){processing->streamKey=streamKey;processing->causal=causalMode;}
    const bool inCache = t0 >= contextStart && t1 <= contextEnd;
    const bool cachedFiltered = filteredInput.processed && t0 >= filteredInput.t0 && t1 <= filteredInput.t1;
    if (inCache && (filtered ? cachedFiltered : liveInput || !streamKey.isEmpty())) {
        const auto snapshot=signalWindowRange(filtered ? filteredInput : rawInput,t0,t1);
        QJsonObject provenance{{"signal_metadata",snapshot.metadata},{"source_id",snapshot.sourceId},{"stream_id",snapshot.streamId},
            {"simulated",snapshot.simulated},{"processed",snapshot.processed},
            {"processing",filtered ? summary : QString()},{"execution_mode",causalMode?1:0}};
        if(!exportController_->exportSignalAsync(snapshot,outputPath,events,provenance))return;
    } else if (liveInput) {
        statusBar()->showMessage(i18n_->text("error.signal.invalid_window"), 5000);
        return;
    } else if (!exportController_->exportAsync(sourcePath, t0, t1, duration, outputPath, events, processing)) {
        return;
    }
    exportRunning_ = true;
    exportSegmentAction_->setEnabled(false);
    statusBar()->showMessage(i18n_->text("app.export.running"));
}

QString MainWindow::recordStatusSummary() const {
    return QString("active=%1 samples=%2 source_dropped=%3 writer_dropped=%4 events_dropped=%5")
        .arg(recordController_ != nullptr && recordController_->isActive())
        .arg(lastRecordSummary_.samplesWritten)
        .arg(lastRecordSummary_.sourceDroppedChunks)
        .arg(lastRecordSummary_.droppedChunks)
        .arg(lastRecordSummary_.droppedEvents);
}

QString MainWindow::exportStatusSummary() const {
    return QString("running=%1 path=%2 samples=%3 markers=%4")
        .arg(exportRunning_)
        .arg(lastExportResult_.path)
        .arg(lastExportResult_.nSamples)
        .arg(lastExportResult_.markerCount);
}

void MainWindow::buildMarkerPage() {
    markerPanel_ = new CollapsiblePanel(i18n_->text("app.marker.panel"), this);
    markerPanel_->setObjectName("eegMarkerPanel");
    auto* content = new QWidget(markerPanel_);
    auto* layout = new QVBoxLayout(content);
    auto* modeBar = new ControlBar(content);
    markerModeAction_ = modeBar->addAction(QString());
    markerModeAction_->setObjectName("eegMarkerMode");
    markerModeAction_->setCheckable(true);
    connect(markerModeAction_, &QAction::toggled, this, [this](bool) { refreshWaveformInteractions(); });
    layout->addWidget(modeBar);
    markerTable_ = new QTableWidget(content);
    markerTable_->setColumnCount(3);
    markerTable_->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
    markerTable_->setSelectionBehavior(QAbstractItemView::SelectRows);
    layout->addWidget(markerTable_);
    auto* buttons = new ControlFlowLayout(nullptr);
    deleteMarkerButton_ = new ActionButton(content);
    clearMarkersButton_ = new ActionButton(content);
    exportMarkersButton_ = new ActionButton(content);
    buttons->addWidget(deleteMarkerButton_);
    buttons->addWidget(clearMarkersButton_);
    buttons->addWidget(exportMarkersButton_);
    layout->addLayout(buttons);
    markerPanel_->addWidget(content);
    markerPanel_->hide();
    connect(deleteMarkerButton_, &QPushButton::clicked, this, &MainWindow::deleteSelectedMarker);
    connect(clearMarkersButton_, &QPushButton::clicked, this, &MainWindow::clearMarkers);
    connect(exportMarkersButton_, &QPushButton::clicked, this, &MainWindow::exportMarkers);
    connect(markerTable_, &QTableWidget::itemChanged, this, [this](QTableWidgetItem* item) {
        if (!refreshingMarkerControls_ && item->column() == 1) {
            markerStore_.updateLabel(item->row(), item->text());
            waveformWidget_->setMarkers(markerStore_.markers());
        }
    });
}

void MainWindow::buildVideoDock(QMainWindow* host) {
    videoPanel_ = new VideoPanel(i18n_, host);
    videoDock_ = new VideoDock(videoPanel_, i18n_, host);
    connect(videoPanel_, &VideoPanel::offsetApplyRequested, this, [this]() {
        videoPanel_->applyOffset(playback_.position(), playback_.isPlaying() && !waitingForPlaybackData_
            && !playbackPanel_->isProgressSliderDown());
        updatePlaybackDuration();
        statusBar()->showMessage(i18n_->text(
            "app.video.offset_applied",
            {{"offset", i18n_->formatNumber(videoPanel_->offsetSeconds(), 3)}}),
            3000);
    });
    connect(videoPanel_, &VideoPanel::durationKnown, this, [this](double) {
        updatePlaybackDuration();
        syncVideoToPlayback();
    });
    connect(videoPanel_, &VideoPanel::loadFailed, this, [this](const QString& detail) {
        statusBar()->showMessage(i18n_->text("app.video.load_failed", {{"detail", detail}}), 5000);
    });
}


void MainWindow::buildProcessingControls() {
    processingPanel_ = new EegProcessingPanel(this);
    channelDock_ = new QDockWidget(this);
    channelDock_->setWidget(processingPanel_->buildChannelWidget(channelDock_));
    connect(processingPanel_, &EegProcessingPanel::changed, this, &MainWindow::onProcessingUiChanged);
    connect(processingPanel_, &EegProcessingPanel::globalFilterScopeChanged, this, [this](bool applyToAll) {
        processingState_.applyGlobalFiltersToAllChannels = applyToAll;
        applyProcessingAndDisplay();
    });
    connect(processingPanel_, &EegProcessingPanel::globalBandpassChanged, this, [this](ChannelBandpassUi setting) {
        processingState_.allChannelBandpass = setting;
        if (processingState_.applyGlobalFiltersToAllChannels) applyProcessingAndDisplay();
    });
    connect(processingPanel_, &EegProcessingPanel::globalNotchChanged, this, [this](ChannelNotchUi setting) {
        processingState_.allChannelNotch = setting;
        if (processingState_.applyGlobalFiltersToAllChannels) applyProcessingAndDisplay();
    });
    connect(processingPanel_, &EegProcessingPanel::channelVisibilityChanged,
            this, &MainWindow::setChannelVisibleForBrowser);
    connect(processingPanel_, &EegProcessingPanel::channelBandpassChanged, this,
            [this](int channel, ChannelBandpassUi setting) {
        const auto found = processingState_.perChannelBandpass.find(channel);
        if (found != processingState_.perChannelBandpass.end()) {
            const auto& previous = found->second;
            if (previous.enabled == setting.enabled && previous.low == setting.low && previous.high == setting.high
                && previous.highpassEnabled == setting.highpassEnabled && previous.lowpassEnabled == setting.lowpassEnabled)
                return;
        }
        processingState_.setChannelBandpass(channel, setting);
        applyProcessingAndDisplay();
    });
    connect(processingPanel_, &EegProcessingPanel::channelNotchChanged, this,
            [this](int channel, ChannelNotchUi setting) {
        const auto found = processingState_.perChannelNotch.find(channel);
        if (found != processingState_.perChannelNotch.end()) {
            const auto& previous = found->second;
            if (previous.enabled == setting.enabled && previous.fundamental == setting.fundamental
                && previous.maxMultiple == setting.maxMultiple) return;
        }
        processingState_.perChannelNotch[channel] = setting;
        applyProcessingAndDisplay();
    });
}

void MainWindow::buildAnalysisDock() {
    analysisDock_ = new QDockWidget(this);
    analysisDock_->setAllowedAreas(Qt::RightDockWidgetArea | Qt::BottomDockWidgetArea);
    // 面板取代原来的 analysisPage：dock 的创建、固定化、加入分隔器和显隐仍归这里，
    // 面板本身持有 dock 内容与标题，并通过 provider 读取当前输入。
    analysisPanel_ = new AnalysisPanel(analysisDock_, i18n_);
    analysisPanel_->setInputProvider([this] {
        AnalysisInputContext context;
        if (hasActiveSignal()) context.signal = &activeSignal();
        const auto range = waveformWidget_->timeRange();
        context.windowStart = range.first;
        context.windowEnd = range.second;
        context.requestBlocked = openingFile_ || windowRequestPending_
            || (playbackPanel_ != nullptr && playbackPanel_->isProgressSliderDown());
        return context;
    });
}

double MainWindow::viewportStart(double position) const {
    return std::clamp(position, 0.0, std::max(0.0, signalDurationSeconds_ - viewState_.windowSeconds));
}

bool MainWindow::cacheCoversPosition(double position) const {
    const double start = viewportStart(position);
    const double end = std::min(signalDurationSeconds_, start + viewState_.windowSeconds);
    const double tolerance = rawWaveform_.fs > 0.0 ? 1.0 / rawWaveform_.fs : 1e-6;
    return !rawWaveform_.data.empty() && rawWaveform_.t0 <= start + tolerance && rawWaveform_.t1 + tolerance >= end;
}

void MainWindow::updatePlaybackViewport() {
    if (!hasCurrentFile_) return;
    if (!playbackViewportActive_) {
        waveformWidget_->clearTimeRange();
        return;
    }
    const bool scrubbing = playbackPanel_ != nullptr && playbackPanel_->isProgressSliderDown();
    const double start = viewportStart(scrubbing ? scrubPreviewPosition_ : playback_.position());
    waveformWidget_->setTimeRange(start, std::min(signalDurationSeconds_, start + viewState_.windowSeconds));
}

void MainWindow::requestPlaybackPrefetch() {
    if (!hasCurrentFile_ || openingFile_ || !windowRequestHandler_ || playbackPrefetchPending_ || windowRequestPending_) return;
    const double lead = std::clamp(viewState_.windowSeconds * 0.5, 2.0, 8.0);
    const double start = viewportStart(playback_.position());
    const double length = std::min(viewState_.windowSeconds + lead, signalDurationSeconds_ - start);
    if (length <= 0.0) return;
    playbackPrefetchPending_ = true;
    playbackPrefetchEnd_ = start + length;
    windowRequestHandler_(currentFile_.session.path, start, length);
}

void MainWindow::togglePlayback() {
    if (deviceWaveformActive_) return;
    if (!hasCurrentFile_ || openingFile_) return;
    if (playback_.isPlaying()) {
        playback_.pause();
        playbackTimer_.stop();
        analysisPanel_->requestRefresh();
    } else {
        playbackViewportActive_ = true;
        playback_.play();
        waitingForPlaybackData_ = windowRequestPending_ || !cacheCoversPosition(playback_.position());
        updatePlaybackViewport();
        // Fill the lead immediately, before the first frame leaves the
        // initial static window. A pending seek already owns the next result.
        if (rawWaveform_.t1 < signalDurationSeconds_ || waitingForPlaybackData_) requestPlaybackPrefetch();
        playbackElapsed_.restart();
        playbackTimer_.start();
    }
    syncVideoToPlayback();
    refreshPlaybackControls();
    refreshPersistentStatus();
}

void MainWindow::advancePlayback() {
    const double elapsedSeconds = playbackElapsed_.restart() / 1000.0;
    if (playbackPanel_ != nullptr && playbackPanel_->isProgressSliderDown()) return;
    if (waitingForPlaybackData_) {
        syncVideoToPlayback();
        return;
    }
    // Check the next view before advancing the clock. Slow IO cannot make
    // the view run off the available data or create a catch-up jump later.
    const double nextPosition = playback_.position() + elapsedSeconds * playback_.speed();
    if (playback_.isPlaying() && nextPosition < playback_.duration() && !cacheCoversPosition(nextPosition)) {
        waitingForPlaybackData_ = true;
        requestPlaybackPrefetch();
        syncVideoToPlayback();
        return;
    }
    const bool wasPlaying = playback_.isPlaying();
    playback_.advance(elapsedSeconds);
    updatePlaybackViewport();
    if (wasPlaying && !playback_.isPlaying() && playback_.position() == 0.0) {
        requestWindow(0.0);
    } else if (playback_.isPlaying()) {
        const double lead = std::clamp(viewState_.windowSeconds * 0.5, 2.0, 8.0);
        const double end = std::min(signalDurationSeconds_, viewportStart(playback_.position()) + viewState_.windowSeconds);
        if (rawWaveform_.t1 < signalDurationSeconds_ && rawWaveform_.t1 - end <= lead * 0.5) requestPlaybackPrefetch();
        analysisPanel_->requestPlaybackRefresh();
    }
    if (!playback_.isPlaying()) playbackTimer_.stop();
    syncVideoToPlayback();
    refreshPlaybackControls();
    refreshPersistentStatus();
}

void MainWindow::refreshPlaybackControls() {
    refreshWaveformInteractions();
    if (playAction_ == nullptr) {
        return;
    }
    playAction_->setIcon(paperIcon(playback_.isPlaying() ? PaperIcon::Pause : PaperIcon::Play, darkTheme_));
    playAction_->setText(i18n_->text(playback_.isPlaying() ? "app.playback.pause" : "app.playback.play"));
    playAction_->setToolTip(playAction_->text());
    const bool scrubbing = playbackPanel_ != nullptr && playbackPanel_->isProgressSliderDown();
    if (!deviceWaveformActive_) waveformWidget_->setCursorTime(scrubbing && scrubPreviewDisplayed_ ? scrubDisplayedPosition_ : playback_.position());
    if (positionSpin_ != nullptr && !playbackPanel_->isProgressSliderDown()) {
        const QSignalBlocker blocker(positionSpin_);
        positionSpin_->setValue(std::min(playback_.position(), positionSpin_->maximum()));
    }
    if (playbackPanel_ != nullptr) {
        const double fraction = playback_.duration() > 0.0
            ? playback_.position() / playback_.duration()
            : 0.0;
        playbackPanel_->setProgressFraction(fraction);
    }
}

void MainWindow::syncVideoToPlayback() {
    if (videoPanel_ != nullptr && videoPanel_->isLoaded()) {
        const bool scrubbing = playbackPanel_ != nullptr && playbackPanel_->isProgressSliderDown();
        videoPanel_->syncTo(playback_.position(), playback_.isPlaying() && !scrubbing && !waitingForPlaybackData_);
    }
}

void MainWindow::updatePlaybackDuration() {
    const double videoEnd = videoPanel_ != nullptr && videoPanel_->videoDurationSeconds() > 0.0
        ? videoPanel_->offsetSeconds() + videoPanel_->videoDurationSeconds()
        : 0.0;
    playback_.setDuration(std::max(signalDurationSeconds_, videoEnd));
    refreshBrowserControls();
    refreshPlaybackControls();
}

void MainWindow::addMarkerAt(double time) {
    if (!hasActiveSignal()) return;
    bool accepted = false;
    const QString label = QInputDialog::getText(this, i18n_->text("app.marker.add_title"), i18n_->text("app.marker.add_prompt", {{"time", i18n_->formatNumber(time, 3)}}), QLineEdit::Normal, {}, &accepted);
    if (!accepted) return;
    markerStore_.add(time, label);
    if (!deviceWaveformActive_ && recordController_ != nullptr && recordController_->isActive()) {
        recordController_->appendEvent(std::max(0.0, time - recordSourceStart_), label);
    }
    refreshMarkerControls();
}

void MainWindow::refreshMarkerControls() {
    if (markerTable_ == nullptr) return;
    refreshingMarkerControls_ = true;
    markerTable_->setRowCount(markerStore_.markers().size());
    for (int row = 0; row < markerStore_.markers().size(); ++row) {
        const Marker& marker = markerStore_.markers()[row];
        auto* time = new QTableWidgetItem(i18n_->formatNumber(marker.time, 3));
        time->setFlags(time->flags() & ~Qt::ItemIsEditable);
        markerTable_->setItem(row, 0, time);
        markerTable_->setItem(row, 1, new QTableWidgetItem(marker.label));
        auto* color = new QTableWidgetItem();
        color->setBackground(marker.color);
        color->setFlags(color->flags() & ~Qt::ItemIsEditable);
        markerTable_->setItem(row, 2, color);
    }
    refreshingMarkerControls_ = false;
    if (deviceWaveformActive_) displayLiveSignal();else waveformWidget_->setMarkers(markerStore_.markers());
}

void MainWindow::deleteSelectedMarker() {
    if (markerTable_ != nullptr && markerStore_.remove(markerTable_->currentRow())) refreshMarkerControls();
}

void MainWindow::clearMarkers() {
    markerStore_.clear();
    refreshMarkerControls();
}

void MainWindow::exportMarkers() {
    if (!hasActiveSignal() || !exportMarkersHandler_) return;
    QVector<SidecarEvent> events;
    events.reserve(markerStore_.markers().size());
    for (const Marker& marker : markerStore_.markers()) events.push_back({marker.time, marker.label});
    const SidecarResponse response = exportMarkersHandler_(currentFile_.session.path, events);
    if (!response.ok) statusBar()->showMessage(i18n_->text(QString("error.%1").arg(response.error.code), response.error.params));
}

void MainWindow::chooseFile() {
    const QString path = QFileDialog::getOpenFileName(
        this,
        i18n_->text("app.dialog.open_title"),
        QString(),
        i18n_->text("app.dialog.open_filter"));
    if (!path.isEmpty()) {
        openPathForBrowser(path);
    }
}
void MainWindow::refreshInputActions() {
    if (!openAction_) return;
    openAction_->setText(i18n_->text("app.action.open"));
    openAction_->setEnabled(!fileMenuLoading_);
}

void MainWindow::chooseCapture() {
    const auto path = QFileDialog::getExistingDirectory(this, i18n_->text("app.capture.open"));
    if (!path.isEmpty()) openPathForBrowser(path);
}

bool MainWindow::isCaptureReplay() const {
    return hasCurrentFile_ && currentFile_.session.capture.value("schema").toString() == "boundfree.capture.v1";
}

void MainWindow::refreshSignalTools() {
    if (!captureBar_) return;
    const bool capture = isCaptureReplay() && !deviceWaveformActive_;
    const bool signal=hasActiveSignal();
    const bool simulatedFile=signal && activeRawSignal().simulated && !capture && !deviceWaveformActive_;
    captureBar_->setVisible(capture || deviceWaveformActive_ || simulatedFile);
    captureStreamCombo_->setVisible(capture || deviceWaveformActive_);captureStreamLabel_->setVisible(capture || deviceWaveformActive_);
    if(simulatedFile)captureSummary_->setText(i18n_->text("app.device.simulated_notice"));
    if (capture || deviceWaveformActive_) {
        const auto streams = deviceWaveformActive_?acquisitionController_->signalStreams():currentFile_.session.capture.value("streams").toArray();
        const QSignalBlocker blocker(captureStreamCombo_);
        bool same = captureStreamCombo_->count() == streams.size();
        for (int i = 0; same && i < streams.size(); ++i)
            same = captureStreamCombo_->itemData(i).toString() == streams[i].toObject().value("key").toString();
        if (!same) captureStreamCombo_->clear();
        for (int i = 0; i < streams.size(); ++i) {
            const auto stream = streams[i].toObject();
            const auto label = i18n_->text("app.capture.stream_description", {
                {"name", stream.value("name")}, {"rate", i18n_->formatNumber(stream.value("fs").toDouble(), 2)},
                {"channels", stream.value("channels")}});
            if (same) captureStreamCombo_->setItemText(i, label);
            else captureStreamCombo_->addItem(label, stream.value("key").toString());
        }
        captureStreamCombo_->setCurrentIndex(captureStreamCombo_->findData(deviceWaveformActive_?liveStreamKey_:currentFile_.session.capture.value("stream_key").toString()));
        captureStreamCombo_->setEnabled(streams.size() > 1 && !openingFile_);
        if(!deviceWaveformActive_){
        const auto state = currentFile_.session.capture.value("status").toString();
        captureSummary_->setText(i18n_->text("app.capture.summary", {
            {"state", i18n_->text(state == "complete" ? "app.capture.complete" : "app.capture.partial")},
            {"gaps", currentFile_.session.capture.value("gap_records")}}));
        if (currentFile_.session.capture.value("simulated").toBool())
            captureSummary_->setText(captureSummary_->text() + "\n" + i18n_->text("app.device.simulated_notice"));
    }
        else captureSummary_->setText(i18n_->text("app.signal.live_tools"));
    }
    captureStreamLabel_->setText(i18n_->text("app.capture.stream"));
    captureStreamCombo_->setAccessibleName(captureStreamLabel_->text());
    captureBar_->setToolTip(i18n_->text("app.signal.shared_tools"));
    timeWindowSpin_->setRange(.25,deviceWaveformActive_?10.:120.);
    waveformDataCombo_->setEnabled(signal);
    { const QSignalBlocker blocker(waveformDataCombo_); waveformDataCombo_->setCurrentIndex(waveformProcessed_ ? 1 : 0); }
    channelDock_->setEnabled(signal);
    if (waveformPreviewAction_) waveformPreviewAction_->setEnabled(signal);
    processingModeCombo_->setEnabled(signal);
    amplitudeLabel_->setVisible(true);
    amplitudeSpin_->setVisible(true);
    amplitudeSpin_->setSuffix(" "+(signal?activeSignal().unit:QString("uV")));
    const bool voltage=!signal || activeSignal().unit=="uV";
    amplitudeSpin_->setRange(voltage?50.:1e-6,voltage?5000.:1e12);
    amplitudeSpin_->setDecimals(voltage || (signal && activeSignal().unit=="count")?0:4);amplitudeSpin_->setMaximumWidth(170);
    autoAmplitudeCheck_->setEnabled(true);
    if (analysisDock_) analysisDock_->setEnabled(signal);
    if (toggleAnalysisAction_) toggleAnalysisAction_->setEnabled(signal);
    if (recordAction_) recordAction_->setEnabled(signal);
    if (exportSegmentAction_) exportSegmentAction_->setEnabled(signal && !exportRunning_);
    refreshWaveformInteractions();
}

void MainWindow::refreshWaveformInteractions() {
    // Rendering preferences and gesture availability belong to the shared
    // browser. Source adapters supply ranges and execute navigation only.
    const bool ready = (deviceWaveformActive_ || hasCurrentFile_) && !openingFile_;
    waveformWidget_->setViewInteractionsEnabled(ready);
    waveformWidget_->setAutoScaleEnabled(autoAmplitudeCheck_->isChecked());
    const bool marking = markerModeAction_ && markerModeAction_->isChecked();
    waveformWidget_->setMarkerModeEnabled(marking);
    waveformWidget_->setViewPanningEnabled(ready && !marking &&
        (deviceWaveformActive_ ? liveFrozen_ : !playback_.isPlaying()));
    waveformWidget_->setAccessibleName(i18n_->text("app.separation.browser_workspace"));
    waveformWidget_->setNumberLocale(i18n_->qlocale());
    waveformWidget_->setToolTip(ready ? i18n_->text(deviceWaveformActive_ ? "app.device.view_only_hint" : "app.browser.view_hint") : QString());
}

void MainWindow::setFileViewport(double start, double seconds) {
    if (deviceWaveformActive_ || !hasCurrentFile_ || openingFile_) return;
    {
        const QSignalBlocker blocker(timeWindowSpin_);
        timeWindowSpin_->setValue(seconds);
        viewState_.setWindowSeconds(timeWindowSpin_->value());
    }
    playback_.seek(viewportStart(start));
    playbackElapsed_.restart();
    playbackViewportActive_ = true;
    applyBrowserStateToWaveform();
    if (windowRequestHandler_ && (!cacheCoversPosition(playback_.position()) || windowRequestPending_ || playbackPrefetchPending_))
        requestWindow(playback_.position(), true);
    else analysisPanel_->requestRefresh();
    refreshPlaybackControls();
    syncVideoToPlayback();
}

void MainWindow::resetWaveformView() {
    if (deviceWaveformActive_) { deviceWorkspace_->resetView(); return; }
    if (!hasCurrentFile_ || openingFile_) return;
    waveformWidget_->setAmplitudeZoom(1);
    setFileViewport(waveformWidget_->timeRange().first, 10.);
}

void MainWindow::resetBrowserChannelSelections() {
    viewState_.firstVisibleChannel = 0;
    viewState_.hiddenChannels.clear();
    processingState_.filterChannels.clear();
    analysisPanel_->resetChannelSelections();
}

void MainWindow::chooseVideo() {
    const QString path = QFileDialog::getOpenFileName(
        this,
        i18n_->text("app.video.open"),
        QString(),
        i18n_->text("app.video.filter"));
    if (!path.isEmpty()) {
        loadVideoForBrowser(path);
    }
}

bool MainWindow::loadVideoForBrowser(const QString& path) {
    if (videoPanel_ == nullptr || !videoPanel_->load(path)) {
        return false;
    }
    videoPanel_->setRate(playback_.speed());
    syncVideoToPlayback();
    videoDock_->show();
    statusBar()->showMessage(i18n_->text("app.video.loaded", {{"name", QFileInfo(path).fileName()}}), 3000);
    return true;
}

QString MainWindow::videoStatusSummary() const {
    return videoPanel_ != nullptr ? videoPanel_->statusSummary() : QString("unavailable");
}

void MainWindow::openPathForBrowser(const QString& path) {
    if (path.isEmpty() || !openFileHandler_) {
        return;
    }
    showFileOpenLoading(path);
    openFileHandler_(path);
}

void MainWindow::cancelScrubPreview() {
    scrubPreviewTimer_.stop();
    scrubRequestPending_ = false;
    if (playbackPanel_ != nullptr) {
        const bool wasScrubbing = playbackPanel_->isProgressSliderDown();
        const QSignalBlocker blocker(playbackPanel_->progressSlider());
        playbackPanel_->progressSlider()->setSliderDown(false);
        // Cancellation retains the last view that actually reached the screen.
        // This avoids restoring a second full raw/processed cache just for undo.
        if (wasScrubbing && scrubPreviewDisplayed_) {
            playback_.seek(scrubDisplayedPosition_);
            playbackViewportActive_ = true;
            updatePlaybackViewport();
        }
    }
    scrubPreviewDisplayed_ = false;
    refreshPlaybackControls();
}

void MainWindow::previewScrubPosition(double position) {
    scrubPreviewPosition_ = position;
    const QSignalBlocker blocker(positionSpin_);
    positionSpin_->setValue(position);
    if (cacheCoversPosition(position)) {
        scrubPreviewDisplayed_ = true;
        scrubDisplayedPosition_ = position;
        playbackViewportActive_ = true;
        updatePlaybackViewport();
        waveformWidget_->setCursorTime(position);
        scrubPreviewTimer_.stop();
    } else if (!scrubRequestPending_ && !scrubPreviewTimer_.isActive()) {
        scrubPreviewTimer_.start();
    }
}

void MainWindow::requestScrubPreview() {
    if (!hasCurrentFile_ || openingFile_ || !windowRequestHandler_
        || !playbackPanel_->isProgressSliderDown() || scrubRequestPending_
        || cacheCoversPosition(scrubPreviewPosition_)) return;
    scrubRequestPending_ = true;
    playbackPrefetchPending_ = false;
    windowRequestPending_ = false;
    windowRequestHandler_(currentFile_.session.path, viewportStart(scrubPreviewPosition_), viewState_.windowSeconds);
}

void MainWindow::requestWindow(double t0, bool keepViewport) {
    if (!hasCurrentFile_ || openingFile_ || !windowRequestHandler_) return;
    scrubPreviewTimer_.stop();
    scrubRequestPending_ = false;
    if (!playback_.isPlaying()) playbackViewportActive_ = keepViewport;
    playback_.seek(t0);
    playbackElapsed_.restart();
    playbackPrefetchPending_ = false;
    windowRequestPending_ = true;
    waitingForPlaybackData_ = playback_.isPlaying();
    analysisPanel_->invalidate();
    updatePlaybackViewport();
    syncVideoToPlayback();
    statusKey_ = "app.status.file_opening";
    statusParams_ = {{"path", currentFile_.session.path}};
    windowRequestHandler_(currentFile_.session.path, viewportStart(playback_.position()), viewState_.windowSeconds);
}

void MainWindow::setLoading(bool loading) {
    fileMenuLoading_ = loading;
    if (openCaptureAction_) openCaptureAction_->setEnabled(!loading);
    if (captureStreamCombo_) captureStreamCombo_->setEnabled(!loading && (isCaptureReplay() || deviceWaveformActive_) && captureStreamCombo_->count() > 1);
    if (openAction_ != nullptr) {
        openAction_->setEnabled(!loading);
    }
    if (openButton_ != nullptr) {
        openButton_->setEnabled(!loading);
    }
    refreshInputActions();
}

void MainWindow::refreshBrowserControls() {
    refreshingBrowserControls_ = true;
    if (timeWindowSpin_ != nullptr) {
        QSignalBlocker blocker(timeWindowSpin_);
        timeWindowSpin_->setValue(viewState_.windowSeconds);
    }
    if (amplitudeSpin_ != nullptr) {
        QSignalBlocker blocker(amplitudeSpin_);
        amplitudeSpin_->setValue(viewState_.amplitudeUv);
    }
    if (positionSpin_ != nullptr) {
        QSignalBlocker blocker(positionSpin_);
        positionSpin_->setRange(0.0, playback_.duration());
        if (!playbackPanel_->isProgressSliderDown()) {
            positionSpin_->setValue(playback_.position());
        }
    }
    refreshingBrowserControls_ = false;
    rebuildChannelControls();
}

int MainWindow::channelCount() const {
    if (!hasActiveSignal()) {
        return 0;
    }
    return static_cast<int>(activeSignal().data.size());
}

QStringList MainWindow::channelRowNames() const {
    if (!hasActiveSignal()) return {};
    const auto& raw = activeRawSignal();
    QStringList names;
    for (int i = 0; i < static_cast<int>(raw.data.size()); ++i)
        names << (i < raw.channelNames.size() ? raw.channelNames[i] : QString("Ch%1").arg(i + 1));
    if (waveformProcessed_ && processingState_.referenceMode == dsp::ReferenceMode::Bipolar && names.size() >= 2) {
        QStringList pairs;
        for (int i = 0; i + 1 < names.size(); ++i)
            pairs << names[i] + "-" + names[i + 1];
        return pairs;
    }
    return names;
}

void MainWindow::rebuildChannelControls() {
    if (processingPanel_)
        processingPanel_->setChannels(channelRowNames(), activeRawSignal().fs,
                                      waveformProcessed_, processingState_, viewState_);
}

void MainWindow::retranslateUi() {
    for (auto* splitter : findChildren<QSplitter*>()) {
        if (!splitter->property("workspaceSplitter").toBool()) continue;
        for (int index = 1; index < splitter->count(); ++index) {
            auto* handle = splitter->handle(index);
            handle->setToolTip(i18n_->text("app.separation.splitter_help"));
            handle->setAccessibleName(i18n_->text("app.separation.splitter_help"));
        }
    }

    if (openCaptureAction_) openCaptureAction_->setText(i18n_->text("app.capture.open"));
    refreshSignalTools();
    const QString productTitle = i18n_->text("app.window_title", {{"product_name", version_.productName}, {"version", version_.version}});
    setWindowTitle(deviceWaveformActive_ ? acquisitionController_->snapshot().deviceName + " — " + productTitle :
        hasCurrentFile_ ? QFileInfo(currentFile_.session.path).fileName() + " — " + productTitle : productTitle);
    centralLabel_->setText(i18n_->text(emptyStateKey_, emptyStateParams_));
    fileMenu_->setTitle(i18n_->text("app.menu.file"));
    fileMenu_->menuAction()->setText(i18n_->text("app.menu.file"));
    refreshInputActions();
    openVideoAction_->setText(i18n_->text("app.video.open"));
    openButton_->setText(i18n_->text("app.action.open"));
    quitAction_->setText(i18n_->text("app.action.quit"));
    languageMenu_->setTitle(i18n_->text("app.menu.language"));
    languageMenu_->menuAction()->setText(i18n_->text("app.menu.language"));
    if (deviceWorkspace_) deviceWorkspace_->retranslateUi();
    if (deviceDialog_) deviceDialog_->setWindowTitle(i18n_->text("app.device.manager_title"));
    deviceMenu_->setTitle(i18n_->text("app.menu.device"));
    deviceManageAction_->setText(i18n_->text("app.device.connections"));
    deviceOpenLogsAction_->setText(i18n_->text("app.device.open_logs"));
    refreshDeviceStatus();
    viewMenu_->setTitle(i18n_->text("app.menu.view"));
    viewMenu_->menuAction()->setText(i18n_->text("app.menu.view"));
    toggleChannelsAction_->setText(i18n_->text("app.view.channels"));
    toggleAnalysisAction_->setText(i18n_->text("app.view.analysis"));
    toggleVideoAction_->setText(i18n_->text("app.view.video"));
    themeMenu_->setTitle(i18n_->text("app.menu.theme"));
    themeMenu_->menuAction()->setText(i18n_->text("app.menu.theme"));
    lightThemeAction_->setText(i18n_->text("app.theme.light"));
    darkThemeAction_->setText(i18n_->text("app.theme.dark"));
    for (QAction* action : languageActions_) {
        const QString locale = action->data().toString();
        action->setText(i18n_->text(QString("app.language.%1").arg(locale)));
        action->setChecked(locale == i18n_->locale());
    }

    previousWindowAction_->setText(i18n_->text("app.browser.previous"));
    previousWindowAction_->setToolTip(i18n_->text("app.browser.previous"));
    nextWindowAction_->setText(i18n_->text("app.browser.next"));
    nextWindowAction_->setToolTip(i18n_->text("app.browser.next"));
    positionLabel_->setText(i18n_->text("app.browser.position"));
    timeWindowLabel_->setText(i18n_->text("app.browser.window"));
    waveformDataLabel_->setText(i18n_->text("app.signal.data"));
    waveformDataCombo_->setAccessibleName(waveformDataLabel_->text());
    waveformDataCombo_->setToolTip(i18n_->text("app.signal.mode_hint"));
    {
        const QSignalBlocker blocker(waveformDataCombo_);
        waveformDataCombo_->setItemText(0, i18n_->text("app.signal.raw"));
        waveformDataCombo_->setItemText(1, i18n_->text("app.signal.processed"));
    }
    processingModeCombo_->setItemText(0,i18n_->text("app.signal.offline_mode"));
    processingModeCombo_->setItemText(1,i18n_->text("app.signal.causal_mode"));
    processingModeCombo_->setAccessibleName(i18n_->text("app.signal.execution_mode"));
    timeWindowSpin_->setAccessibleName(timeWindowLabel_->text());
    static_cast<PresetDoubleSpinBox*>(timeWindowSpin_)->setPresetAccessibleName(timeWindowLabel_->text());
    autoAmplitudeCheck_->setText(i18n_->text("app.browser.auto_amplitude"));
    amplitudeLabel_->setText(i18n_->text("app.browser.amplitude"));
    amplitudeSpin_->setAccessibleName(amplitudeLabel_->text());
    static_cast<PresetDoubleSpinBox*>(amplitudeSpin_)->setPresetAccessibleName(amplitudeLabel_->text());
    waveformWidget_->setAxisLabels(i18n_->text("app.analysis.time"), i18n_->text(hasActiveSignal() && activeSignal().unit!="uV" ? "app.device.signal_amplitude" : "app.analysis.amplitude"));
    waveformWidget_->setNumberLocale(i18n_->qlocale());
    channelDock_->setWindowTitle(i18n_->text("app.browser.channels"));
    if (processingPanel_) processingPanel_->retranslateUi(i18n_);
    // 窄窗口的标签文案与拆装属于 MainWindow；面板内部标题、摘要、页签与已算结果的重译
    // 由面板自己负责。两者都是纯文本/布局更新，不发起分析请求。
    updateSignalWorkspaceLayout();
    analysisPanel_->retranslateUi();
    markerModeAction_->setText(i18n_->text("app.marker.mode"));
    markerModeAction_->setToolTip(i18n_->text("app.marker.mode_tooltip"));
    playAction_->setText(i18n_->text(playback_.isPlaying() ? "app.playback.pause" : "app.playback.play"));
    playAction_->setToolTip(playAction_->text());
    if (playbackPanel_ != nullptr) {
        playbackPanel_->retranslateUi(i18n_);
    }
    parameterPanel_->setMoveInstructions(i18n_->text("app.processing.move_panel"), i18n_->text("app.processing.return_panel"));
    markerPanel_->setTitle(i18n_->text("app.marker.panel"));
    markerTable_->setHorizontalHeaderLabels({i18n_->text("app.marker.time"), i18n_->text("app.marker.label"), i18n_->text("app.marker.color")});
    deleteMarkerButton_->setText(i18n_->text("app.marker.delete"));
    clearMarkersButton_->setText(i18n_->text("app.marker.clear"));
    exportMarkersButton_->setText(i18n_->text("app.marker.export"));
    recordAction_->setText(i18n_->text(recordController_ != nullptr && recordController_->isActive() ? "app.record.stop" : "app.record.start"));
    exportSegmentAction_->setText(i18n_->text("app.export.action"));
    videoPanel_->retranslateUi();

    if (statusKey_ == "app.status.sidecar_failed" || statusKey_ == "app.status.file_failed") {
        statusBar()->showMessage(i18n_->text(
            statusKey_,
            {{"error", i18n_->text(QString("error.%1").arg(lastError_.code), lastError_.params)}}));
        refreshPersistentStatus();
        return;
    }
    if (recordingStatusVisible_) statusBar()->clearMessage();
    else statusBar()->showMessage(i18n_->text(statusKey_, statusParams_));
    refreshPersistentStatus();
}

void MainWindow::setSidecarConnecting() {
    statusKey_ = "app.status.sidecar_connecting";
    statusParams_ = {};
    retranslateUi();
}

void MainWindow::setSidecarConnected() {
    statusKey_ = "app.status.sidecar_connected";
    statusParams_ = {};
    retranslateUi();
}

void MainWindow::setSidecarFailed(const AppError& error) {
    statusKey_ = "app.status.sidecar_failed";
    lastError_ = error;
    statusParams_ = {};
    retranslateUi();
}

void MainWindow::showFileOpenLoading(const QString& path) {
    if (deviceWaveformActive_) {
        deviceWaveformActive_ = false; setProperty("deviceWaveformActive", false);
        deviceWorkspace_->setLiveViewActive(false);
        acquisitionController_->cancelSignalWindow();
        liveRawSignal_ = {}; liveProcessedSignal_ = {}; liveStreamKey_.clear();
        viewState_ = WaveformViewState{};
        markerStore_.replaceFromEvents({});
        waveformWidget_->setSlice({}); waveformWidget_->clearTimeRange();
        waveformWidget_->setAmplitudeZoom(1);
        const QSignalBlocker block(processingModeCombo_); processingModeCombo_->setCurrentIndex(0);
        centralStack_->setCurrentWidget(emptyPage_);
        emptyStateKey_ = "app.main.empty_state"; emptyStateParams_ = {};
    }
    cancelScrubPreview();
    openingFile_ = true;
    playback_.pause();
    playbackTimer_.stop();
    playbackPrefetchPending_ = false;
    windowRequestPending_ = false;
    waitingForPlaybackData_ = false;
    analysisPanel_->invalidate();
    syncVideoToPlayback();
    setLoading(true);
    statusKey_ = "app.status.file_opening";
    statusParams_ = {{"path", path}};
    retranslateUi();
}

void MainWindow::showFileOpenResult(const FileOpenResult& result) {
    if (deviceWaveformActive_) {
        // Connecting a device is the newer view request. A file open or
        // prefetch dispatched earlier must not replace that device view.
        setLoading(false); openingFile_ = false;
        playbackPrefetchPending_ = windowRequestPending_ = waitingForPlaybackData_ = false;
        return;
    }
    setLoading(false);
    const bool sameSession = !openingFile_ && hasCurrentFile_ && currentFile_.session.path == result.session.path;
    if (!sameSession) cancelScrubPreview();
    if (sameSession && playbackPanel_->isProgressSliderDown()) {
        // The reader has one in-flight operation. A completed older target
        // must never replace the view under the latest pointer position.
        scrubRequestPending_ = false;
        playbackPrefetchPending_ = false;
        windowRequestPending_ = false;
        const double start = viewportStart(scrubPreviewPosition_);
        const double end = std::min(signalDurationSeconds_, start + viewState_.windowSeconds);
        const double tolerance = result.waveform.fs > 0.0 ? 1.0 / result.waveform.fs : 1e-6;
        const bool coversTarget = !result.waveform.data.empty()
            && result.waveform.t0 <= start + tolerance && result.waveform.t1 + tolerance >= end;
        if (coversTarget) {
            rawWaveform_ = normalizedSignalWindow(result.waveform);
    rawWaveform_.sourceId=result.session.path;
    rawWaveform_.streamId=result.session.capture.value("stream_key").toString();
            currentFile_.waveform = selectedWaveform();
            waveformWidget_->setSlice(currentFile_.waveform);
            previewScrubPosition(scrubPreviewPosition_);
        } else if (!cacheCoversPosition(scrubPreviewPosition_)) {
            if (std::abs(result.waveform.t0 - start) <= tolerance) {
                showFileOpenError(makeError("reader.slice_out_of_range", {
                    {"handle", result.session.handle}, {"t0", result.waveform.t0},
                    {"t1", result.waveform.t1}, {"duration", signalDurationSeconds_},
                }));
            } else {
                scrubPreviewTimer_.start();
            }
        }
        return;
    }
    const bool prefetched = sameSession && playbackPrefetchPending_;
    const double tolerance = result.waveform.fs > 0.0 ? 1.0 / result.waveform.fs : 1e-6;
    if (prefetched && (result.waveform.data.empty()
        || result.waveform.t0 > viewportStart(playback_.position()) + tolerance
        || result.waveform.t1 + tolerance < playbackPrefetchEnd_)) {
        // A successful but short response must not start an endless sequence
        // of identical prefetches. Keep the last usable display and stop.
        showFileOpenError(makeError("reader.slice_out_of_range", {
            {"handle", result.session.handle}, {"t0", result.waveform.t0},
            {"t1", result.waveform.t1}, {"duration", signalDurationSeconds_},
        }));
        return;
    }
    openingFile_ = false;
    currentFile_ = result;
    rawWaveform_ = normalizedSignalWindow(result.waveform);
    rawWaveform_.sourceId=result.session.path;
    rawWaveform_.streamId=result.session.capture.value("stream_key").toString();
    hasCurrentFile_ = true;
    for (QAction* action : {toggleChannelsAction_, toggleAnalysisAction_, toggleVideoAction_})
        action->setEnabled(true);
    if (!sameSession && recordController_ != nullptr && recordController_->isActive()) {
        recordController_->stop();
    }
    if (!sameSession) {
        // Overrides belong to this file's output-channel identities, not a
        // coincidentally matching index in the next file (or sample rate).
        if (isCaptureReplay()) viewState_.setWindowSeconds(2.0);
        waveformWidget_->setAmplitudeZoom(1);
        resetBrowserChannelSelections();
        processingState_.clearAllChannelBandpass(); processingState_.perChannelNotch.clear();
        processingPanel_->clearChannels();
    }
    playbackPrefetchPending_ = false;
    windowRequestPending_ = false;
    waitingForPlaybackData_ = false;
    playbackElapsed_.restart();
    if (prefetched) {
        currentFile_.waveform = selectedWaveform();
        waveformWidget_->setSlice(currentFile_.waveform);
        updatePlaybackViewport();
        // 未播放时立即重算；播放中的预取结果仍按 500ms 节流合并。
        if (!playback_.isPlaying()) analysisPanel_->requestRefresh();
        else analysisPanel_->requestPlaybackRefresh();
        playbackElapsed_.restart();
        syncVideoToPlayback();
        return;
    }
    centralStack_->setCurrentWidget(waveformWidget_);
    browserToolbar_->show();
    signalToolColumn_->show();
    playbackBar_->show();
    if (!sameSession) {
        // The initial reader window is a cache, not the visible time span.
        // In particular capture replay loads 10 s but defaults to a 2 s view.
        playbackViewportActive_ = true;
        const QSignalBlocker blocker(playbackPanel_->progressSlider());
        playbackPanel_->progressSlider()->setSliderDown(false);
        playback_.pause();
        playbackTimer_.stop();
        signalDurationSeconds_ = result.session.duration;
        updatePlaybackDuration();
        playback_.seek(result.waveform.t0);
        const QSignalBlocker positionBlocker(positionSpin_);
        positionSpin_->setRange(0.0, playback_.duration());
        positionSpin_->setValue(playback_.position());
        QVector<QPair<double, QString>> events;
        events.reserve(result.session.events.size());
        for (const SidecarEvent& event : result.session.events) {
            events.push_back({event.time, event.label});
        }
        markerStore_.replaceFromEvents(events);
    }
    if (!sameSession) {
        parameterPanel_->show();
        toggleChannelsAction_->setChecked(true);
        toggleAnalysisAction_->setChecked(true);
        updateAnalysisSidebar();
    }
    refreshBrowserControls();
    refreshProcessingControls();
    applyProcessingAndDisplay();
    analysisPanel_->refreshInputControls();
    refreshPersistentStatus();
    refreshPlaybackControls();
    refreshMarkerControls();
    playbackElapsed_.restart();
    syncVideoToPlayback();
}

void MainWindow::showFileOpenError(const AppError& error) {
    if (deviceWaveformActive_) {
        setLoading(false); openingFile_ = false;
        playbackPrefetchPending_ = windowRequestPending_ = waitingForPlaybackData_ = false;
        return;
    }
    cancelScrubPreview();
    setLoading(false);
    playbackPrefetchPending_ = false;
    windowRequestPending_ = false;
    waitingForPlaybackData_ = false;
    openingFile_ = false;
    playback_.pause();
    playbackTimer_.stop();
    syncVideoToPlayback();
    refreshPlaybackControls();
    statusKey_ = "app.status.file_failed";
    lastError_ = error;
    statusParams_ = {};
    if (!hasCurrentFile_) {
        emptyStateKey_ = QString("error.%1").arg(error.code);
        emptyStateParams_ = error.params;
        centralStack_->setCurrentWidget(emptyPage_);
    }
    retranslateUi();
}

void MainWindow::setBrowserViewState(const WaveformViewState& state) {
    viewState_ = state;
    refreshBrowserControls();
    applyBrowserStateToWaveform();
}

void MainWindow::setFirstVisibleChannelForBrowser(int channel) {
    viewState_.setFirstVisibleChannel(channel);
    refreshBrowserControls();
    applyBrowserStateToWaveform();
}

void MainWindow::setChannelVisibleForBrowser(int channel, bool visible) {
    viewState_.setChannelVisible(channel, visible);
    refreshBrowserControls();
    applyBrowserStateToWaveform();
}

void MainWindow::setOpenFileHandler(std::function<void(const QString&)> handler) {
    openFileHandler_ = std::move(handler);
}

void MainWindow::setWindowRequestHandler(std::function<void(const QString&, double, double)> handler) {
    windowRequestHandler_ = std::move(handler);
}

void MainWindow::setExportMarkersHandler(std::function<SidecarResponse(const QString&, const QVector<SidecarEvent>&)> handler) {
    exportMarkersHandler_ = std::move(handler);
}

void MainWindow::setBrowserWindowSecondsForBrowser(double seconds) {
    if (timeWindowSpin_ != nullptr) {
        timeWindowSpin_->setValue(seconds);
        return;
    }
    viewState_.setWindowSeconds(seconds);
    applyBrowserStateToWaveform();
}

void MainWindow::applyBrowserStateToWaveform() {
    if(deviceWaveformActive_){displayLiveSignal();return;}
    waveformWidget_->setViewState(viewState_);
    if (!hasCurrentFile_) {
        return;
    }
    updatePlaybackViewport();

    const WaveformDisplayModel model = waveformDisplayModel(currentFile_.waveform, viewState_, 0);
    statusKey_ = waveformWidget_->autoScaleEnabled() ? "app.status.file_window_auto" : activeSignal().unit=="uV"?"app.status.file_window":"app.signal.window";
    statusParams_ = {
        {"format", currentFile_.session.format},
        {"t0", waveformWidget_->timeRange().first},
        {"t1", waveformWidget_->timeRange().second},
        {"amplitude", viewState_.amplitudeUv},
        {"unit",activeSignal().unit},
        {"n_visible", static_cast<int>(model.data.size())},
    };
    retranslateUi();
}

void MainWindow::refreshProcessingControls() {
    if (processingPanel_ == nullptr) {
        return;
    }
    processingPanel_->refreshFromState(processingState_);
}

void MainWindow::onProcessingUiChanged() {
    if (processingPanel_ == nullptr) {
        return;
    }
    const auto previousReference = processingState_.referenceMode;
    processingPanel_->writeToState(processingState_);
    if ((previousReference == dsp::ReferenceMode::Bipolar) != (processingState_.referenceMode == dsp::ReferenceMode::Bipolar)) {
        processingState_.filterChannels.clear();
        rebuildChannelControls();
    }
    refreshProcessingControls();
    applyProcessingAndDisplay();
}

bool MainWindow::hasActiveSignal() const {return deviceWaveformActive_?!liveRawSignal_.data.empty():hasCurrentFile_;}
const WaveformSlice& MainWindow::activeSignal() const {return deviceWaveformActive_?(waveformProcessed_?liveProcessedSignal_:liveRawSignal_):currentFile_.waveform;}
const WaveformSlice& MainWindow::activeRawSignal() const {return deviceWaveformActive_?liveRawSignal_:rawWaveform_;}
void MainWindow::refreshLiveSignal(double start,double end,bool frozen,int channel,double seconds){
    if(!deviceWaveformActive_)return;
    viewState_.setWindowSeconds(seconds);
    {const QSignalBlocker block(timeWindowSpin_);timeWindowSpin_->setValue(seconds);}
    const bool redraw=liveFrozen_!=frozen || liveRange_!=std::make_pair(start,end) || liveChannel_!=channel;
    liveFrozen_=frozen;liveRange_={start,end};liveChannel_=channel;
    if(redraw && frozen){displayLiveSignal();analysisPanel_->requestRefresh();}
    if(!frozen && (!liveReadElapsed_.isValid() || liveReadElapsed_.elapsed()>=200)){
        liveReadElapsed_.start();acquisitionController_->requestSignalWindow(liveStreamKey_,processingState_,processingModeCombo_->currentIndex()==1,viewState_.windowSeconds);
    }
}
void MainWindow::displayLiveSignal(){
    if(!deviceWaveformActive_ || !hasActiveSignal())return;
    auto display=viewState_;
    if(liveChannel_>=0)for(int c=0;c<static_cast<int>(activeSignal().data.size());++c)display.setChannelVisible(c,c==liveChannel_);
    waveformWidget_->setSlice(activeSignal());waveformWidget_->setViewState(display);
    waveformWidget_->setMarkers(markerStore_.markers());waveformWidget_->setMarkerModeEnabled(markerModeAction_->isChecked());
    const double end=std::min(liveRange_.second,activeSignal().t1);
    waveformWidget_->setTimeRange(std::max(activeSignal().t0,end-viewState_.windowSeconds),end);
    refreshWaveformInteractions();
    waveformWidget_->setAxisLabels(i18n_->text("app.analysis.time"),i18n_->text(activeSignal().unit=="uV"?"app.analysis.amplitude":"app.device.signal_amplitude"));
}
WaveformSlice MainWindow::selectedWaveform() {
    if(!waveformProcessed_)return rawWaveform_;
    try {
        SignalProcessor processor;
        return processor.process(rawWaveform_, processingState_, processingModeCombo_ && processingModeCombo_->currentIndex() == 1);
    } catch (const std::exception& error) {
        auto code = QString::fromUtf8(error.what());
        if (!code.startsWith("signal.")) code = QStringLiteral("signal.invalid_window");
        waveformProcessed_ = false;
        const QSignalBlocker block(waveformDataCombo_);
        waveformDataCombo_->setCurrentIndex(0);
        statusBar()->showMessage(i18n_->text(QString("error.%1").arg(code)), 5000);
        return rawWaveform_;
    }
}

void MainWindow::applyProcessingAndDisplay() {
    if(deviceWaveformActive_) {
        acquisitionController_->cancelSignalWindow();liveReadElapsed_.invalidate();analysisPanel_->invalidate();
        if(liveFrozen_ && !liveRawSignal_.data.empty()) {
            try{SignalProcessor p;liveProcessedSignal_=p.process(liveRawSignal_,processingState_,processingModeCombo_->currentIndex()==1);displayLiveSignal();analysisPanel_->requestRefresh();}
            catch(const std::exception& e){statusBar()->showMessage(i18n_->text(QString("error.%1").arg(QString::fromUtf8(e.what()))),5000);}
        }
        rebuildChannelControls();
        return;
    }
    if (!hasCurrentFile_) {
        return;
    }
    analysisPanel_->invalidate();
    try{currentFile_.waveform=selectedWaveform();}
    catch(const std::exception& e){statusBar()->showMessage(i18n_->text(QString("error.%1").arg(QString::fromUtf8(e.what()))),5000);return;}
    waveformWidget_->setSlice(currentFile_.waveform);
    analysisPanel_->refreshInputControls();
    rebuildChannelControls();
    viewState_.firstVisibleChannel = std::clamp(viewState_.firstVisibleChannel, 0, std::max(0, channelCount() - 1));
    refreshBrowserControls();
    applyBrowserStateToWaveform();
    analysisPanel_->requestRefresh();
}

void MainWindow::setProcessingViewStateForBrowser(const ProcessingViewState& state) {
    processingState_ = state;
    refreshProcessingControls();
    applyProcessingAndDisplay();
}

QString MainWindow::processingSummary() const {
    return processingState_.summary();
}

QString MainWindow::browserStatusText() const {
    return statusBar()->currentMessage();
}

QString MainWindow::channelCheckSummary() const {
    QStringList parts;
    const auto names = channelRowNames();
    for (int channel = 0; channel < names.size(); ++channel)
        parts.push_back(QString("%1:%2").arg(names[channel], viewState_.isChannelVisible(channel) ? "on" : "off"));
    return parts.join(",");
}

QString MainWindow::visibleDisplayChannelSummary() const {
    if (!hasCurrentFile_) {
        return {};
    }

    QStringList parts;
    const int nChannels = channelCount();
    const int first = std::min(std::max(0, viewState_.firstVisibleChannel), nChannels);
    for (int channel = first; channel < nChannels; ++channel) {
        if (viewState_.isChannelVisible(channel)) {
            parts.push_back(QString::number(channel));
        }
    }
    return parts.join(",");
}

QString MainWindow::browserControlSummary() const {
    return QString("first=%1 visible=%2 checks=%3")
        .arg(viewState_.firstVisibleChannel)
        .arg(visibleDisplayChannelSummary())
        .arg(channelCheckSummary());
}

}  // namespace bf
