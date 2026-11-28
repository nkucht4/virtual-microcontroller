#include "core/controllers/gpio_controller.hpp"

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
