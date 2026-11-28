#pragma once

#include <ftxui/component/component.hpp>
#include <ftxui/component/screen_interactive.hpp>
#include <ftxui/dom/elements.hpp>

#include <string>
#include <vector>

namespace Hardware {
class GPIO;
}

class ConsoleWindow {
public:
    ConsoleWindow(Hardware::GPIO& gpio, ftxui::ScreenInteractive& screen);

    ftxui::Component component();
    ftxui::Element render() const;

private:
    struct Entry {
        std::string command;
        std::string result;
        bool success;
    };

    void execute_command();
    void add_entry(Entry entry);

    Hardware::GPIO& gpio_;
    ftxui::ScreenInteractive& screen_;
    ftxui::Component input_;
    std::string command_;
    std::vector<Entry> entries_;
};
