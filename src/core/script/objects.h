// How statements number the objects they work with.
#pragma once

#include <initializer_list>

#include "core/script/frame.h"

namespace ors::core::script {

enum class Owner { Creature, Encounter, Item, Trigger, Tome };

/// Statements number the same objects in different orders: five slots of a kind, but one tome.
using Order = std::initializer_list<Owner>;
constexpr Order order_of_search{Owner::Encounter, Owner::Item, Owner::Tome, Owner::Trigger,
                                Owner::Creature};
constexpr Order order_of_move{Owner::Creature, Owner::Encounter, Owner::Item, Owner::Trigger,
                              Owner::Tome};
constexpr Order order_of_triggers{Owner::Creature, Owner::Encounter, Owner::Item, Owner::Tome,
                                  Owner::Trigger};
constexpr Order order_of_creatures{Owner::Encounter, Owner::Tome, Owner::Trigger};

/// Where a list belongs. The slot of the tome is always 0.
struct Place {
    Owner owner = Owner::Tome;
    int slot = -1;  // there is no such place in the order
};
constexpr Place place_of(Order order, int code) {
    for (const Owner owner : order) {
        const int count = owner == Owner::Tome ? 1 : 5;
        if (code < count) {
            return {owner, code};
        }
        code -= count;
    }
    return {};
}

/// What a statement looks for in a list, and the slot where it is or comes to.
struct Element {
    enum class Kind { Creature, Item, Trigger };
    Kind kind;
    int slot;
};
constexpr Element element_of(int code) {
    if (code < 9) {
        return {static_cast<Element::Kind>(code / 3), code % 3 + 1};
    }
    return {static_cast<Element::Kind>((code - 9) / 2 % 3),
            (code - 9) % 2 == 0 ? Frame::now : Frame::target};
}

}  // namespace ors::core::script
