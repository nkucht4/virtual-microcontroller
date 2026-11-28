#pragma once

#include "core/controllers/gpio_controller.hpp"

#include <ftxui/dom/elements.hpp>

ftxui::Element render_registers_window(
    const vmcu::controllers::GpioSnapshot& snapshot);
