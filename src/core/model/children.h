// Lists inside of objects. With them code can go over a whole tome without naming every class.
#pragma once

#include <type_traits>

#include "core/model/model.h"

namespace ors::core {

/// Calls visit(list) for every list of an object, in the order in which the original editor shows
/// them. The maps of an area count as its own. Am_mdi.Frm:3382
template <class T, class Visitor>
void visit_lists(T& owner, Visitor&& visit) {
    using Owner = std::remove_const_t<T>;
    if constexpr (std::is_same_v<Owner, Tome>) {
        visit(owner.creatures);
        visit(owner.journals);
        visit(owner.factoids);
        visit(owner.triggers);
        visit(owner.areas);
    } else if constexpr (std::is_same_v<Owner, Area>) {
        if (owner.plot) {
            visit(owner.plot->maps);
        }
    } else if constexpr (std::is_same_v<Owner, Plot>) {
        visit(owner.maps);
    } else if constexpr (std::is_same_v<Owner, Map>) {
        visit(owner.tile_sets);
        visit(owner.wandering_creatures);
        visit(owner.tiles);
        visit(owner.entry_points);
        visit(owner.themes);
        visit(owner.encounters);
    } else if constexpr (std::is_same_v<Owner, Theme>) {
        visit(owner.encounters);
        visit(owner.triggers);
        visit(owner.creatures);
        visit(owner.items);
        visit(owner.factoids);
    } else if constexpr (std::is_same_v<Owner, Encounter>) {
        visit(owner.triggers);
        visit(owner.creatures);
        visit(owner.items);
    } else if constexpr (std::is_same_v<Owner, Creature>) {
        visit(owner.triggers);
        visit(owner.items);
        visit(owner.conversations);
    } else if constexpr (std::is_same_v<Owner, Item>) {
        visit(owner.items);
        visit(owner.triggers);
    } else if constexpr (std::is_same_v<Owner, Trigger>) {
        visit(owner.creatures);
        visit(owner.items);
        visit(owner.triggers);
    } else if constexpr (std::is_same_v<Owner, Conversation>) {
        visit(owner.topics);
    } else if constexpr (std::is_same_v<Owner, Topic>) {
        visit(owner.triggers);
        visit(owner.factoids);
    }
}

/// Calls visit(object) for an object and for everything inside of it.
template <class T, class Visitor>
void visit_all(T& object, Visitor&& visit) {
    visit(object);
    visit_lists(object, [&](auto& list) {
        for (const auto& element : list) {
            visit_all(*element, visit);
        }
    });
}

}  // namespace ors::core
