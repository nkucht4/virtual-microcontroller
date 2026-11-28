#include "console_window.hpp"

#include "core/parser/command.hpp"
#include "core/parser/parser.hpp"

#include <ftxui/component/component.hpp>
#include <ftxui/dom/elements.hpp>

#include <sstream>
#include <utility>

ConsoleWindow::ConsoleWindow(
    Hardware::GPIO& gpio,
    ftxui::ScreenInteractive& screen)
    : gpio_(gpio),
      screen_(screen) {
    ftxui::InputOption input_options;
    input_options.multiline = false;
    input_options.placeholder = "help";
    input_options.on_enter = [this] { execute_command(); };
    input_ = ftxui::Input(&command_, input_options);
}

ftxui::Component ConsoleWindow::component() {
    auto renderer = ftxui::Renderer(input_, [this] { return render(); });
    return ftxui::CatchEvent(renderer, [this](ftxui::Event event) {
        if (event == ftxui::Event::CtrlL) {
            entries_.clear();
            return true;
        }
        if (event == ftxui::Event::CtrlG) {
            command_ = "help";
            execute_command();
            return true;
        }
        if (event == ftxui::Event::CtrlC) {
            screen_.ExitLoopClosure()();
            return true;
        }
        return false;
    });
}

ftxui::Element ConsoleWindow::render() const {
    using namespace ftxui;

    std::vector<Element> lines;
    const std::size_t first = entries_.size() > 8 ? entries_.size() - 8 : 0;
    for (std::size_t index = first; index < entries_.size(); ++index) {
        const Entry& entry = entries_[index];
        const auto status = entry.success
            ? text("✔") | color(Color::RGB(80, 255, 130))
            : text("✘") | color(Color::RGB(255, 75, 110));
        lines.push_back(hbox({
            text(entry.command.empty() ? "" : "vmcu> " + entry.command) |
                color(Color::RGB(190, 210, 225)),
            text(" "),
            status,
            text(" " + entry.result) |
                color(entry.success ? Color::RGB(120, 235, 170)
                                    : Color::RGB(255, 125, 145)),
        }));
    }

    lines.push_back(filler());
    lines.push_back(separator() | color(Color::RGB(40, 100, 120)));
    lines.push_back(hbox({
        text("vmcu> ") | color(Color::RGB(0, 245, 255)) | bold,
        input_->Render() | color(Color::White),
        text("█") | color(Color::RGB(255, 50, 220)),
    }));

    return window(text(" CONSOLE ") |
                      color(Color::RGB(0, 235, 255)) | bold,
                  vbox(std::move(lines))) |
           color(Color::RGB(0, 235, 255));
}

void ConsoleWindow::execute_command() {
    const std::string command = command_;
    command_.clear();
    if (command.empty()) {
        return;
    }

    auto parsed = Commands::parse(command);
    if (!parsed) {
        add_entry({command, parsed.error(), false});
        return;
    }

    auto result = Commands::execute(*parsed, gpio_);
    if (!result) {
        add_entry({command, result.error(), false});
        return;
    }

    if (std::holds_alternative<Commands::Help>(*parsed)) {
        std::istringstream help{*result};
        std::string line;
        while (std::getline(help, line)) {
            add_entry({{}, line, true});
        }
    } else {
        add_entry({command, *result, true});
    }
}

void ConsoleWindow::add_entry(Entry entry) {
    entries_.push_back(std::move(entry));
    if (entries_.size() > 100) {
        entries_.erase(entries_.begin(), entries_.begin() + 20);
    }
}
