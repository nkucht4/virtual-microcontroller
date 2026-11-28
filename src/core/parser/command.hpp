#pragma once

#include "core/hardware/gpio.hpp"

#include <cstdint>
#include <expected>
#include <string>
#include <string_view>
#include <variant>
#include <vector>

namespace Commands {

struct WriteGpioMode {
    std::vector<uint8_t> pins;
    Hardware::GPIO::Mode mode;
};

struct ReadGpioMode {
    std::vector<uint8_t> pins;
};

struct WriteGpioLevel {
    std::vector<uint8_t> pins;
    Hardware::GPIO::Level level;
};

struct ReadGpioLevel {
    std::vector<uint8_t> pins;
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
    "write gpio <pin> [<pin> ...] mode <input|output>\n"
    "read gpio <pin> [<pin> ...] mode\n"
    "write gpio <pin> [<pin> ...] <low|high>\n"
    "read gpio <pin> [<pin> ...]\n"
    "help";

Result execute(const Command& command, Hardware::GPIO& gpio);

} // namespace Commands
