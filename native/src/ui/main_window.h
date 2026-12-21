#pragma once

#include "controller/file_open_controller.h"
#include "render/processing_view_state.h"
#include "controller/marker_store.h"
#include "controller/playback_state.h"
#include "render/waveform_view_state.h"
#include "controller/export_controller.h"
#include "controller/record_controller.h"
#include "core/app_error.h"
#include "core/version.h"
#include "i18n/i18n_service.h"
#include "ui/eeg_playback_panel.h"
#include "ui/eeg_processing_panel.h"
#include "ui/waveform_widget.h"
#include "ui/video_panel.h"
#include "ui/collapsible_panel.h"
#include "ui/device_workspace.h"

#include <QActionGroup>
#include <QCheckBox>
#include <QComboBox>
#include <QDockWidget>
#include <QDialog>
#include <QDoubleSpinBox>
#include <QLabel>
#include <QMainWindow>
#include <QMenu>
#include <QJsonObject>
#include <QPushButton>
#include <QSlider>
#include <QElapsedTimer>
#include <QScrollArea>
#include <QStackedWidget>
#include <QSpinBox>
#include <QTabWidget>
#include "ui/control_bar.h"
#include <QSplitter>
#include <QVector>
#include <QVBoxLayout>
#include <QTableWidget>
#include <QTimer>

#include <functional>

namespace bf {

class FloatingParameterPanel;
class ExportSettingsWidget;
class IcaWorkspaceLauncher;
class AppWordmark;

class AnalysisPanel;

class MainWindow : public QMainWindow {
public:
    MainWindow(const VersionInfo& version, I18nService* i18n, const QString& repoRoot = {}, QWidget* parent = nullptr);

    void retranslateUi();
    void setSidecarConnecting();
    void setSidecarConnected();
    void setSidecarFailed(const AppError& error);
    void showFileOpenLoading(const QString& path);
    void showFileOpenResult(const FileOpenResult& result);
    void showFileOpenError(const AppError& error);
    void setBrowserViewState(const WaveformViewState& state);
    QString browserStatusText() const;
    void setFirstVisibleChannelForBrowser(int channel);
    void setChannelVisibleForBrowser(int channel, bool visible);
    QString browserControlSummary() const;
    QString processingSummary() const;
    void setCloseFileHandler(std::function<void()> handler) { closeFileHandler_ = std::move(handler); }
    void setOpenFileHandler(std::function<void(const QString&)> handler);
    void setOpenCaptureHandler(std::function<void(const QString&, const QString&)> handler) { openCaptureHandler_ = std::move(handler); }
    void setLogLocationHandler(std::function<bool(const QString&)> handler) { logLocationHandler_ = std::move(handler); }
    void setWindowRequestHandler(std::function<void(const QString&, double, double)> handler);
    void setBrowserWindowSecondsForBrowser(double seconds);
    void setExportMarkersHandler(std::function<SidecarResponse(const QString&, const QVector<SidecarEvent>&)> handler);
    void openPathForBrowser(const QString& path);
    void setProcessingViewStateForBrowser(const ProcessingViewState& state);
    const WaveformSlice& signalWindow(bool original=false) const {return original?activeRawSignal():activeSignal();}
    ProcessingViewState processingViewState() const { return processingState_; }
    bool loadVideoForBrowser(const QString& path);
    QString videoStatusSummary() const;
    QString recordStatusSummary() const;
    QString exportStatusSummary() const;

protected:
    void closeEvent(QCloseEvent* event) override;
    void resizeEvent(QResizeEvent* event) override;

private:
    void buildFixedWorkspace();
    void updateSignalWorkspaceLayout();
    QSplitter* signalWorkspaceSplitter_ = nullptr;
    QSplitter* signalToolColumn_ = nullptr;
    QWidget* signalPage_ = nullptr;
    QSplitter* signalAnalysisPane_ = nullptr;
    QTabWidget* compactSignalTabs_ = nullptr;
    bool compactSignalLayout_ = false;
    void buildViewMenu();
    IcaWorkspaceLauncher* icaLauncher_ = nullptr;
    void updateAnalysisSidebar();
    void buildThemeMenu();
    void applyTheme(bool dark);
    void refreshPersistentStatus();
    void refreshDeviceStatus();
    void openDeviceConnections();
    void showDeviceWaveform();
    bool hasActiveSignal() const;
    const WaveformSlice& activeSignal() const;
    const WaveformSlice& activeRawSignal() const;
    void refreshLiveSignal(double start,double end,bool frozen,int channel,double seconds);
    void displayLiveSignal();
    QString processingDescription() const;
    WaveformSlice selectedWaveform();
    QString currentModeKey() const;
    void buildFileMenu();
    void buildDeviceMenu();
    void buildToolsMenu();
    void buildLanguageMenu();
    void buildBrowserControls();
    void buildProcessingControls();
    void buildAnalysisDock();
    void chooseFile();
    void refreshInputActions();
    void chooseCapture();
    bool isCaptureReplay() const;
    void refreshSignalTools();
    void refreshWaveformInteractions();
    void resetWaveformView();
    void resetBrowserChannelSelections();
    void setFileViewport(double start, double seconds);
    void chooseVideo();
    void buildVideoDock(QMainWindow* host);
    void buildRecordControls();
    void toggleRecording();
    void exportSegment();
    void syncVideoToPlayback();
    void updatePlaybackDuration();
    void requestWindow(double t0, bool keepViewport = false);
    void cancelScrubPreview();
    void previewScrubPosition(double position);
    void requestScrubPreview();
    double viewportStart(double position) const;
    bool cacheCoversPosition(double position) const;
    void updatePlaybackViewport();
    void requestPlaybackPrefetch();
    void setLoading(bool loading);
    void refreshBrowserControls();
    void refreshProcessingControls();
    void applyBrowserStateToWaveform();
    void applyProcessingAndDisplay();
    void rebuildChannelControls();
    void buildPlaybackControls();
    void buildMarkerPage();
    void refreshPlaybackControls();
    void refreshMarkerControls();
    void togglePlayback();
    void advancePlayback();
    void addMarkerAt(double time);
    void deleteSelectedMarker();
    void clearMarkers();
    void exportMarkers();
    void onProcessingUiChanged();
    // Write the current global bandpass as a per-channel override on every
    // currently visible channel.
    // Remove all per-channel bandpass overrides.
    QStringList channelRowNames() const;
    QString channelCheckSummary() const;
    QString visibleDisplayChannelSummary() const;
    int channelCount() const;

    VersionInfo version_;
    QString repoRoot_;
    I18nService* i18n_ = nullptr;
    AcquisitionController* acquisitionController_ = nullptr;
    DeviceWorkspace* deviceWorkspace_ = nullptr;
    QDialog* deviceDialog_ = nullptr;
    QWidget* deviceLiveControls_ = nullptr;
    bool deviceWaveformActive_ = false;
    QPushButton* deviceStatusButton_ = nullptr;
    bool deviceShutdownPending_ = false;
    bool deviceShutdownApproved_ = false;
    QStackedWidget* centralStack_ = nullptr;
    QWidget* emptyPage_ = nullptr;
    AppWordmark* welcomeWordmark_ = nullptr;
    QLabel* centralLabel_ = nullptr;
    QPushButton* openButton_ = nullptr;
    WaveformWidget* waveformWidget_ = nullptr;
    QMenu* fileMenu_ = nullptr;
    QMenu* deviceMenu_ = nullptr;
    QAction* deviceManageAction_ = nullptr;
    QAction* deviceOpenLogsAction_ = nullptr;
    std::function<bool(const QString&)> logLocationHandler_;
    QAction* openAction_ = nullptr;
    bool fileMenuLoading_ = false;
    QAction* openVideoAction_ = nullptr;
    QAction* quitAction_ = nullptr;
    QMenu* languageMenu_ = nullptr;
    QMenu* viewMenu_ = nullptr;
    QMenu* themeMenu_ = nullptr;
    QActionGroup* themeGroup_ = nullptr;
    QAction* lightThemeAction_ = nullptr;
    QAction* darkThemeAction_ = nullptr;
    QAction* toggleChannelsAction_ = nullptr;
    QAction* toggleAnalysisAction_ = nullptr;
    QAction* toggleVideoAction_ = nullptr;
    QLabel* statusFileLabel_ = nullptr;
    QLabel* statusModeLabel_ = nullptr;
    QLabel* recordingStatusLabel_ = nullptr;
    bool recordingStatusVisible_ = false;
    bool darkTheme_ = false;
    QActionGroup* languageGroup_ = nullptr;
    QVector<QAction*> languageActions_;
    ControlBar* playbackToolbar_ = nullptr;
    QWidget* playbackBar_ = nullptr;
    FloatingParameterPanel* parameterPanel_ = nullptr;
    QWidget* progressRow_ = nullptr;
    QAction* waveformPreviewAction_ = nullptr;
    ControlBar* browserToolbar_ = nullptr;
    QLabel* waveformDataLabel_ = nullptr;
    QComboBox* waveformDataCombo_ = nullptr;
    bool waveformProcessed_ = true;
    QAction* previousWindowAction_ = nullptr;
    QAction* nextWindowAction_ = nullptr;
    QLabel* positionLabel_ = nullptr;
    QDoubleSpinBox* positionSpin_ = nullptr;
    QLabel* timeWindowLabel_ = nullptr;
    QDoubleSpinBox* timeWindowSpin_ = nullptr;
    QCheckBox* autoAmplitudeCheck_ = nullptr;
    QLabel* amplitudeLabel_ = nullptr;
    QDoubleSpinBox* amplitudeSpin_ = nullptr;
    QDockWidget* channelDock_ = nullptr;
    QAction* playAction_ = nullptr;
    EegPlaybackPanel* playbackPanel_ = nullptr;
    QTableWidget* markerTable_ = nullptr;
    CollapsiblePanel* markerPanel_ = nullptr;
    QPushButton* deleteMarkerButton_ = nullptr;
    QPushButton* clearMarkersButton_ = nullptr;
    QPushButton* exportMarkersButton_ = nullptr;
    QAction* markerModeAction_ = nullptr;
    QDockWidget* videoDock_ = nullptr;
    QAction* recordAction_ = nullptr;
    QAction* exportSegmentAction_ = nullptr;
    RecordController* recordController_ = nullptr;
    ExportController* exportController_ = nullptr;
    ExportSettingsWidget* exportSettings_ = nullptr;
    RecordSummary lastRecordSummary_;
    SidecarExportResult lastExportResult_;
    bool exportRunning_ = false;
    double recordSourceStart_ = 0.0;
    QElapsedTimer recordElapsed_;
    QTimer recordUiTimer_;
    QString recordOutputDir_;
    bool recordBlinkVisible_ = false;
    VideoPanel* videoPanel_ = nullptr;

    EegProcessingPanel* processingPanel_ = nullptr;

    QDockWidget* analysisDock_ = nullptr;
    AnalysisPanel* analysisPanel_ = nullptr;

    bool refreshingBrowserControls_ = false;
    std::function<void(const QString&)> openFileHandler_;
    std::function<void()> closeFileHandler_;
    std::function<void(const QString&, const QString&)> openCaptureHandler_;
    QWidget* captureBar_ = nullptr;
    QComboBox* captureStreamCombo_ = nullptr;
    QLabel *captureStreamLabel_ = nullptr, *captureSummary_ = nullptr;
    QAction* openCaptureAction_ = nullptr;
    WaveformSlice liveRawSignal_, liveProcessedSignal_;
    QComboBox* processingModeCombo_ = nullptr;
    QString liveStreamKey_;
    bool liveFrozen_ = false;
    int liveChannel_ = -1;
    std::pair<double,double> liveRange_{0,2};
    QElapsedTimer liveReadElapsed_;
    std::function<void(const QString&, double, double)> windowRequestHandler_;
    WaveformViewState viewState_;
    ProcessingViewState processingState_;
    FileOpenResult currentFile_;
    std::function<SidecarResponse(const QString&, const QVector<SidecarEvent>&)> exportMarkersHandler_;
    WaveformSlice rawWaveform_;
    bool hasCurrentFile_ = false;
    QString statusKey_ = "app.status.ready";
    QJsonObject statusParams_;
    QString emptyStateKey_ = "app.main.empty_state";
    PlaybackState playback_;
    double signalDurationSeconds_ = 0.0;
    MarkerStore markerStore_;
    QString liveMarkerSource_;
    QTimer playbackTimer_;
    QElapsedTimer playbackElapsed_;
    bool refreshingMarkerControls_ = false;
    bool playbackPrefetchPending_ = false;
    double playbackPrefetchEnd_ = 0.0;
    bool windowRequestPending_ = false;
    bool waitingForPlaybackData_ = false;
    bool openingFile_ = false;
    bool playbackViewportActive_ = false;
    QTimer scrubPreviewTimer_;
    double scrubPreviewPosition_ = 0.0;
    double scrubDisplayedPosition_ = 0.0;
    bool scrubPreviewDisplayed_ = false;
    bool scrubRequestPending_ = false;
    QJsonObject emptyStateParams_;
    AppError lastError_;
};

}  // namespace bf
