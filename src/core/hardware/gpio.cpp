#include "gpio.hpp"

#include <ranges>
#include <stdexcept>
#include <string>
#include <vector>

namespace Hardware {
    namespace {
        std::vector<Field> create_pin_fields(
            std::string prefix, uint8_t width,
            AccessType access, uint8_t bit_offset = 0) {
                return std::views::iota(uint8_t{0}, GPIO::kPinCount)
                    | std::views::transform([&](uint8_t pin) {
                        return Field{
                            prefix + std::to_string(pin),
                            static_cast<uint8_t>(bit_offset + pin * width),
                            width,
                            access
                        }; })
                    | std::ranges::to<std::vector<Field>>(); 
        }

        constexpr Word offset_of(GPIO::RegisterType type) {
            return static_cast<Word>(type) * sizeof(Word);
        }

        constexpr Word pin_mask(uint8_t pin, uint8_t width) {
            return ((Word{1} << width) - 1) << (pin * width);
        }

        void check_pin(uint8_t pin) {
            if (pin >= GPIO::kPinCount) {
                throw std::out_of_range("Invalid GPIO pin");
            }
        }
    }

    GPIO::GPIO() : Peripheral(0) {
        add_register(Register{"MODER", 0, create_pin_fields("MODE", 2, AccessType::RW)})
            .add_register(Register{"IDR", 0, create_pin_fields("ID", 1, AccessType::RO)})
            .add_register(Register{"ODR", 0, create_pin_fields("OD", 1, AccessType::RW)});

        on_write.connect([this](Word offset, Word old_value) {
            on_register_write(offset, old_value);
        });
    }

    void GPIO::set_mode(uint8_t pin, Mode mode) {
        const std::array pins{pin};
        set_modes(pins, mode);
    }

    void GPIO::set_modes(std::span<const uint8_t> pins, Mode mode) {
        for (const uint8_t pin : pins) {
            check_pin(pin);
        }
        if (pins.empty()) {
            return;
        }

        const Word offset = offset_of(RegisterType::MODER);
        Word mask = 0;
        Word bits = 0;
        for (const uint8_t pin : pins) {
            const Word current_pin_mask = pin_mask(pin, 2);
            mask |= current_pin_mask;
            bits |= (static_cast<Word>(mode) << (pin * 2)) & current_pin_mask;
        }

        write(offset, (read(offset) & ~mask) | bits);
    }

    GPIO::Mode GPIO::get_mode(uint8_t pin) const {
        check_pin(pin);

        const Word moder = read(offset_of(RegisterType::MODER));
        const Word bits = (moder >> (pin * 2)) & 0b11;

        return bits == static_cast<Word>(Mode::OUTPUT) ? Mode::OUTPUT : Mode::INPUT;
    }

    // TO DO zamienić na expected
    void GPIO::write_pin(uint8_t pin, Level level) {
        const std::array pins{pin};
        write_pins(pins, level);
    }

    void GPIO::write_pins(std::span<const uint8_t> pins, Level level) {
        for (const uint8_t pin : pins) {
            check_pin(pin);
        }
        if (pins.empty()) {
            return;
        }

        for (const uint8_t pin : pins) {
            if (get_mode(pin) != Mode::OUTPUT) {
                return;
            }
        }

        const Word offset = offset_of(RegisterType::ODR);
        Word mask = 0;
        Word bits = 0;
        for (const uint8_t pin : pins) {
            mask |= pin_mask(pin, 1);
            bits |= static_cast<Word>(level) << pin;
        }

        write(offset, (read(offset) & ~mask) | bits);
    }

    void GPIO::set_input_level(uint8_t pin, Level level) {
        check_pin(pin);

        if (get_mode(pin) != Mode::INPUT) {
            return;
        }

        Register& idr = getRegister(RegisterType::IDR);
        const Word mask = pin_mask(pin, 1);
        const Word bit = static_cast<Word>(level) << pin;

        idr.hardware_set((idr.read() & ~mask) | bit);
    }

    GPIO::Level GPIO::read_pin(uint8_t pin) const {
        check_pin(pin);

        const Word idr = read(offset_of(RegisterType::IDR));
        return static_cast<Level>((idr >> pin) & 1);
    }

    Register& GPIO::getRegister(RegisterType type) {
        return offset_2_registers_.at(offset_of(type));
    }

    const Register& GPIO::getRegister(RegisterType type) const {
        return offset_2_registers_.at(offset_of(type));
    }

    void GPIO::on_register_write(Word offset, Word old_value) {
        if (offset != offset_of(RegisterType::MODER) &&
            offset != offset_of(RegisterType::ODR)) {
            return;
        }

        const Word odr = getRegister(RegisterType::ODR).read();
        Register& idr_reg = getRegister(RegisterType::IDR);
        Word idr = idr_reg.read();

        for (uint8_t pin = 0; pin < kPinCount; ++pin) {
            if (get_mode(pin) == Mode::OUTPUT) {
                const Word mask = pin_mask(pin, 1);
                idr = (idr & ~mask) | (odr & mask);
            }
        }

        idr_reg.hardware_set(idr);
    }
}