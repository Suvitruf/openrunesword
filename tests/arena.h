// Four fighters, two on each side: Borak and Nira against a goblin and an orc. Nobody acts without
// an order, and nobody dies at once.
#pragma once

#include <doctest/doctest.h>

#include <algorithm>
#include <string>
#include <vector>

#include "camp.h"
#include "core/game/battle.h"
#include "core/game/battle_moves.h"

namespace ors::tests {

using Names = std::vector<std::string>;

struct Arena : Camp {
    Arena() {
        for (const auto& creature : everybody()) {
            creature->set(core::Creature::DmControlled, false);
            creature->hp = creature->hp_max = 1000;
        }
    }
    std::vector<core::CreaturePtr> everybody() const { return {borak, nira, goblin, orc}; }

    void start() {
        run(core::start_battle(game));
        REQUIRE(game.in_combat());
    }
    void give_turn(const core::CreaturePtr& creature) {
        for (int i = 0; game.active != creature; ++i) {
            REQUIRE(i < 10);
            run(core::next_turn(game));
        }
        game.battle->find(creature)->lines.clear();
        host.clear();
    }
    static void put(const core::CreaturePtr& creature, int column, int row) {
        creature->column = column;
        creature->row = row;
    }
    /// Everybody stands far from the others.
    void spread() {
        put(borak, 1, 1);
        put(nira, 1, 12);
        put(goblin, 13, 1);
        put(orc, 13, 12);
    }
    Names order() const {
        Names names;
        for (const core::Fighter& fighter : game.battle->fighters) {
            names.push_back(fighter.creature->name);
        }
        return names;
    }
    /// What the player reads above a creature.
    Names lines(const core::CreaturePtr& creature) const {
        Names keys;
        for (const core::Message& line : game.battle->find(creature)->lines) {
            keys.push_back(line.text);
        }
        return keys;
    }
};

inline bool contains(const Names& names, const std::string& name) {
    return std::find(names.begin(), names.end(), name) != names.end();
}

inline core::ItemPtr arm(const core::CreaturePtr& creature, core::ItemFamily family,
                         int range = 0) {
    const auto weapon = creature->items.add();
    weapon->name = "Weapon";
    weapon->family = static_cast<int>(family);
    weapon->set_wear_type(core::Item::OneHand);
    weapon->set_range_type(range);
    weapon->set_ready(true);
    weapon->damage = 1;  // 1d4
    return weapon;
}

}  // namespace ors::tests
