#include "gpio_controller.hpp"

namespace vmcu::controllers {
namespace {

constexpr std::size_t kTraceLimit = 64;

} // namespace

GpioController::GpioController(Hardware::GPIO& gpio)
    : gpio_(gpio),
      write_connection_(gpio.on_write.connect(
          [this](Hardware::Word offset, Hardware::Word old_value) {
              on_write(offset, old_value);
          })) {
    record_sample();
}

GpioSnapshot GpioController::snapshot() const {
    GpioSnapshot result{
        .moder = gpio_.read(
            static_cast<Hardware::Word>(Hardware::GPIO::RegisterType::MODER) *
            sizeof(Hardware::Word)),
        .idr = gpio_.read(
            static_cast<Hardware::Word>(Hardware::GPIO::RegisterType::IDR) *
            sizeof(Hardware::Word)),
        .odr = gpio_.read(
            static_cast<Hardware::Word>(Hardware::GPIO::RegisterType::ODR) *
            sizeof(Hardware::Word)),
        .modes = {},
        .levels = {},
        .trace = std::vector<GpioTraceSample>(trace_.begin(), trace_.end()),
        .last_write = last_write_,
    };

    for (uint8_t pin = 0; pin < Hardware::GPIO::kPinCount; ++pin) {
        result.modes[pin] = gpio_.get_mode(pin);
        result.levels[pin] = gpio_.read_pin(pin);
    }

    return result;
}

void GpioController::on_write(
    Hardware::Word offset,
    Hardware::Word old_value) {
    last_write_ = GpioWrite{
        .offset = offset,
        .old_value = old_value,
        .new_value = gpio_.read(offset),
        .sequence = ++write_sequence_,
    };
    record_sample();
}

void GpioController::record_sample() {
    GpioTraceSample sample{};
    for (uint8_t pin = 0; pin < Hardware::GPIO::kPinCount; ++pin) {
        sample.levels[pin] = gpio_.read_pin(pin);
    }

    trace_.push_back(sample);
    if (trace_.size() > kTraceLimit) {
        trace_.pop_front();
    }
}

} // namespace vmcu::controllers
