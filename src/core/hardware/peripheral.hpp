#pragma once

#include "hardware_types.hpp"

#include <boost/container/flat_map.hpp>
#include <boost/signals2/signal.hpp>

#include <cstdint>
#include <string>
#include <vector>

namespace Hardware {

    constexpr uint8_t kRegisterWidth = 32;

    enum class AccessType {
        RW,
        RO,
        WO,
        RC_W0,
    };

    struct Field {
        std::string name;
        uint8_t position;
        uint8_t width;        // in bits
        AccessType access_type;
    };

    class Register {
    public:
        Register(std::string name, Word reset_value, std::vector<Field> fields);

        void reset();
        Word read() const;
        void write(Word value);
        void hardware_set(Word value);

    private:
        std::string name_;
        Word reset_value_;
        Word current_value_;
        std::vector<Field> fields_;

    };

    class Peripheral {
    public:
        using WriteSignal = boost::signals2::signal<void(Word offset, Word old_value)>;

        explicit Peripheral(Word base_address);
        virtual ~Peripheral() = default;

        void reset();
        void reset_register(Word offset);

        Word read(Word offset) const;
        void write(Word offset, Word v);

        bool has_register(Word offset) const;
        Peripheral& add_register(Register r);

        WriteSignal on_write;

    protected:
        Word base_address_;
        boost::container::flat_map<Word, Register> offset_2_registers_;
    };

}