#include "render/processing_view_state.h"

#include "dsp/filter_design.h"
#include "dsp/reference.h"

#include <QStringList>
#include <algorithm>

namespace bf {

dsp::ProcessingConfig ProcessingViewState::toConfig(double fs, int nChannels) const {
    dsp::ProcessingConfig cfg;
    cfg.fs = fs;
    cfg.nChannels = nChannels;
    cfg.referenceMode = referenceMode;

    const int outputs = referenceMode == dsp::ReferenceMode::Bipolar && nChannels >= 2 ? nChannels - 1 : nChannels;
    cfg.bandpass.resize(static_cast<std::size_t>(nChannels));
    if (applyGlobalFiltersToAllChannels) {
        const auto& band = allChannelBandpass;
        std::fill_n(cfg.bandpass.begin(), outputs, dsp::ChannelBandpassSetting{band.enabled,
            band.highpassEnabled ? band.low : 0.0, band.lowpassEnabled ? band.high : 0.0});
        if (allChannelNotch.enabled && outputs > 0) {
            cfg.notchFreqs = dsp::expandNotchFrequencies({allChannelNotch.fundamental}, fs, true,
                                                        allChannelNotch.maxMultiple);
        }
        return cfg;
    }
    if (filterSelectedOnly) {
        cfg.notchChannels.emplace();
        for (int channel = 0; channel < outputs; ++channel)
            if (filtersChannel(channel)) cfg.notchChannels->push_back(channel);
    }

    if (notchEnabled && outputs > 0 && (!cfg.notchChannels || !cfg.notchChannels->empty())) {
        std::vector<double> fundamentals;
        for (const NotchBandUi& band : notchBands) {
            if (band.enabled && band.frequency > 0.0) {
                fundamentals.push_back(band.frequency);
            }
        }
        cfg.notchFreqs = dsp::expandNotchFrequencies(
            fundamentals, fs, notchHarmonics, notchHarmonicMultiple);
    }

    if (!perChannelNotch.empty()) {
        cfg.perChannelNotch.resize(outputs);
        for (const auto& [channel, setting] : perChannelNotch) {
            if (channel < 0 || channel >= outputs) continue;
            cfg.perChannelNotch[channel] = setting.enabled
                ? dsp::expandNotchFrequencies({setting.fundamental}, fs, true, setting.maxMultiple)
                : std::vector<double>{};
        }
    }

    for (int ch = 0; ch < outputs; ++ch) {
        if (!filtersChannel(ch)) continue;
        const auto it = perChannelBandpass.find(ch);
        if (it != perChannelBandpass.end()) {
            cfg.bandpass[static_cast<std::size_t>(ch)] = dsp::ChannelBandpassSetting{
                it->second.enabled,
                it->second.highpassEnabled ? it->second.low : 0.0,
                it->second.lowpassEnabled ? it->second.high : 0.0,
            };
        } else {
            cfg.bandpass[static_cast<std::size_t>(ch)] = dsp::ChannelBandpassSetting{
                globalBandpassEnabled,
                bandpassLow,
                bandpassHigh,
            };
        }
    }
    return cfg;
}

bool ProcessingViewState::filtersChannel(int channel) const {
    return !filterSelectedOnly || std::find(filterChannels.begin(), filterChannels.end(), channel) != filterChannels.end();
}

QString ProcessingViewState::summary() const {
    if (applyGlobalFiltersToAllChannels) {
        const auto& band = allChannelBandpass;
        return QString("ref=%1 scope=all hp=%2 lp=%3 notch=%4 harm=%5")
            .arg(QString::fromUtf8(dsp::referenceModeToString(referenceMode)),
                 band.enabled && band.highpassEnabled ? QString::number(band.low) : QStringLiteral("off"),
                 band.enabled && band.lowpassEnabled ? QString::number(band.high) : QStringLiteral("off"),
                 allChannelNotch.enabled ? QString::number(allChannelNotch.fundamental) : QStringLiteral("off"),
                 allChannelNotch.enabled ? QString::number(allChannelNotch.maxMultiple) : QStringLiteral("off"));
    }
    QStringList notchParts;
    if (notchEnabled) {
        for (const NotchBandUi& band : notchBands) {
            if (band.enabled) {
                notchParts.push_back(QString::number(band.frequency));
            }
        }
    }
    QString bandpassText = globalBandpassEnabled
        ? QString("%1-%2").arg(bandpassLow).arg(bandpassHigh)
        : QString("off");
    const int ovr = channelBandpassOverrideCount();
    if (ovr > 0) {
        bandpassText += QString("(+%1ovr)").arg(ovr);
    }
    return QString("ref=%1 notch=%2 harm=%3 bp=%4")
        .arg(QString::fromUtf8(dsp::referenceModeToString(referenceMode)))
        .arg(notchParts.isEmpty() ? QString("off") : notchParts.join("/"))
        .arg(notchEnabled && notchHarmonics ? QString::number(notchHarmonicMultiple) : QString("off"))
        .arg(bandpassText);
}

void ProcessingViewState::setChannelBandpass(int ch, ChannelBandpassUi setting) {
    perChannelBandpass[ch] = setting;
}

void ProcessingViewState::clearChannelBandpass(int ch) {
    perChannelBandpass.erase(ch);
}

void ProcessingViewState::clearAllChannelBandpass() {
    perChannelBandpass.clear();
}

int ProcessingViewState::channelBandpassOverrideCount() const {
    return static_cast<int>(perChannelBandpass.size());
}

dsp::Matrix matrixFromFloatChannels(const std::vector<std::vector<float>>& data) {
    dsp::Matrix out(data.size());
    for (std::size_t ch = 0; ch < data.size(); ++ch) {
        out[ch].assign(data[ch].begin(), data[ch].end());
    }
    return out;
}

std::vector<std::vector<float>> floatChannelsFromMatrix(const dsp::Matrix& data) {
    std::vector<std::vector<float>> out(data.size());
    for (std::size_t ch = 0; ch < data.size(); ++ch) {
        out[ch].resize(data[ch].size());
        for (std::size_t s = 0; s < data[ch].size(); ++s) {
            out[ch][s] = static_cast<float>(data[ch][s]);
        }
    }
    return out;
}

QStringList qStringListFromStd(const std::vector<std::string>& names) {
    QStringList out;
    out.reserve(static_cast<int>(names.size()));
    for (const std::string& name : names) {
        out.push_back(QString::fromStdString(name));
    }
    return out;
}

}  // namespace bf
