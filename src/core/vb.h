// Arithmetic of Visual Basic 6. The rules of the game depend on it. In memory
// numbers are plain int: a 16-bit Integer that overflowed stopped the original game, so nothing in
// the data relies on that.
#pragma once

#include <cstddef>
#include <cstdint>
#include <utility>
#include <vector>

namespace ors::core::vb {

/// CInt and any assignment of a fraction to a whole number: halves go to the even neighbour.
int round(double value);

/// Int: rounds down, Int(-0.5) is -1.
int floor(double value);

/// Fix: rounds towards zero, Fix(-0.5) is 0.
int fix(double value);

/// The generator behind Rnd. Everything random in the rules goes through one object of this class,
/// animation must not touch it.
class Random {
public:
    /// Without a seed gives the same numbers as a VB6 program that never called Randomize.
    explicit Random(std::uint32_t seed = 0x50000);

    /// Rnd: from 0 to 1, without 1.
    double next();

    /// Int(Rnd * count): from 0 to count - 1.
    int below(int count);

    /// Int(Rnd * sides) + 1, a throw of one die.
    int die(int sides) { return below(sides) + 1; }

    /// An element of a list that is not empty.
    template <class List>
    const auto& one_of(const List& list) {
        return list[static_cast<std::size_t>(below(static_cast<int>(list.size())))];
    }

    /// Every element changes places with a random one, like in the original. 2004:Random.bas:122
    template <class T>
    void shuffle(std::vector<T>& list) {
        for (T& element : list) {
            std::swap(element,
                      list[static_cast<std::size_t>(below(static_cast<int>(list.size())))]);
        }
    }

    std::uint32_t state() const { return state_; }

private:
    std::uint32_t state_;
};

}  // namespace ors::core::vb
