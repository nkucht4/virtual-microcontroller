#pragma once

#include "peripheral.hpp"

#include <array>
#include <cstdint>
#include <span>

namespace Hardware {

class GPIO : public Peripheral {
public:
    static constexpr uint8_t kPinCount = 8;

    GPIO();

    /*
    * MODER:
    *   - 00 input
    *   - 01 output
    *   - 10 and 11 for now undefined
    * IDR: RO, current state of pin
    * ODR: Output value of pin, if its an ouput
    * BSRR: WO, shortcut for changing a single ODR bit
    *
    * */
    enum class RegisterType {
        MODER,      //0x0 
        IDR,        //0x4
        ODR        //0x8
        //BSRR        0xC - currently not supported
    };

    enum class Mode {
        INPUT = 0b00,
        OUTPUT = 0b01
    };

    enum class Level : uint8_t {
        Low  = 0,
        High = 1,
    };

    void set_mode(uint8_t pin, Mode  mode);
    void set_modes(std::span<const uint8_t> pins, Mode mode);
    Mode get_mode(uint8_t pin) const;

    void write_pin(uint8_t pin, Level level);
    void write_pins(std::span<const uint8_t> pins, Level level);
    void set_input_level(uint8_t pin, Level level);
    Level read_pin(uint8_t pin) const;
private:
    Register& getRegister(RegisterType type);
    const Register& getRegister(RegisterType type) const;

    void on_register_write(Word offset, Word old_value);
};

}