#include "peripheral.hpp"

#include <stdexcept>
#include <utility>

namespace Hardware {
    namespace {
        Word field_mask(const Field& field) {
            if (field.width == 0 || field.position >= kRegisterWidth ||
                field.width > kRegisterWidth - field.position) {
                return 0;
            }

            const Word value_mask = field.width == kRegisterWidth
                    ? ~Word{0}
                    : (Word{1} << field.width) - 1;
            return value_mask << field.position;
        }
    }

    Register::Register(std::string name, Word reset_value, std::vector<Field> fields)
        : name_(std::move(name)),
          reset_value_(reset_value),
          current_value_(reset_value),
          fields_(std::move(fields)) {}

    void Register::reset() {
        current_value_ = reset_value_;
    }

    Word Register::read() const {
        Word write_only_mask = 0;
        for (const Field& field : fields_) {
            if (field.access_type == AccessType::WO) {
                write_only_mask |= field_mask(field);
            }
        }
        return current_value_ & ~write_only_mask;
    }

    void Register::write(Word value) {
        Word described_mask = 0;
        Word next_value = current_value_;

        for (const Field& field : fields_) {
            const Word mask = field_mask(field);
            described_mask |= mask;

            switch (field.access_type) {
            case AccessType::RW:
            case AccessType::WO:
                next_value = (next_value & ~mask) | (value & mask);
                break;
            case AccessType::RO:
                break;
            case AccessType::RC_W0:
                next_value &= value | ~mask;
                break;
            }
        }

        const Word undescribed_mask = ~described_mask;
        current_value_ = (next_value & ~undescribed_mask) |
                         (value & undescribed_mask);
    }

    void Register::hardware_set(Word value) {
        current_value_ = value;
    }

    Peripheral::Peripheral(Word base_address)
        : base_address_(base_address) {}

    void Peripheral::reset() {
        for (auto& [offset, reg] : offset_2_registers_) {
            reg.reset();
        }
    }

    void Peripheral::reset_register(Word offset) {
        const auto it = offset_2_registers_.find(offset);
        if (it == offset_2_registers_.end()) {
            throw std::out_of_range("No register at the requested offset");
        }
        it->second.reset();
    }

    Word Peripheral::read(Word offset) const {
        const auto it = offset_2_registers_.find(offset);
        if (it == offset_2_registers_.end()) {
            throw std::out_of_range("No register at the requested offset");
        }
        return it->second.read();
    }

    void Peripheral::write(Word offset, Word v) {
        const auto it = offset_2_registers_.find(offset);
        if (it == offset_2_registers_.end()) {
            throw std::out_of_range("No register at the requested offset");
        }

        const Word old_value = it->second.read();
        it->second.write(v);
        on_write(offset, old_value);
    }

    bool Peripheral::has_register(Word offset) const {
        return offset_2_registers_.contains(offset);
    }

    Peripheral& Peripheral::add_register(Register r) {
        const Word offset =
            static_cast<Word>(offset_2_registers_.size() * sizeof(Word));
        auto [it, inserted] =
            offset_2_registers_.try_emplace(offset, std::move(r));
        if (!inserted) {
            throw std::logic_error("A register already exists at that offset");
        }
        return *this;
    }

}