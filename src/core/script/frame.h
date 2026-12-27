// What a trigger has while it runs.
#pragma once

#include <algorithm>
#include <array>
#include <cstddef>
#include <memory>
#include <string>

#include "core/model/model.h"

namespace ors::core::script {

/// Five references of one kind: Now, A, B, C and Target. The rules fill in Now and Target, the
/// other three begin with blank objects. 2004:TriggerFrame.cls:308
template <class T>
class References {
public:
    const std::shared_ptr<T>& operator[](int slot) {
        std::shared_ptr<T>& object = objects_[place(slot)];
        if (!object) {
            object = std::make_shared<T>();
        }
        return object;
    }
    void set(int slot, std::shared_ptr<T> object) { objects_[place(slot)] = std::move(object); }

private:
    static constexpr std::size_t count = 5;
    /// A damaged file may ask for others. They all are one more object, which nobody else sees.
    static std::size_t place(int slot) { return std::min(static_cast<std::size_t>(slot), count); }

    std::array<std::shared_ptr<T>, count + 1> objects_;
};

struct Frame {
    static constexpr int now = 0;
    static constexpr int target = 4;

    std::array<Point, 5> tiles{};
    References<Encounter> encounters;
    References<Creature> creatures;
    References<Item> items;
    References<Trigger> triggers;

    // Variables of Local
    std::array<int, 3> bytes{};
    std::array<int, 3> integers{};
    std::array<std::string, 3> texts;
    int random = 0;
    int found = 0;
    int fail = 0;   // any number but zero is a failure
    int abort = 0;  // the same
    int stop = 0;

    void break_off() {
        abort = -1;
        stop = -1;
    }
};

}  // namespace ors::core::script
