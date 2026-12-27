// A player without much imagination, who brings any battle to its end.
#pragma once

#include "core/game/battle.h"
#include "core/game/battle_moves.h"
#include "core/game/battlefield.h"
#include "test_host.h"

namespace ors::tests {

/// Null if there is nobody.
inline core::CreaturePtr nearest_enemy(const core::Game& game) {
    core::CreaturePtr nearest;
    for (const core::Fighter& fighter : game.battle->fighters) {
        const core::Creature& candidate = *fighter.creature;
        if (core::are_enemies(*game.active, candidate) && candidate.is_alive() &&
            (!nearest || core::combat_range(*game.active, candidate) <
                             core::combat_range(*game.active, *nearest))) {
            nearest = fighter.creature;
        }
    }
    return nearest;
}

inline bool is_fighting(const core::Game& game) {
    return game.in_combat() && game.state == core::Game::State::Playing;
}

/// Goes to the nearest enemy and strikes.
inline void go_and_strike(core::Game& game) {
    const core::CreaturePtr me = game.active;
    REQUIRE(me->is_alive());
    REQUIRE(!me->is(core::Creature::DmControlled));
    for (const core::Fighter& fighter : game.battle->fighters) {
        REQUIRE(core::Field::contains(core::cell_of(*fighter.creature)));
    }
    const auto battle = game.battle;
    const core::Point cell = core::cell_of(*me);
    const int points = me->action_points();
    if (const core::CreaturePtr enemy = nearest_enemy(game)) {
        run(core::attack(game, enemy));
    }
    if (core::keeps_turn(game, battle, me) && me->action_points() == points &&
        core::cell_of(*me) == cell) {
        run(core::defend(game));  // there is nothing else to do
    }
}

/// If nobody wins for a long time, runs away. Returns the number of actions.
inline int fight(core::Game& game) {
    constexpr int patience = 400;
    int actions = 0;
    while (is_fighting(game)) {
        ++actions;
        REQUIRE(actions < patience * 2);
        if (!game.active->is_alive()) {
            run(core::next_turn(game));
        } else if (actions > patience) {
            run(core::run_away(game));
        } else {
            go_and_strike(game);
        }
    }
    return actions;
}

}  // namespace ors::tests
