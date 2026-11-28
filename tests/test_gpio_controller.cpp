#include "core/controllers/gpio_controller.hpp"
#include "core/parser/command.hpp"
#include "core/parser/parser.hpp"

#include <catch2/catch_test_macros.hpp>

TEST_CASE("GPIO controller observes hardware writes through Boost signals") {
    Hardware::GPIO gpio;
    vmcu::controllers::GpioController controller(gpio);

    gpio.set_mode(3, Hardware::GPIO::Mode::OUTPUT);
    gpio.write_pin(3, Hardware::GPIO::Level::High);

    const auto snapshot = controller.snapshot();
    REQUIRE(snapshot.modes[3] == Hardware::GPIO::Mode::OUTPUT);
    REQUIRE(snapshot.levels[3] == Hardware::GPIO::Level::High);
    REQUIRE(snapshot.odr == (1U << 3));
    REQUIRE(snapshot.idr == (1U << 3));
    REQUIRE(snapshot.last_write.has_value());
    REQUIRE(snapshot.last_write->offset == 8);
    REQUIRE(snapshot.last_write->old_value == 0);
    REQUIRE(snapshot.last_write->new_value == (1U << 3));
    REQUIRE(snapshot.last_write->sequence == 2);
    REQUIRE(snapshot.trace.size() == 3);
    REQUIRE(snapshot.trace.back().levels[3] == Hardware::GPIO::Level::High);
}

TEST_CASE("multi-pin GPIO commands update each register atomically") {
    Hardware::GPIO gpio;
    vmcu::controllers::GpioController controller(gpio);

    auto set_modes = Commands::parse("write gpio 1 2 3 4 mode output");
    REQUIRE(set_modes);
    REQUIRE(Commands::execute(*set_modes, gpio) == "OK");

    auto set_levels = Commands::parse("write gpio 1 2 3 4 high");
    REQUIRE(set_levels);
    REQUIRE(Commands::execute(*set_levels, gpio) == "OK");

    const auto snapshot = controller.snapshot();
    constexpr Hardware::Word expected = 0b00011110;
    REQUIRE(snapshot.odr == expected);
    REQUIRE(snapshot.idr == expected);
    REQUIRE(snapshot.last_write->sequence == 2);
    REQUIRE(snapshot.trace.size() == 3);
    for (uint8_t pin = 1; pin <= 4; ++pin) {
        REQUIRE(snapshot.levels[pin] == Hardware::GPIO::Level::High);
    }
}
