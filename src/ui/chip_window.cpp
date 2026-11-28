#include "chip_window.hpp"

#include <ftxui/dom/elements.hpp>

#include <array>
#include <string>
#include <string_view>
#include <vector>

namespace {

ftxui::Color cyan() {
    return ftxui::Color::RGB(0, 235, 255);
}

ftxui::Element pin_label(
    uint8_t pin,
    Hardware::GPIO::Level level,
    bool left) {
    using namespace ftxui;
    const auto indicator = level == Hardware::GPIO::Level::High
        ? text("●") | color(Color::RGB(80, 255, 130))
        : text("○") | color(Color::RGB(100, 115, 135));
    const auto label = text("PA" + std::to_string(pin)) | color(Color::White);
    return left
        ? hbox({label, text(" "), indicator, text("─")})
        : hbox({text("─"), indicator, text(" "), label});
}

ftxui::Element render_chip_body(const vmcu::controllers::GpioSnapshot& snapshot) {
    using namespace ftxui;

    constexpr std::array<std::string_view, Hardware::GPIO::kPinCount / 2>
        kChipLabels{"          ", "  VMCU    ", "  F4-sim  ", "          "};
    constexpr int kPinColumnWidth = 6;
    constexpr int kChipColumnWidth = 12;
    constexpr std::string_view kChipTop = "┌──────────┐";
    constexpr std::string_view kChipBottom = "└──────────┘";

    std::vector<Element> left_pins;
    std::vector<Element> right_pins;
    for (int pin = 0; pin < Hardware::GPIO::kPinCount / 2; ++pin) {
        left_pins.push_back(pin_label(
            static_cast<uint8_t>(pin),
            snapshot.levels[static_cast<std::size_t>(pin)],
            true) | size(WIDTH, EQUAL, kPinColumnWidth));
        right_pins.push_back(pin_label(
            static_cast<uint8_t>(pin + Hardware::GPIO::kPinCount / 2),
            snapshot.levels[static_cast<std::size_t>(
                pin + Hardware::GPIO::kPinCount / 2)],
            false) | size(WIDTH, EQUAL, kPinColumnWidth));
    }

    std::vector<Element> rows{
        text("      " + std::string{kChipTop} + "      ") | color(Color::RGB(255, 75, 220)),
    };

    for (std::size_t row = 0; row < left_pins.size(); ++row) {
        rows.push_back(hbox({
            left_pins[row],
            text("┤" + std::string{kChipLabels[row]} + "├") |
                color(Color::RGB(255, 75, 220)) |
                size(WIDTH, EQUAL, kChipColumnWidth),
            right_pins[row],
        }));
    }

    rows.push_back(
        text("      " + std::string{kChipBottom} + "      ") |
        color(Color::RGB(255, 75, 220)));
    rows.push_back(text("● HIGH  ○ LOW") | color(Color::RGB(115, 255, 160)));
    return vbox(std::move(rows));
}

} // namespace

ftxui::Element render_chip_window(
    const vmcu::controllers::GpioSnapshot& snapshot) {
    using namespace ftxui;
    return window(text(" CHIP ") | color(cyan()) | bold,
                  render_chip_body(snapshot)) |
           color(cyan());
}
