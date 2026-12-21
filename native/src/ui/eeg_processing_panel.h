#pragma once

#include "render/processing_view_state.h"

#include <QObject>
#include <QStringList>
#include <QVector>

class QCheckBox;
class QComboBox;
class QDoubleSpinBox;
class QLabel;
class QScrollArea;
class QSpinBox;
class QVBoxLayout;
class QWidget;

namespace bf {

class I18nService;
struct WaveformViewState;

class EegProcessingPanel : public QObject {
    Q_OBJECT
public:
    explicit EegProcessingPanel(QObject* parent = nullptr);

    QWidget* buildChannelWidget(QWidget* parent);
    QWidget* buildReferenceWidget(QWidget* parent);
    void addSourceControls(QWidget* controls);
    void refreshFromState(const ProcessingViewState& state);
    void writeToState(ProcessingViewState& state) const;
    void setChannels(const QStringList& names, double fs, bool processed,
                     const ProcessingViewState& state, const WaveformViewState& visibility);
    void clearChannels();
    void retranslateUi(I18nService* i18n);

signals:
    void changed();
    void globalFilterScopeChanged(bool applyToAllChannels);
    void globalBandpassChanged(ChannelBandpassUi setting);
    void globalNotchChanged(ChannelNotchUi setting);
    void channelVisibilityChanged(int channel, bool visible);
    void channelBandpassChanged(int channel, ChannelBandpassUi setting);
    void channelNotchChanged(int channel, ChannelNotchUi setting);

private:
    struct Row {
        QWidget* widget;
        QCheckBox* visible;
        QDoubleSpinBox* lowpass;
        QCheckBox* lowpassEnabled;
        QDoubleSpinBox* highpass;
        QCheckBox* highpassEnabled;
        QDoubleSpinBox* notch;
        QSpinBox* multiple;
        QCheckBox* notchEnabled;
        bool invalidBandpass = false;
        bool invalidNotch = false;
    };
    void addRow(int index);
    Row& filterRow(int index);
    void refreshRow(Row& row, const ChannelBandpassUi& cutoff, const ChannelNotchUi& notch,
                    bool editable, bool resetValidation);
    void translateRow(const Row& row, const QString& name, const char* scopeKey);
    bool commitBandpass(int index);
    bool commitNotch(int index);
    void translateRows();
    void showInvalid(QDoubleSpinBox* field, bool invalid);

    I18nService* i18n_ = nullptr;
    QLabel* title_ = nullptr;
    QLabel* globalName_ = nullptr;
    QLabel* lowpassHeader_ = nullptr;
    QLabel* highpassHeader_ = nullptr;
    QLabel* notchHeader_ = nullptr;
    QLabel* referenceLabel_ = nullptr;
    QComboBox* referenceCombo_ = nullptr;
    QScrollArea* channelScroll_ = nullptr;
    QVBoxLayout* channelLayout_ = nullptr;
    QVBoxLayout* rowLayout_ = nullptr;
    Row globalRow_{};
    QVector<Row> rows_;
    QStringList names_;
    QString locale_;
    double fs_ = 0.0;
    bool processed_ = false;
};

}  // namespace bf
