#include "trace_window.hpp"

#include <ftxui/dom/elements.hpp>

#include <string>
#include <vector>

namespace {

std::string waveform(
    const std::vector<vmcu::controllers::GpioTraceSample>& trace,
    std::size_t pin) {
    constexpr std::size_t kColumns = 36;
    const std::size_t first = trace.size() > kColumns
        ? trace.size() - kColumns
        : 0;
    std::string line;
    bool previous_high = false;
    bool has_previous = false;

    for (std::size_t index = first; index < trace.size(); ++index) {
        const bool high =
            trace[index].levels[pin] == Hardware::GPIO::Level::High;
        if (has_previous && high != previous_high) {
            line += high ? "╱" : "╲";
        } else {
            line += high ? "▔" : "▁";
        }
        previous_high = high;
        has_previous = true;
    }

    if (line.empty()) {
        line = "▁";
    }
    return line;
}

} // namespace

ftxui::Element render_trace_window(
    const vmcu::controllers::GpioSnapshot& snapshot) {
    using namespace ftxui;

    std::vector<Element> rows;
    for (std::size_t pin = 0; pin < Hardware::GPIO::kPinCount; ++pin) {
        const std::string direction =
            snapshot.modes[pin] == Hardware::GPIO::Mode::OUTPUT ? "OUT" : " IN";
        rows.push_back(hbox({
            text("PA" + std::to_string(pin)) |
                color(Color::RGB(110, 235, 255)),
            text(" "),
            text(waveform(snapshot.trace, pin)) |
                color(Color::RGB(80, 255, 150)) | bold,
            filler(),
            text(direction) | color(Color::RGB(255, 100, 220)),
        }));
    }

    rows.push_back(separator() | color(Color::RGB(40, 100, 120)));
    rows.push_back(
        text("low ─ high    ● sampled on each GPIO register write") |
        color(Color::RGB(130, 155, 175)));

    return window(text(" TRACE GPIO WRITES ") |
                      color(Color::RGB(0, 235, 255)) | bold,
                  vbox(std::move(rows))) |
           color(Color::RGB(0, 235, 255));
}
