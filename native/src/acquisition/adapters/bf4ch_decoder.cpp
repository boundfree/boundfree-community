#include "acquisition/adapters/bf4ch_decoder.h"

namespace bf::acquisition::bf4ch {
namespace {
std::uint32_t little32(const std::uint8_t* p) {
    return p[0] | (p[1] << 8) | (p[2] << 16) | (std::uint32_t(p[3]) << 24);
}
}

std::optional<Status> status(const std::uint8_t* p, std::size_t size) {
    // v4 may append the supply diagnostic window while settling or idle.
    if ((size != 28 && size != 51) || p[1] > 3) return {};
    return Status{p[0], p[1], p[2], p[3], p[4], p[5], p[6], p[7], p[8],
                  std::uint16_t(p[10] | (p[11] << 8)), little32(p + 16)};
}

std::optional<Packet> decode(const std::uint8_t* p, std::size_t size) {
    if (size < 12 || p[0] != 0xb4 || !p[2] || p[3] != 1 || size != 12u + 9u * p[2]) return {};
    Packet packet{p[1], little32(p + 4), {}};
    packet.samples.resize(p[2]);
    p += 12;
    for (auto& sample : packet.samples) {
        for (auto& value : sample) {
            const auto raw = (p[0] << 16) | (p[1] << 8) | p[2];
            value = (raw ^ 0x800000) - 0x800000;
            p += 3;
        }
    }
    return packet;
}

StreamDescriptor descriptor(Mode mode) {
    StreamDescriptor stream;
    stream.name = mode == Mode::Short ? "BF4CH / short" : "BF4CH / test";
    stream.signal_type = "mixed";
    stream.rate = {500, 1};
    stream.clock = {1, 500, 1, ClockSource::Estimated, ClockEpoch::SessionRelative, false};
    stream.dtype = DType::Int24;
    stream.max_samples_per_block = 255;
    for (const auto* name : {"EEG1", "EEG2", "EMG"}) {
        ChannelDescriptor channel;
        channel.channel_id = channel.name = name;
        channel.signal_type = channel.name == "EMG" ? "emg" : "eeg";
        channel.unit = Unit::Microvolt;
        channel.valid_adc_bits = 24;
        channel.scale = 4.5e6 / 12 / 8388608;
        stream.channels.push_back(channel);
    }
    return stream;
}
} // namespace bf::acquisition::bf4ch
