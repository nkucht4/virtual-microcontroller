#pragma once

#include "peripheral.hpp"

#include <boost/signals2/signal.hpp>

#include <array>
#include <cstdint>

namespace Hardware {

class GPIO : public Peripheral {
public:
    static constexpr uint8_t kPinCount = 16;

private:
    static constexpr Word kModerOffset = 0x00;
    static constexpr Word kOtyperOffset = 0x04;
    static constexpr Word kOspeedrOffset = 0x08;
    static constexpr Word kPupdrOffset = 0x0C;
    static constexpr Word kIdrOffset = 0x10;
    static constexpr Word kOdrOffset = 0x14;
    static constexpr Word kBsrrOffset = 0x18;
    static constexpr Word kLckrOffset = 0x1C;
    static constexpr Word kAfrlOffset = 0x20;
    static constexpr Word kAfrhOffset = 0x24;
};

}