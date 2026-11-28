#include "core/parser/parser.hpp"

#include <catch2/catch_test_macros.hpp>

#include <string_view>

TEST_CASE("GPIO commands parse with whitespace-separated lowercase syntax") {
    using namespace Commands;

    REQUIRE(std::holds_alternative<WriteGpioMode>(
        *parse("write gpio 7 mode output")));
    REQUIRE(std::holds_alternative<ReadGpioMode>(
        *parse("read gpio 0 mode")));
    REQUIRE(std::holds_alternative<WriteGpioLevel>(
        *parse("write gpio 2 high")));
    REQUIRE(std::holds_alternative<ReadGpioLevel>(
        *parse("read gpio 3")));
    REQUIRE(std::holds_alternative<Help>(*parse("  help\n")));
}

TEST_CASE("GPIO parser rejects invalid pins and malformed commands") {
    using namespace Commands;

    REQUIRE(parse("read gpio 8").error().find("out of range") != std::string::npos);
    REQUIRE_FALSE(parse("read gpio -1"));
    REQUIRE_FALSE(parse("read GPIO 0"));
    REQUIRE_FALSE(parse("write gpio 0 mode input extra"));
    REQUIRE_FALSE(parse("write gpio x high"));
}

TEST_CASE("GPIO command execution uses the hardware and returns values") {
    using namespace Commands;

    Hardware::GPIO gpio;

    auto mode_set = parse("write gpio 1 mode output");
    REQUIRE(mode_set);
    REQUIRE(execute(*mode_set, gpio) == "OK");

    auto pin_set = parse("write gpio 1 high");
    REQUIRE(pin_set);
    REQUIRE(execute(*pin_set, gpio) == "OK");

    auto pin_read = parse("read gpio 1");
    REQUIRE(pin_read);
    REQUIRE(execute(*pin_read, gpio) == "HIGH");

    auto mode_read = parse("read gpio 1 mode");
    REQUIRE(mode_read);
    REQUIRE(execute(*mode_read, gpio) == "OUTPUT");

    auto help = parse("help");
    REQUIRE(help);
    REQUIRE(execute(*help, gpio) == kHelpText);
}

TEST_CASE("GPIO level writes report input mode and invalid command arguments") {
    using namespace Commands;

    Hardware::GPIO gpio;
    auto input_write = execute(Command{WriteGpioLevel{0, Hardware::GPIO::Level::High}}, gpio);
    REQUIRE_FALSE(input_write);
    REQUIRE(input_write.error().find("configured as input") != std::string::npos);

    auto invalid_pin = execute(Command{ReadGpioLevel{8}}, gpio);
    REQUIRE_FALSE(invalid_pin);
    REQUIRE(invalid_pin.error().find("out of range") != std::string::npos);
}
