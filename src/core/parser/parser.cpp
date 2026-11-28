#include "parser.hpp"

#include <charconv>
#include <cctype>
#include <string_view>
#include <utility>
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

std::expected<std::vector<uint8_t>, std::string> parse_pins(
    const std::vector<std::string_view>& tokens,
    std::size_t begin,
    std::size_t end) {
    if (begin == end) {
        return std::unexpected(std::string{"At least one GPIO pin is required"});
    }

    std::vector<uint8_t> pins;
    pins.reserve(end - begin);
    for (std::size_t index = begin; index < end; ++index) {
        auto pin = parse_pin(tokens[index]);
        if (!pin) {
            return std::unexpected(pin.error());
        }
        pins.push_back(*pin);
    }
    return pins;
}

std::unexpected<std::string> invalid_syntax() {
    return std::unexpected(
        std::string{"Invalid command syntax. Type 'help' for available commands."});
}

} // namespace

std::expected<Command, std::string> parse(std::string_view input) {
    const auto tokens = tokenize(input);
    if (tokens.size() == 1 && tokens[0] == "help") {
        return Command{Help{}};
    }
    if (tokens.empty()) {
        return invalid_syntax();
    } // namespace Commands

    const bool is_write = tokens[0] == "write";
    const bool is_read = tokens[0] == "read";
    if ((!is_write && !is_read) || tokens.size() < 3 || tokens[1] != "gpio") {
        return invalid_syntax();
    }

    if (is_read) {
        const bool read_mode = tokens.back() == "mode";
        const std::size_t pin_end = read_mode ? tokens.size() - 1 : tokens.size();
        auto pins = parse_pins(tokens, 2, pin_end);
        if (!pins) {
            return std::unexpected(pins.error());
        }
        return read_mode
            ? Command{ReadGpioMode{std::move(*pins)}}
            : Command{ReadGpioLevel{std::move(*pins)}};
    }

    if (tokens.size() >= 4 && tokens[tokens.size() - 2] == "mode") {
        auto pins = parse_pins(tokens, 2, tokens.size() - 2);
        if (!pins) {
            return std::unexpected(pins.error());
        }
        if (tokens.back() == "input") {
            return Command{WriteGpioMode{
                std::move(*pins), Hardware::GPIO::Mode::INPUT}};
        }
        if (tokens.back() == "output") {
            return Command{WriteGpioMode{
                std::move(*pins), Hardware::GPIO::Mode::OUTPUT}};
        }
        return invalid_syntax();
    }
    if (tokens.size() >= 4 && (tokens.back() == "low" || tokens.back() == "high")) {
        auto pins = parse_pins(tokens, 2, tokens.size() - 1);
        if (!pins) {
            return std::unexpected(pins.error());
        }
        const auto level = tokens.back() == "low"
            ? Hardware::GPIO::Level::Low
            : Hardware::GPIO::Level::High;
        return Command{WriteGpioLevel{std::move(*pins), level}};
    }

    return invalid_syntax();
}

}
