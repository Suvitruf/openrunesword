#include "core/vb.h"

#include <cmath>
#include <limits>

namespace ors::core::vb {
namespace {

int to_int(double value) {
    constexpr double lowest = std::numeric_limits<int>::min();
    constexpr double highest = std::numeric_limits<int>::max();
    if (std::isnan(value)) {
        return 0;
    }
    return static_cast<int>(value < lowest ? lowest : value > highest ? highest : value);
}

}  // namespace

int round(double value) {
    const double down = std::floor(value);
    const double rest = value - down;
    if (rest != 0.5) {
        return to_int(rest < 0.5 ? down : down + 1);
    }
    return to_int(std::fmod(down, 2) == 0 ? down : down + 1);
}

int floor(double value) { return to_int(std::floor(value)); }

int fix(double value) { return to_int(std::trunc(value)); }

Random::Random(std::uint32_t seed) : state_(seed & 0xFFFFFF) {}

double Random::next() {
    state_ = (state_ * 0x43FD43FDU + 0xC39EC3U) & 0xFFFFFF;
    return static_cast<double>(state_) / 0x1000000;
}

int Random::below(int count) { return floor(next() * count); }

}  // namespace ors::core::vb
