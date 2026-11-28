#pragma once

#include "core/hardware/gpio.hpp"

#include <boost/signals2/connection.hpp>

#include <array>
#include <cstddef>
#include <deque>
#include <optional>
#include <vector>

namespace vmcu::controllers {

struct GpioWrite {
    Hardware::Word offset;
    Hardware::Word old_value;
    Hardware::Word new_value;
    std::size_t sequence;
};

struct GpioTraceSample {
    std::array<Hardware::GPIO::Level, Hardware::GPIO::kPinCount> levels;
};

struct GpioSnapshot {
    Hardware::Word moder;
    Hardware::Word idr;
    Hardware::Word odr;
    std::array<Hardware::GPIO::Mode, Hardware::GPIO::kPinCount> modes;
    std::array<Hardware::GPIO::Level, Hardware::GPIO::kPinCount> levels;
    std::vector<GpioTraceSample> trace;
    std::optional<GpioWrite> last_write;
};

class GpioController {
public:
    explicit GpioController(Hardware::GPIO& gpio);

    GpioSnapshot snapshot() const;

private:
    void on_write(Hardware::Word offset, Hardware::Word old_value);
    void record_sample();

    Hardware::GPIO& gpio_;
    boost::signals2::scoped_connection write_connection_;
    std::deque<GpioTraceSample> trace_;
    std::optional<GpioWrite> last_write_;
    std::size_t write_sequence_ = 0;
};

} // namespace vmcu::controllers
