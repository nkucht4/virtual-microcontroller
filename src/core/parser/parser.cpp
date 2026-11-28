#include "parser.hpp"

#include <charconv>
#include <cctype>
#include <string_view>
#include <vector>

namespace Commands {
namespace {

std::vector<std::string_view> tokenize(std::string_view input) {
    std::vector<std::string_view> tokens;
    std::size_t position = 0;

    while (position < input.size()) {
        while (position < input.size() &&
               std::isspace(static_cast<unsigned char>(input[position]))) {
            ++position;
        }

        const std::size_t start = position;
        while (position < input.size() &&
               !std::isspace(static_cast<unsigned char>(input[position]))) {
            ++position;
        }

        if (start != position) {
            tokens.push_back(input.substr(start, position - start));
        }
    }

    return tokens;
}

std::expected<uint8_t, std::string> parse_pin(std::string_view token) {
    unsigned int pin = 0;
    const auto [end, error] =
        std::from_chars(token.data(), token.data() + token.size(), pin);

    if (error != std::errc{} || end != token.data() + token.size()) {
        return std::unexpected("GPIO pin must be an integer from 0 to 7");
    }
    if (pin >= Hardware::GPIO::kPinCount) {
        return std::unexpected("GPIO pin is out of range (0-7)");
    }

    return static_cast<uint8_t>(pin);
}

std::unexpected<std::string> invalid_syntax() {
    return std::unexpected(
        std::string{"Invalid command syntax. Type 'help' for available commands."});
}

} 

std::expected<Command, std::string> parse(std::string_view input) {
    const auto tokens = tokenize(input);
    if (tokens.size() == 1 && tokens[0] == "help") {
        return Command{Help{}};
    }
    if (tokens.empty()) {
        return invalid_syntax();
    }

    const bool is_write = tokens[0] == "write";
    const bool is_read = tokens[0] == "read";
    if ((!is_write && !is_read) || tokens.size() < 3 || tokens[1] != "gpio") {
        return invalid_syntax();
    }

    auto pin_result = parse_pin(tokens[2]);
    if (!pin_result) {
        return std::unexpected(pin_result.error());
    }
    const uint8_t pin = *pin_result;

    if (is_read && tokens.size() == 4 && tokens[3] == "mode") {
        return Command{ReadGpioMode{pin}};
    }
    if (is_read && tokens.size() == 3) {
        return Command{ReadGpioLevel{pin}};
    }
    if (is_write && tokens.size() == 5 && tokens[3] == "mode") {
        if (tokens[4] == "input") {
            return Command{WriteGpioMode{pin, Hardware::GPIO::Mode::INPUT}};
        }
        if (tokens[4] == "output") {
            return Command{WriteGpioMode{pin, Hardware::GPIO::Mode::OUTPUT}};
        }
        return invalid_syntax();
    }
    if (is_write && tokens.size() == 4) {
        if (tokens[3] == "low") {
            return Command{WriteGpioLevel{pin, Hardware::GPIO::Level::Low}};
        }
        if (tokens[3] == "high") {
            return Command{WriteGpioLevel{pin, Hardware::GPIO::Level::High}};
        }
    }

    return invalid_syntax();
}

} 
