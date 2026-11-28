#include "ui.hpp"

#include "chip_window.hpp"
#include "console_window.hpp"
#include "core/controllers/gpio_controller.hpp"
#include "core/hardware/gpio.hpp"
#include "registers_window.hpp"
#include "trace_window.hpp"

#include <ftxui/component/component.hpp>
#include <ftxui/component/screen_interactive.hpp>
#include <ftxui/dom/elements.hpp>
#include <ftxui/screen/terminal.hpp>

#include <algorithm>
#include <chrono>
#include <iomanip>
#include <sstream>

namespace {

std::string elapsed_time(std::chrono::steady_clock::time_point start) {
    const auto elapsed =
        std::chrono::steady_clock::now() - start;
    const auto tenths =
        std::chrono::duration_cast<std::chrono::milliseconds>(elapsed).count() /
        100;
    std::ostringstream result;
    result << "t=" << std::setfill('0') << std::setw(2) << tenths / 10
           << "." << tenths % 10;
    return result.str();
}

} // namespace

void run_ui() {
    using namespace ftxui;

    Hardware::GPIO gpio;
    vmcu::controllers::GpioController controller(gpio);
    ScreenInteractive screen = ScreenInteractive::Fullscreen();
    ConsoleWindow console(gpio, screen);
    const auto started_at = std::chrono::steady_clock::now();

    auto console_component = console.component();
    auto root = Renderer(console_component, [&] {
        const auto snapshot = controller.snapshot();
        const auto header = hbox({
            text(" VMCU // GPIOA ") | color(Color::RGB(0, 235, 255)) | bold,
            filler(),
            text("● RUN") | color(Color::RGB(80, 255, 130)) | bold,
            text("  " + elapsed_time(started_at)) |
                color(Color::RGB(255, 220, 90)),
        });

        const auto upper = hbox({
            render_chip_window(snapshot) | flex_grow_factor(2),
            render_registers_window(snapshot) | flex_grow_factor(1),
        });
        const int terminal_width = std::max(1, Terminal::Size().dimx);
        const int trace_width = terminal_width / 3;
        const int console_width = terminal_width - trace_width;
        const auto lower = hbox({
            render_trace_window(snapshot) | size(WIDTH, EQUAL, trace_width),
            console.render() | size(WIDTH, EQUAL, console_width),
        });

        return vbox({
            header,
            separator() | color(Color::RGB(40, 100, 120)),
            upper | flex,
            lower | flex,
            separator() | color(Color::RGB(40, 100, 120)),
            text("[Ctrl+G] help  [Ctrl+L] clear log  [Ctrl+C] quit") |
                color(Color::RGB(135, 175, 195)),
        }) | bgcolor(Color::Black);
    });

    screen.Loop(root);
}
