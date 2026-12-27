// A small map with a party of two and two creatures, for tests of the rules.
#pragma once

#include <memory>
#include <optional>
#include <string>

#include "core/game/battle.h"
#include "core/game/game.h"
#include "test_host.h"

namespace ors::tests {

struct Camp {
    TestHost host;
    core::GameFiles files{{}, [](const std::string&) { return std::optional<std::string>(); }};
    core::Game game{files, host, 1};
    std::shared_ptr<core::Encounter> encounter;
    core::CreaturePtr borak, nira, goblin, orc;

    Camp() {
        game.map = std::make_shared<core::Map>();
        game.map->resize(9, 9);
        game.map->runes.fill(0);
        const int grass = game.map->tiles.add()->index;
        for (int x = 0; x <= 9; ++x) {
            for (int y = 0; y <= 9; ++y) {
                game.map->at(x, y).bottom = grass;
            }
        }
        encounter = game.map->encounters.add();
        encounter->name = "Camp";
        for (int x = 0; x < 9; ++x) {
            game.map->at(x, 3).encounter = encounter->index;
        }
        game.encounter = encounter;
        game.tome.map_x = 3;
        game.tome.map_y = 3;
        game.walk.goal = game.position();
        borak = add_member("Borak");
        nira = add_member("Nira");
        goblin = add_guest("Goblin");
        orc = add_guest("Orc");
        game.active = borak;
    }
    Camp(const Camp&) = delete;
    Camp& operator=(const Camp&) = delete;

    core::CreaturePtr add_member(const char* name) {
        const auto member = add_hero(game.tome, name);
        member->hp = member->hp_max = 20;
        member->set_action_points(10);
        return member;
    }
    core::CreaturePtr add_guest(const char* name) const {
        const auto guest = encounter->creatures.add();
        guest->name = name;
        guest->hp = guest->hp_max = 10;
        guest->set(core::Creature::Aggressive, false);
        return guest;
    }
};

/// All members of the party run away, enemies do what they like.
inline void flee_from_battle(core::Game& game) {
    for (int i = 0; game.in_combat(); ++i) {
        REQUIRE(i < 200);
        const bool is_member = game.tome.creatures.contains(game.active);
        run(is_member ? core::run_away(game) : core::next_turn(game));
    }
}

}  // namespace ors::tests
