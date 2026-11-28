#include "registers_window.hpp"

#include <ftxui/dom/elements.hpp>

#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace {

std::string hex_value(Hardware::Word value) {
    std::ostringstream stream;
    stream << "0x" << std::uppercase << std::hex << std::setfill('0')
           << std::setw(4) << value;
    return stream.str();
}

std::string binary_value(Hardware::Word value) {
    std::string result;
    for (int pin = Hardware::GPIO::kPinCount - 1; pin >= 0; --pin) {
        result += ((value >> pin) & 1U) != 0 ? "1" : "0";
        result += "  ";
    }
    return result;
}

ftxui::Element register_line(
    std::string name,
    std::string bits,
    Hardware::Word value,
    ftxui::Color value_color) {
    using namespace ftxui;
    return hbox({
        text(std::move(name)) | color(Color::RGB(255, 80, 220)),
        text("  "),
        text(std::move(bits)),
        text(hex_value(value)) | color(value_color) | bold,
    });
}

} // namespace

ftxui::Element render_registers_window(
    const vmcu::controllers::GpioSnapshot& snapshot) {
    using namespace ftxui;

    std::string modes;
    for (int pin = Hardware::GPIO::kPinCount - 1; pin >= 0; --pin) {
        modes += snapshot.modes[static_cast<std::size_t>(pin)] ==
                Hardware::GPIO::Mode::OUTPUT
            ? "OUT "
            : " IN ";
    }

    std::string header = "pin   ";
    for (int pin = Hardware::GPIO::kPinCount - 1; pin >= 0; --pin) {
        header += "PA" + std::to_string(pin) + " ";
    }
    header += "HEX";

    std::vector<Element> lines{
        text(header) | color(Color::RGB(100, 240, 255)) | bold,
        separator() | color(Color::RGB(40, 100, 120)),
        register_line("MODER", std::move(modes), snapshot.moder,
                      Color::RGB(255, 220, 90)),
        register_line("ODR  ", binary_value(snapshot.odr), snapshot.odr,
                      Color::RGB(100, 255, 140)),
        register_line("IDR  ", binary_value(snapshot.idr), snapshot.idr,
                      Color::RGB(80, 210, 255)),
        filler(),
    };

    if (snapshot.last_write) {
        const char* name = snapshot.last_write->offset == 0 ? "MODER"
            : snapshot.last_write->offset == 4 ? "IDR"
                                               : "ODR";
        lines.push_back(text(
            "last write: " + std::string{name} + " <- " +
            hex_value(snapshot.last_write->new_value) + "  (write #" +
            std::to_string(snapshot.last_write->sequence) + ")") |
            color(Color::RGB(255, 135, 220)));
    } else {
        lines.push_back(text("last write: —") |
                        color(Color::RGB(120, 130, 145)));
    }

    return window(text(" GPIOA REGISTERS ") |
                      color(Color::RGB(0, 235, 255)) | bold,
                  vbox(std::move(lines))) |
           color(Color::RGB(0, 235, 255));
}
