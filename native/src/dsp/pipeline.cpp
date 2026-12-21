#include "dsp/pipeline.h"

#include <map>

namespace bf {
namespace dsp {
namespace {
template <typename Filter>
void filterNotchChannels(Matrix& data, const std::optional<std::vector<int>>& channels, Filter filter) {
    if (!channels) {
        data = filter(data);
        return;
    }
    if (channels->empty()) return;
    Matrix selected;
    selected.reserve(channels->size());
    for (int channel : *channels) selected.push_back(std::move(data.at(channel)));
    selected = filter(selected);
    for (std::size_t row = 0; row < selected.size(); ++row)
        data.at((*channels)[row]) = std::move(selected[row]);
}
}

void ProcessingPipeline::rebuild(const ProcessingConfig& config) {
    config_ = config;
    notchBanks_.clear();
    bandpassStates_.clear();

    const int outputs = config.referenceMode == ReferenceMode::Bipolar && config.nChannels >= 2
        ? config.nChannels - 1 : config.nChannels;
    std::map<double, std::vector<int>> channelsByFrequency;
    for (int channel = 0; channel < outputs; ++channel) {
        for (double frequency : config.notchFrequencies(channel))
            channelsByFrequency[frequency].push_back(channel);
    }
    for (auto& [frequency, channels] : channelsByFrequency) {
        auto sos = designNotch(frequency, config.fs);
        auto state = makeSteadyStateSosState(sos, static_cast<int>(channels.size()));
        std::optional<std::vector<int>> selected;
        if (static_cast<int>(channels.size()) != outputs) selected = std::move(channels);
        notchBanks_.push_back({std::move(sos), std::move(state), std::move(selected)});
    }

    for (int ch = 0; ch < static_cast<int>(config.bandpass.size()); ++ch) {
        const ChannelBandpassSetting& setting = config.bandpass[static_cast<std::size_t>(ch)];
        if (!setting.enabled || (setting.low == 0 && setting.high == 0)) {
            continue;
        }
        BandpassState state;
        state.channel = ch;
        state.sos = designChannelCutoffs(setting.low, setting.high, config.fs);
        // sosfilt_zi for single channel
        SosState ziMat = makeSteadyStateSosState(state.sos, 1);
        state.zi.resize(state.sos.size());
        for (std::size_t sec = 0; sec < state.sos.size(); ++sec) {
            state.zi[sec] = ziMat[sec][0];
        }
        bandpassStates_.push_back(std::move(state));
    }
}

const ProcessingConfig* ProcessingPipeline::config() const {
    return config_ ? &(*config_) : nullptr;
}

Matrix ProcessingPipeline::processRealtime(const Matrix& chunk) {
    if (!config_) {
        return cloneMatrix(chunk);
    }
    Matrix out = applyReference(chunk, config_->referenceMode);
    for (NotchBank& bank : notchBanks_) {
        filterNotchChannels(out, bank.channels,
            [&](const Matrix& channels) { return sosFilt(bank.sos, channels, &bank.state); });
    }
    for (BandpassState& bp : bandpassStates_) {
        if (bp.channel < 0 || static_cast<std::size_t>(bp.channel) >= out.size()) {
            continue;
        }
        std::vector<BiquadState> zi = bp.zi;
        // filter one channel
        Matrix one(1, out[static_cast<std::size_t>(bp.channel)]);
        SosState state(bp.sos.size(), std::vector<BiquadState>(1));
        for (std::size_t sec = 0; sec < bp.sos.size(); ++sec) {
            state[sec][0] = zi[sec];
        }
        Matrix filtered = sosFilt(bp.sos, one, &state);
        out[static_cast<std::size_t>(bp.channel)] = filtered[0];
        for (std::size_t sec = 0; sec < bp.sos.size(); ++sec) {
            bp.zi[sec] = state[sec][0];
        }
    }
    return out;
}

Matrix ProcessingPipeline::processOffline(const Matrix& data) const {
    if (!config_) {
        return cloneMatrix(data);
    }
    Matrix out = applyReference(data, config_->referenceMode);
    for (const NotchBank& bank : notchBanks_) {
        filterNotchChannels(out, bank.channels,
            [&](const Matrix& channels) { return sosFiltFilt(bank.sos, channels); });
    }
    for (const BandpassState& band : bandpassStates_) {
        if (band.channel >= static_cast<int>(out.size())) continue;
        Matrix channel{std::move(out[band.channel])};
        out[band.channel] = std::move(sosFiltFilt(band.sos, channel).front());
    }
    return out;
}

}  // namespace dsp
}  // namespace bf
