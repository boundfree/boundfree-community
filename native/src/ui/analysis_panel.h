#pragma once

#include "controller/analysis_service.h"
#include "i18n/i18n_service.h"
#include "render/waveform_slice.h"

#include <QElapsedTimer>
#include <QString>
#include <QWidget>

#include <array>
#include <functional>

class QCheckBox;
class QComboBox;
class QDockWidget;
class QDoubleSpinBox;
class QLabel;
class QPushButton;
class QSpinBox;
class QTabWidget;

namespace bf {

class SpectrogramWidget;
class SpectrumWidget;

// 面板发起请求时由 MainWindow 现算的输入快照。
// signal 只在一次同步调用内有效：面板不缓存该指针，也不把它带进异步路径，
// 请求本身把所需样本复制进 AnalysisRequest。
struct AnalysisInputContext {
    const WaveformSlice* signal = nullptr;  // 当前活动信号，含原始/处理后选择
    double windowStart = 0.0;               // WaveformWidget::timeRange().first
    double windowEnd = 0.0;                 // 同上 .second
    bool requestBlocked = false;            // 打开文件、等待窗口或拖动进度条期间不发起请求
};

// 分析面板：PSD/FFT、STFT、相干性与事件标注的控件、请求记账和结果渲染。
// 从 MainWindow 提取；dock 的创建、固定化、加入分隔器和显隐仍归 MainWindow，
// 面板负责 dock 内容与标题，并在信号变化时更新通道选项和 Nyquist 上限。
class AnalysisPanel final : public QWidget {
public:
    using InputProvider = std::function<AnalysisInputContext()>;

    AnalysisPanel(QDockWidget* dock, I18nService* i18n);
    void addMarkerPage(QWidget* page);

    // 由 MainWindow 在构造后设置一次，之后按当前浏览/设备状态现算输入。
    void setInputProvider(InputProvider provider);

    void refreshInputControls();

    // 用户操作与设备后台帧共用的请求入口；background 保留原有的
    // “同页且 pending 时合并”与“保留当前结果”语义。
    void requestRefresh(bool background = false);
    // 播放推进与预取窗口两处的 500ms 节流（后台刷新）。计时节拍属于面板：每次请求末尾重启，
    // 所以“何时调用”留在 MainWindow，“是否到期”在这里判断；未播放的前台刷新直接走
    // requestRefresh()，不经过这里。
    void requestPlaybackRefresh();
    void invalidate();

    void retranslateUi();
    void setDarkTheme(bool dark);
    void resetChannelSelections();

    // 分析页里隐藏的“发送当前选择到分离工作区”按钮：两个动作都归 MainWindow。

private:
    AnalysisInputContext currentInput() const;
    QString analysisUnitLabel(AnalysisKind kind, const QString& unit, bool db) const;
    void clearAnalysisPlot(int page);
    void refreshAnalysisPage(int page);
    void renderAnalysisResult(int page);
    void handleAnalysisCompleted(int generation, const AnalysisResult& result);
    void handleAnalysisFailed(int generation, const QString& code, const QString& detail);

    QDockWidget* dock_ = nullptr;
    I18nService* i18n_ = nullptr;
    InputProvider inputProvider_;

    QTabWidget* analysisTabs_ = nullptr;
    QWidget* markerPage_ = nullptr;
    QLabel* coherenceALabel_ = nullptr;
    QLabel* coherenceBLabel_ = nullptr;
    QLabel* coherenceFmaxLabel_ = nullptr;
    QComboBox* psdChannelCombo_ = nullptr;
    QComboBox* psdModeCombo_ = nullptr;
    QCheckBox* psdDbCheck_ = nullptr;
    QSpinBox* psdFmaxSpin_ = nullptr;
    SpectrumWidget* spectrumWidget_ = nullptr;
    QLabel* psdBandSummaryLabel_ = nullptr;
    QComboBox* stftChannelCombo_ = nullptr;
    QComboBox* stftResolutionCombo_ = nullptr;
    QSpinBox* stftFmaxSpin_ = nullptr;
    SpectrogramWidget* spectrogramWidget_ = nullptr;
    QComboBox* coherenceACombo_ = nullptr;
    QComboBox* coherenceBCombo_ = nullptr;
    QSpinBox* coherenceFmaxSpin_ = nullptr;
    QLabel* coherenceSummaryLabel_ = nullptr;
    SpectrumWidget* coherenceWidget_ = nullptr;
    AnalysisService* analysisService_ = nullptr;
    int analysisGeneration_ = 0;
    int requestedAnalysisPage_ = -1;
    enum class AnalysisDisplayState { Idle, Pending, Ready, Empty, Failed };
    struct AnalysisPageState {
        AnalysisDisplayState state = AnalysisDisplayState::Idle;
        AnalysisResult result;
        AnalysisKind kind = AnalysisKind::Psd;
        QString channel;
        QString errorCode;
        QString unit = "uV";
        bool partialWindow = false;
        double start = 0.0;
        double end = 0.0;
        double fmax = 100.0;
        bool asDb = false;
    };
    std::array<AnalysisPageState, 3> analysisPages_;
    AnalysisPageState pendingAnalysis_;
    bool analysisRequestPending_ = false;
    std::array<QLabel*, 3> analysisTitleLabels_{};
    std::array<QLabel*, 3> analysisStatusLabels_{};
    std::array<QLabel*, 3> analysisLegendLabels_{};
    std::array<QLabel*, 3> analysisSummaryLabels_{};
    bool refreshingAnalysisControls_ = false;
    QElapsedTimer analysisElapsed_;
};

}  // namespace bf
