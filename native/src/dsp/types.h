#pragma once

#include <array>
#include <cstddef>
#include <optional>
#include <string>
#include <vector>

namespace bf {
namespace dsp {

// Channel-major matrix: data[channel][sample]
using Matrix = std::vector<std::vector<double>>;

// One SOS section: b0 b1 b2 a0 a1 a2 (a0 expected 1)
using SosSection = std::array<double, 6>;
using SosMatrix = std::vector<SosSection>;

enum class ReferenceMode {
    Raw,
    Car,
    Bipolar,
};

inline ReferenceMode referenceModeFromString(const std::string& mode) {
    if (mode == "car") {
        return ReferenceMode::Car;
    }
    if (mode == "bipolar") {
        return ReferenceMode::Bipolar;
    }
    return ReferenceMode::Raw;
}

inline const char* referenceModeToString(ReferenceMode mode) {
    switch (mode) {
    case ReferenceMode::Car:
        return "car";
    case ReferenceMode::Bipolar:
        return "bipolar";
    case ReferenceMode::Raw:
    default:
        return "raw";
    }
}

struct ChannelBandpassSetting {
    bool enabled = false;
    // A zero cutoff disables that side of the filter.
    double low = 0.5;
    double high = 40.0;
};

struct ProcessingConfig {
    double fs = 0.0;
    int nChannels = 0;
    ReferenceMode referenceMode = ReferenceMode::Raw;
    std::vector<double> notchFreqs;
    std::vector<ChannelBandpassSetting> bandpass;
    // Indices refer to the output of the reference stage. Empty optional means all outputs.
    std::optional<std::vector<int>> notchChannels;
    // Present entries override the shared notch for that output, including an empty list.
    std::vector<std::optional<std::vector<double>>> perChannelNotch;

    const std::vector<double>& notchFrequencies(int channel) const {
        static const std::vector<double> none;
        if (channel >= 0 && static_cast<std::size_t>(channel) < perChannelNotch.size()
            && perChannelNotch[channel]) return *perChannelNotch[channel];
        if (notchChannels) {
            for (int selected : *notchChannels)
                if (channel == selected) return notchFreqs;
            return none;
        }
        return notchFreqs;
    }
};

inline Matrix makeMatrix(std::size_t channels, std::size_t samples, double fill = 0.0) {
    return Matrix(channels, std::vector<double>(samples, fill));
}

inline Matrix cloneMatrix(const Matrix& in) {
    return in;
}

}  // namespace dsp
}  // namespace bf
