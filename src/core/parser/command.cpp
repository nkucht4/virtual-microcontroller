#include "command.hpp"

#include <expected>
#include <type_traits>

namespace Commands {
namespace {

std::string invalid_pin_message(uint8_t pin) {
    return "GPIO pin " + std::to_string(pin) + " is out of range (0-7)";
}

std::expected<void, std::string> validate_pins(const std::vector<uint8_t>& pins) {
    if (pins.empty()) {
        return std::unexpected(std::string{"At least one GPIO pin is required"});
    }
    for (const uint8_t pin : pins) {
        if (pin >= Hardware::GPIO::kPinCount) {
            return std::unexpected(invalid_pin_message(pin));
        }
    }
    return {};
}

template <typename ReadPin>
std::string read_pins(const std::vector<uint8_t>& pins, ReadPin read_pin) {
    std::string result;
    for (std::size_t index = 0; index < pins.size(); ++index) {
        if (index != 0) {
            result += ", ";
        }
        if (pins.size() > 1) {
            result += std::to_string(pins[index]) + ": ";
        }
        result += read_pin(pins[index]);
    }
    return result;
}

} // namespace

Result execute(const Command& command, Hardware::GPIO& gpio) {
    return std::visit(
        [&gpio](const auto& operation) -> Result {
            using Operation = std::decay_t<decltype(operation)>;

            if constexpr (std::is_same_v<Operation, WriteGpioMode>) {
                auto validation = validate_pins(operation.pins);
                if (!validation) {
                    return std::unexpected(validation.error());
                }
                gpio.set_modes(operation.pins, operation.mode);
                return std::string{"OK"};
            } else if constexpr (std::is_same_v<Operation, ReadGpioMode>) {
                auto validation = validate_pins(operation.pins);
                if (!validation) {
                    return std::unexpected(validation.error());
                }
                return read_pins(operation.pins, [&gpio](uint8_t pin) {
                    return gpio.get_mode(pin) == Hardware::GPIO::Mode::INPUT
                        ? std::string{"INPUT"}
                        : std::string{"OUTPUT"};
                });
            } else if constexpr (std::is_same_v<Operation, WriteGpioLevel>) {
                auto validation = validate_pins(operation.pins);
                if (!validation) {
                    return std::unexpected(validation.error());
                }
                for (const uint8_t pin : operation.pins) {
                    if (gpio.get_mode(pin) != Hardware::GPIO::Mode::OUTPUT) {
                        return std::unexpected(
                            "Cannot write GPIO pin " + std::to_string(pin) +
                            " while it is configured as input");
                    }
                } // namespace Commands
                gpio.write_pins(operation.pins, operation.level);
                return std::string{"OK"};
            } else if constexpr (std::is_same_v<Operation, ReadGpioLevel>) {
                auto validation = validate_pins(operation.pins);
                if (!validation) {
                    return std::unexpected(validation.error());
                }
                return read_pins(operation.pins, [&gpio](uint8_t pin) {
                    return gpio.read_pin(pin) == Hardware::GPIO::Level::Low
                        ? std::string{"LOW"}
                        : std::string{"HIGH"};
                });
            } else {
                return std::string{kHelpText};
            }
        },
        command);
}

} 
