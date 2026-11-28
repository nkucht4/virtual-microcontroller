#include "core/parser/parser.hpp"

#include <catch2/catch_test_macros.hpp>

#include <vector>

TEST_CASE("GPIO commands parse with whitespace-separated lowercase syntax") {
    using namespace Commands;

    auto write_mode = parse("write gpio 7 mode output");
    REQUIRE(write_mode);
    REQUIRE(std::get<WriteGpioMode>(*write_mode).pins == std::vector<uint8_t>{7});

    auto read_mode = parse("read gpio 0 mode");
    REQUIRE(read_mode);
    REQUIRE(std::get<ReadGpioMode>(*read_mode).pins == std::vector<uint8_t>{0});

    auto write_level = parse("write gpio 2 high");
    REQUIRE(write_level);
    REQUIRE(std::get<WriteGpioLevel>(*write_level).pins == std::vector<uint8_t>{2});

    auto read_level = parse("read gpio 3");
    REQUIRE(read_level);
    REQUIRE(std::get<ReadGpioLevel>(*read_level).pins == std::vector<uint8_t>{3});

    auto help = parse("  help\n");
    REQUIRE(help);
    REQUIRE(std::holds_alternative<Help>(*help));
}

TEST_CASE("GPIO parser accepts multiple pins in each command form") {
    using namespace Commands;

    const std::vector<uint8_t> expected_pins{1, 2, 7};
    auto write_mode = parse("write gpio 1 2 7 mode output");
    REQUIRE(write_mode);
    REQUIRE(std::get<WriteGpioMode>(*write_mode).pins == expected_pins);

    auto read_mode = parse("read gpio 1 2 7 mode");
    REQUIRE(read_mode);
    REQUIRE(std::get<ReadGpioMode>(*read_mode).pins == expected_pins);

    auto write_level = parse("write gpio 1 2 7 high");
    REQUIRE(write_level);
    REQUIRE(std::get<WriteGpioLevel>(*write_level).pins == expected_pins);

    auto read_level = parse("read gpio 1 2 7");
    REQUIRE(read_level);
    REQUIRE(std::get<ReadGpioLevel>(*read_level).pins == expected_pins);
}

TEST_CASE("GPIO parser rejects invalid pins and malformed commands") {
    using namespace Commands;

    REQUIRE(parse("read gpio 8").error().find("out of range") != std::string::npos);
    REQUIRE_FALSE(parse("read gpio 1 8 2"));
    REQUIRE_FALSE(parse("read gpio -1"));
    REQUIRE_FALSE(parse("read GPIO 0"));
    REQUIRE_FALSE(parse("read gpio"));
    REQUIRE_FALSE(parse("read gpio mode"));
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

TEST_CASE("GPIO commands execute against every listed pin") {
    using namespace Commands;

    Hardware::GPIO gpio;

    auto set_modes = parse("write gpio 1 2 mode output");
    REQUIRE(set_modes);
    REQUIRE(execute(*set_modes, gpio) == "OK");

    auto set_levels = parse("write gpio 1 2 high");
    REQUIRE(set_levels);
    REQUIRE(execute(*set_levels, gpio) == "OK");

    auto read_levels = parse("read gpio 1 2");
    REQUIRE(read_levels);
    REQUIRE(execute(*read_levels, gpio) == "1: HIGH, 2: HIGH");

    auto read_modes = parse("read gpio 1 2 mode");
    REQUIRE(read_modes);
    REQUIRE(execute(*read_modes, gpio) == "1: OUTPUT, 2: OUTPUT");
}

TEST_CASE("GPIO level writes report input mode and invalid command arguments") {
    using namespace Commands;

    Hardware::GPIO gpio;
    REQUIRE(execute(
        Command{WriteGpioMode{{1}, Hardware::GPIO::Mode::OUTPUT}}, gpio) == "OK");
    auto input_write = execute(
        Command{WriteGpioLevel{{1, 0}, Hardware::GPIO::Level::High}}, gpio);
    REQUIRE_FALSE(input_write);
    REQUIRE(input_write.error().find("configured as input") != std::string::npos);

    REQUIRE(gpio.read_pin(1) == Hardware::GPIO::Level::Low);

    auto invalid_pin = execute(Command{ReadGpioLevel{{8}},}, gpio);
    REQUIRE_FALSE(invalid_pin);
    REQUIRE(invalid_pin.error().find("out of range") != std::string::npos);

    auto empty_pins = execute(Command{ReadGpioLevel{{}}}, gpio);
    REQUIRE_FALSE(empty_pins);
    REQUIRE(empty_pins.error().find("At least one") != std::string::npos);
}
