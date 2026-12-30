#include "ui/eeg_processing_panel.h"
#include "i18n/i18n_service.h"
#include "render/waveform_view_state.h"
#include "ui/fluent_controls.h"

#include <QApplication>
#include <QComboBox>
#include <QDoubleSpinBox>
#include <QHBoxLayout>
#include <QLabel>
#include <QScrollArea>
#include <QSignalBlocker>
#include <QSpinBox>
#include <QStyle>
#include <QVBoxLayout>

#include <algorithm>

namespace bf {
namespace {

constexpr int checkWidth = 21;
constexpr int nameWidth = 68;
constexpr int frequencyWidth = 55;
constexpr int multipleWidth = 37;
constexpr int groupSpacing = 3;
constexpr int cutoffWidth = frequencyWidth + checkWidth + groupSpacing;
constexpr int notchWidth = cutoffWidth + multipleWidth + groupSpacing;

class ChannelNameLabel final : public QLabel {
public:
    ChannelNameLabel(const QString& name, QWidget* parent) : QLabel(parent), name_(name) {
        setTextFormat(Qt::PlainText);
        setMinimumWidth(nameWidth);
        setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Preferred);
        setToolTip(name_);
        setAccessibleName(name_);
    }

protected:
    void resizeEvent(QResizeEvent* event) override {
        QLabel::resizeEvent(event);
        setText(fontMetrics().elidedText(name_, Qt::ElideRight, width()));
    }

private:
    QString name_;
};

QHBoxLayout* channelLine(QWidget* row) {
    auto* layout = new QHBoxLayout(row);
    layout->setContentsMargins(4, 0, 4, 0);
    layout->setSpacing(5);
    return layout;
}

QHBoxLayout* filterGroup(QHBoxLayout* line, int width) {
    auto* group = new QWidget(line->parentWidget());
    group->setFixedWidth(width);
    auto* layout = new QHBoxLayout(group);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(groupSpacing);
    line->addWidget(group);
    return layout;
}

bool usable(double frequency, double fs) {
    return frequency > 0 && frequency < fs / 2.0;
}

double defaultFrequency(double frequency, double fallback, double fs) {
    if (frequency > 0) return frequency;
    // Use a useful starting value for low-rate data as well.
    return std::max(.01, std::min(fallback, fs / 4.0));
}

}  // namespace

EegProcessingPanel::EegProcessingPanel(QObject* parent) : QObject(parent) {}

QWidget* EegProcessingPanel::buildChannelWidget(QWidget* parent) {
    auto* page = new QWidget(parent);
    channelLayout_ = new QVBoxLayout(page);
    channelLayout_->setContentsMargins(0, 0, 0, 0);
    channelLayout_->setSpacing(4);
    title_ = new QLabel(page);
    title_->setObjectName("eegChannelHeading");
    auto titleFont = workbenchFont();
    titleFont.setBold(true);
    title_->setFont(titleFont);
    channelLayout_->addWidget(title_);

    channelScroll_ = new QScrollArea(page);
    channelScroll_->setObjectName("eegChannelScroll");
    channelScroll_->setWidgetResizable(true);
    channelScroll_->setFrameShape(QFrame::NoFrame);
    channelScroll_->setMinimumHeight(76);
    auto* rows = new QWidget(channelScroll_);
    rows->setObjectName("eegChannelFilterRows");
    auto* list = new QVBoxLayout(rows);
    list->setContentsMargins(0, 0, 0, 0);
    list->setSpacing(3);
    auto* header = new QWidget(rows);
    auto* line = channelLine(header);
    line->addSpacing(checkWidth);
    auto* spacer = new QWidget(header);
    spacer->setMinimumWidth(nameWidth);
    line->addWidget(spacer, 1);
    const auto heading = [line, header](int width) {
        auto* label = new QLabel(header);
        label->setFixedWidth(width);
        label->setAlignment(Qt::AlignCenter);
        line->addWidget(label);
        return label;
    };
    lowpassHeader_ = heading(cutoffWidth);
    highpassHeader_ = heading(cutoffWidth);
    notchHeader_ = heading(notchWidth);
    list->addWidget(header);

    auto* body = new QWidget(rows);
    rowLayout_ = new QVBoxLayout(body);
    rowLayout_->setContentsMargins(0, 0, 0, 0);
    rowLayout_->setSpacing(3);
    addRow(-1);
    list->addWidget(globalRow_.widget);
    list->addWidget(body);
    list->addStretch(1);
    channelScroll_->setWidget(rows);
    channelLayout_->addWidget(channelScroll_, 1);
    connect(qApp, &QApplication::focusChanged, channelScroll_, [this](QWidget*, QWidget* focus) {
        if (focus && channelScroll_->widget()->isAncestorOf(focus))
            channelScroll_->ensureWidgetVisible(focus, 4, 4);
    });
    return page;
}

QWidget* EegProcessingPanel::buildReferenceWidget(QWidget* parent) {
    auto* page = new QWidget(parent);
    auto* layout = new QHBoxLayout(page);
    layout->setContentsMargins(0, 0, 0, 0);
    referenceLabel_ = new QLabel(page);
    referenceLabel_->setWordWrap(true);
    referenceCombo_ = new ChoiceBox(page);
    referenceCombo_->setObjectName("eegReferenceMode");
    referenceCombo_->setSizeAdjustPolicy(QComboBox::AdjustToMinimumContentsLengthWithIcon);
    referenceCombo_->setMinimumContentsLength(6);
    for (auto mode : {dsp::ReferenceMode::Raw, dsp::ReferenceMode::Car, dsp::ReferenceMode::Bipolar})
        referenceCombo_->addItem(QString(), static_cast<int>(mode));
    referenceLabel_->setBuddy(referenceCombo_);
    layout->addWidget(referenceLabel_);
    layout->addWidget(referenceCombo_, 1);
    connect(referenceCombo_, &QComboBox::currentIndexChanged, this, &EegProcessingPanel::changed);
    return page;
}

void EegProcessingPanel::addSourceControls(QWidget* controls) {
    channelLayout_->addWidget(controls);
}

void EegProcessingPanel::addRow(int index) {
    const bool global = index < 0;
    auto* widget = new QWidget(rowLayout_->parentWidget());
    widget->setObjectName(global ? QStringLiteral("eegGlobalFilterRow") : QString("eegFilterChannel_%1").arg(index));
    auto* line = channelLine(widget);
    const auto controlName = [index, global](const char* id) {
        return global ? QStringLiteral("eegGlobal") + QString::fromLatin1(id).mid(3)
                      : QString("%1_%2").arg(id).arg(index);
    };
    const auto check = [controlName](QHBoxLayout* layout, const char* id) {
        auto* result = new CheckOption(layout->parentWidget());
        result->setObjectName(controlName(id));
        result->setBoxMargin(1);
        result->setFixedWidth(checkWidth);
        layout->addWidget(result, 0, Qt::AlignVCenter);
        return result;
    };
    auto* visible = check(line, "eegChannelVisible");
    if (global) {
        visible->setObjectName("eegApplyGlobalFiltersToAllChannels");
        globalName_ = new QLabel(widget);
        globalName_->setMinimumWidth(nameWidth);
        globalName_->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Preferred);
        line->addWidget(globalName_, 1);
        connect(visible, &QCheckBox::toggled, this, &EegProcessingPanel::globalFilterScopeChanged);
    } else {
        auto* name = new ChannelNameLabel(names_[index], widget);
        name->setObjectName(QString("eegChannelName_%1").arg(index));
        line->addWidget(name, 1);
        connect(visible, &QCheckBox::toggled, this, [this, index](bool show) {
            emit channelVisibilityChanged(index, show);
        });
    }
    const auto frequency = [controlName](QHBoxLayout* layout, const char* id) {
        auto* spin = new QDoubleSpinBox(layout->parentWidget());
        spin->setObjectName(controlName(id));
        spin->setProperty("channelEditor", true);
        spin->setDecimals(2);
        spin->setRange(.01, 1e6);
        spin->setKeyboardTracking(false);
        spin->setButtonSymbols(QAbstractSpinBox::NoButtons);
        spin->setAlignment(Qt::AlignRight);
        spin->setFixedWidth(frequencyWidth);
        layout->addWidget(spin);
        return spin;
    };
    auto* lowpassGroup = filterGroup(line, cutoffWidth);
    auto* lowpass = frequency(lowpassGroup, "eegBandpassHigh");
    auto* lowpassEnabled = check(lowpassGroup, "eegLowpassEnabled");
    auto* highpassGroup = filterGroup(line, cutoffWidth);
    auto* highpass = frequency(highpassGroup, "eegBandpassLow");
    auto* highpassEnabled = check(highpassGroup, "eegHighpassEnabled");
    auto* notchGroup = filterGroup(line, notchWidth);
    auto* notch = frequency(notchGroup, "eegNotchFrequency");
    auto* multiple = new QSpinBox(notchGroup->parentWidget());
    multiple->setObjectName(controlName("eegNotchMultiple"));
    multiple->setProperty("channelEditor", true);
    multiple->setRange(1, 50);
    multiple->setKeyboardTracking(false);
    multiple->setButtonSymbols(QAbstractSpinBox::NoButtons);
    multiple->setAlignment(Qt::AlignRight);
    multiple->setSuffix("×");
    multiple->setFixedWidth(multipleWidth);
    notchGroup->addWidget(multiple);
    auto* notchEnabled = check(notchGroup, "eegNotchEnabled");

    const Row row{widget, visible, lowpass, lowpassEnabled, highpass, highpassEnabled,
                  notch, multiple, notchEnabled};
    if (global) globalRow_ = row;
    else {
        rows_.push_back(row);
        rowLayout_->addWidget(widget);
    }
    for (auto* spin : {lowpass, highpass})
        connect(spin, &QDoubleSpinBox::editingFinished, this, [this, index] { commitBandpass(index); });
    connect(notch, &QDoubleSpinBox::editingFinished, this, [this, index] { commitNotch(index); });
    connect(multiple, &QSpinBox::editingFinished, this, [this, index] { commitNotch(index); });
    for (auto* toggle : {lowpassEnabled, highpassEnabled})
        connect(toggle, &QCheckBox::toggled, this, [this, index, toggle](bool checked) {
            if (!commitBandpass(index)) {
                const QSignalBlocker blocker(toggle);
                toggle->setChecked(!checked);
            }
        });
    connect(notchEnabled, &QCheckBox::toggled, this, [this, index, notchEnabled](bool checked) {
        if (!commitNotch(index)) {
            const QSignalBlocker blocker(notchEnabled);
            notchEnabled->setChecked(!checked);
        }
    });
}

EegProcessingPanel::Row& EegProcessingPanel::filterRow(int index) {
    return index < 0 ? globalRow_ : rows_[index];
}

bool EegProcessingPanel::commitBandpass(int index) {
    auto& row = filterRow(index);
    if (!row.lowpass->isEnabled()) return false;
    const bool hp = row.highpassEnabled->isChecked(), lp = row.lowpassEnabled->isChecked();
    const double low = row.highpass->value(), high = row.lowpass->value();
    const bool crossed = hp && lp && low >= high;
    const bool invalidHighpass = hp && (!usable(low, fs_) || crossed);
    const bool invalidLowpass = lp && (!usable(high, fs_) || crossed);
    row.invalidBandpass = invalidHighpass || invalidLowpass;
    showInvalid(row.highpass, invalidHighpass);
    showInvalid(row.lowpass, invalidLowpass);
    if (row.invalidBandpass) return false;
    const ChannelBandpassUi setting{hp || lp, low, high, hp, lp};
    if (index < 0) emit globalBandpassChanged(setting);
    else emit channelBandpassChanged(index, setting);
    return true;
}

bool EegProcessingPanel::commitNotch(int index) {
    auto& row = filterRow(index);
    if (!row.notch->isEnabled()) return false;
    const bool enabled = row.notchEnabled->isChecked();
    const double frequency = row.notch->value();
    row.invalidNotch = enabled && !usable(frequency, fs_);
    showInvalid(row.notch, row.invalidNotch);
    if (row.invalidNotch) return false;
    const ChannelNotchUi setting{enabled, frequency, row.multiple->value()};
    if (index < 0) emit globalNotchChanged(setting);
    else emit channelNotchChanged(index, setting);
    return true;
}

void EegProcessingPanel::showInvalid(QDoubleSpinBox* field, bool invalid) {
    const auto text = invalid && i18n_
        ? i18n_->text("app.processing.channel_invalid",
                      {{"nyquist", i18n_->formatNumber(fs_ / 2.0, 2)}})
        : field->accessibleName();
    field->setToolTip(text);
    field->setAccessibleDescription(invalid ? text : QString());
    if (field->property("invalidChannelEditor").toBool() != invalid) {
        field->setProperty("invalidChannelEditor", invalid);
        field->style()->unpolish(field);
        field->style()->polish(field);
        field->update();
    }
}

void EegProcessingPanel::clearChannels() {
    while (auto* item = rowLayout_->takeAt(0)) {
        auto* widget = item->widget();
        // A focused editor can emit editingFinished when removed.
        for (auto* editor : widget->findChildren<QAbstractSpinBox*>()) editor->blockSignals(true);
        delete widget;
        delete item;
    }
    rows_.clear();
    names_.clear();
}

void EegProcessingPanel::setChannels(const QStringList& names, double fs, bool processed,
                                     const ProcessingViewState& state, const WaveformViewState& visibility) {
    const bool modeChanged = processed_ != processed || fs_ != fs;
    fs_ = fs;
    processed_ = processed;
    if (names != names_) {
        clearChannels();
        names_ = names;
        for (int i = 0; i < names_.size(); ++i) addRow(i);
        translateRows();
    }
    const bool editable = processed_ && fs_ > 0 && !names.isEmpty();
    const QSignalBlocker scopeBlocker(globalRow_.visible);
    globalRow_.visible->setEnabled(!names.isEmpty() && (editable || state.applyGlobalFiltersToAllChannels));
    globalRow_.visible->setChecked(state.applyGlobalFiltersToAllChannels);
    refreshRow(globalRow_, state.allChannelBandpass, state.allChannelNotch, editable, modeChanged);

    for (int i = 0; i < rows_.size(); ++i) {
        auto& row = rows_[i];
        const QSignalBlocker visibilityBlocker(row.visible);
        row.visible->setChecked(visibility.isChannelVisible(i));
        const auto band = state.perChannelBandpass.find(i);
        const ChannelBandpassUi cutoff = band != state.perChannelBandpass.end() ? band->second
            : ChannelBandpassUi{state.globalBandpassEnabled, state.bandpassLow, state.bandpassHigh};
        const auto notch = state.perChannelNotch.find(i);
        const ChannelNotchUi notchSetting = notch != state.perChannelNotch.end() ? notch->second
            : ChannelNotchUi{state.notchEnabled && !state.notchBands.empty() && state.notchBands.front().enabled,
                state.notchBands.empty() ? 50.0 : state.notchBands.front().frequency,
                state.notchHarmonics ? state.notchHarmonicMultiple : 1};
        refreshRow(row, cutoff, notchSetting, editable && !state.applyGlobalFiltersToAllChannels, modeChanged);
    }
}

void EegProcessingPanel::refreshRow(Row& row, const ChannelBandpassUi& cutoff, const ChannelNotchUi& notch,
                                    bool editable, bool resetValidation) {
    for (auto* control : {row.lowpass, row.highpass, row.notch}) control->setEnabled(editable);
    for (auto* check : {row.lowpassEnabled, row.highpassEnabled, row.notchEnabled}) check->setEnabled(editable);
    row.multiple->setEnabled(editable);
    if (resetValidation) {
        row.invalidBandpass = row.invalidNotch = false;
        for (auto* spin : {row.lowpass, row.highpass, row.notch}) showInvalid(spin, false);
    }
    const auto setCheck = [](QCheckBox* check, bool on) {
        const QSignalBlocker blocker(check);
        check->setChecked(on);
    };
    const auto setValue = [](auto* spin, auto value) {
        if (!spin->hasFocus()) {
            const QSignalBlocker blocker(spin);
            spin->setValue(value);
        }
    };
    if (!row.invalidBandpass) {
        setCheck(row.highpassEnabled, processed_ && cutoff.enabled && cutoff.highpassEnabled && cutoff.low > 0);
        setCheck(row.lowpassEnabled, processed_ && cutoff.enabled && cutoff.lowpassEnabled && cutoff.high > 0);
        setValue(row.highpass, defaultFrequency(cutoff.low, .5, fs_));
        setValue(row.lowpass, defaultFrequency(cutoff.high, 40, fs_));
    }
    if (!row.invalidNotch) {
        setCheck(row.notchEnabled, processed_ && notch.enabled);
        setValue(row.notch, defaultFrequency(notch.fundamental, 50, fs_));
        setValue(row.multiple, notch.maxMultiple);
    }
}

void EegProcessingPanel::refreshFromState(const ProcessingViewState& state) {
    const QSignalBlocker blocker(referenceCombo_);
    const int index = referenceCombo_->findData(static_cast<int>(state.referenceMode));
    referenceCombo_->setCurrentIndex(index >= 0 ? index : 0);
}

void EegProcessingPanel::writeToState(ProcessingViewState& state) const {
    state.referenceMode = static_cast<dsp::ReferenceMode>(referenceCombo_->currentData().toInt());
}

void EegProcessingPanel::retranslateUi(I18nService* i18n) {
    if (!i18n || (i18n == i18n_ && locale_ == i18n->locale())) return;
    i18n_ = i18n;
    locale_ = i18n->locale();
    title_->setText(i18n->text("app.browser.channels"));
    channelScroll_->setAccessibleName(title_->text());
    const auto frequencyHeader = [i18n](const char* key) { return i18n->text(key) + " (Hz)"; };
    lowpassHeader_->setText(frequencyHeader("app.processing.lowpass"));
    highpassHeader_->setText(frequencyHeader("app.processing.highpass"));
    notchHeader_->setText(frequencyHeader("app.processing.channel_notch"));
    referenceLabel_->setText(i18n->text("app.processing.global_reference"));
    referenceCombo_->setAccessibleName(referenceLabel_->text());
    const QSignalBlocker blocker(referenceCombo_);
    referenceCombo_->setItemText(0, i18n->text("app.processing.ref.raw"));
    referenceCombo_->setItemText(1, i18n->text("app.processing.ref.car"));
    referenceCombo_->setItemText(2, i18n->text("app.processing.ref.bipolar"));
    translateRows();
}

void EegProcessingPanel::translateRows() {
    if (!i18n_) return;
    const auto allChannels = i18n_->text("app.processing.all_channels");
    globalName_->setText(allChannels);
    translateRow(globalRow_, allChannels, "app.processing.filter_scope");
    globalRow_.visible->setToolTip(i18n_->text("app.processing.global_filter_scope_hint"));
    globalName_->setToolTip(globalRow_.visible->toolTip());
    for (int index = 0; index < rows_.size(); ++index)
        translateRow(rows_[index], names_[index], "app.browser.display_channels");
}

void EegProcessingPanel::translateRow(const Row& row, const QString& name, const char* scopeKey) {
    const auto label = [&](QWidget* control, const QString& text) {
        control->setAccessibleName(name + " · " + text);
        control->setToolTip(control->accessibleName());
    };
    label(row.visible, i18n_->text(scopeKey));
    const auto band = [&](QDoubleSpinBox* spin, QCheckBox* enabled, const char* key) {
        const auto filter = i18n_->text(key);
        label(spin, filter + " (Hz)");
        label(enabled, filter + " · " + i18n_->text("app.processing.enabled"));
        showInvalid(spin, spin->property("invalidChannelEditor").toBool());
    };
    band(row.lowpass, row.lowpassEnabled, "app.processing.lowpass");
    band(row.highpass, row.highpassEnabled, "app.processing.highpass");
    band(row.notch, row.notchEnabled, "app.processing.channel_notch");
    label(row.multiple, i18n_->text("app.processing.max_multiple"));
}

}  // namespace bf
