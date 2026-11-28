#pragma once

#include "core/hardware/gpio.hpp"

#include <cstdint>
#include <expected>
#include <string>
#include <string_view>
#include <variant>

namespace Commands {

struct WriteGpioMode {
    uint8_t pin;
    Hardware::GPIO::Mode mode;
};

struct ReadGpioMode {
    uint8_t pin;
};

struct WriteGpioLevel {
    uint8_t pin;
    Hardware::GPIO::Level level;
};

struct ReadGpioLevel {
    uint8_t pin;
};

struct Help {};

using Command = std::variant<
    WriteGpioMode,
    ReadGpioMode,
    WriteGpioLevel,
    ReadGpioLevel,
    Help>;

using Result = std::expected<std::string, std::string>;

inline constexpr std::string_view kHelpText =
    "write gpio <pin> mode <input|output>\n"
    "read gpio <pin> mode\n"
    "write gpio <pin> <low|high>\n"
    "read gpio <pin>\n"
    "help";

Result execute(const Command& command, Hardware::GPIO& gpio);

} // namespace Commands
