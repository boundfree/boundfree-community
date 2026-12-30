#pragma once

#include "acquisition/model/signal_model.h"
#include <array>

namespace bf::acquisition::bf4ch {

enum class Mode : std::uint8_t { Short = 1, Square = 2 };
struct Status {
    std::uint8_t firmware, state, error, session, rate, mode, gain, adsId, usb;
    std::uint16_t millivolts;
    std::uint32_t samples;
};
struct Packet {
    std::uint8_t session;
    std::uint32_t first;
    std::vector<std::array<std::int32_t, 3>> samples;
};
std::optional<Status> status(const std::uint8_t* data, std::size_t size);
std::optional<Packet> decode(const std::uint8_t* data, std::size_t size);
StreamDescriptor descriptor(Mode mode);

} // namespace bf::acquisition::bf4ch
