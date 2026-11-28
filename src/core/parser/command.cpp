#include "command.hpp"

#include <type_traits>

namespace Commands {
namespace {

bool valid_pin(uint8_t pin) {
    return pin < Hardware::GPIO::kPinCount;
}

std::string invalid_pin_message(uint8_t pin) {
    return "GPIO pin " + std::to_string(pin) + " is out of range (0-7)";
}

} 

Result execute(const Command& command, Hardware::GPIO& gpio) {
    return std::visit(
        [&gpio](const auto& operation) -> Result {
            using Operation = std::decay_t<decltype(operation)>;

            if constexpr (std::is_same_v<Operation, WriteGpioMode>) {
                if (!valid_pin(operation.pin)) {
                    return std::unexpected(invalid_pin_message(operation.pin));
                }
                gpio.set_mode(operation.pin, operation.mode);
                return std::string{"OK"};
            } else if constexpr (std::is_same_v<Operation, ReadGpioMode>) {
                if (!valid_pin(operation.pin)) {
                    return std::unexpected(invalid_pin_message(operation.pin));
                }
                return gpio.get_mode(operation.pin) == Hardware::GPIO::Mode::INPUT
                    ? std::string{"INPUT"}
                    : std::string{"OUTPUT"};
            } else if constexpr (std::is_same_v<Operation, WriteGpioLevel>) {
                if (!valid_pin(operation.pin)) {
                    return std::unexpected(invalid_pin_message(operation.pin));
                }
                if (gpio.get_mode(operation.pin) != Hardware::GPIO::Mode::OUTPUT) {
                    return std::unexpected(
                        "Cannot write GPIO pin " + std::to_string(operation.pin) +
                        " while it is configured as input");
                }
                gpio.write_pin(operation.pin, operation.level);
                return std::string{"OK"};
            } else if constexpr (std::is_same_v<Operation, ReadGpioLevel>) {
                if (!valid_pin(operation.pin)) {
                    return std::unexpected(invalid_pin_message(operation.pin));
                }
                return gpio.read_pin(operation.pin) == Hardware::GPIO::Level::Low
                    ? std::string{"LOW"}
                    : std::string{"HIGH"};
            } else {
                return std::string{kHelpText};
            }
        },
        command);
}

} 
