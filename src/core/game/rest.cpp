#include "core/game/rest.h"

#include <utility>

#include "core/game/battle.h"
#include "core/game/dialog.h"
#include "core/game/travel.h"
#include "core/game/turn.h"
#include "core/vb.h"

namespace ors::core {
namespace {

constexpr int whole_night = 65;  // in turns

int turns_to_sleep(Game& game) {
    const int now = game.tome.turn;
    const int usual = now > 150  ? whole_night
                      : now < 40 ? vb::round(whole_night * 2 / 3.0)
                                 : vb::round(whole_night / 3.0);
    return vb::round(usual + 16 * (game.random.next() - 0.5));
}

void get_well(Creature& creature, const Ruleset& rules) {
    if (creature.is_alive()) {
        creature.set_hp(creature.hp + (creature.hp_max - creature.hp) / whole_night + 1);
        creature.set_eternium(creature.eternium_max(rules), rules);
    }
}

/// A half of it if the party has not slept well.
int turns_awake_after(Game& game, bool disturbed) {
    const int usual = vb::round(game.map->wander_interval * (1 + 0.1 * (game.random.next() - 0.5)));
    return disturbed ? vb::round(usual / 2.0) : usual;
}

/// Encounters that authors and scripts have made have names of their own.
bool is_empty_place(const Encounter& encounter) { return encounter.name == Encounter().name; }

}  // namespace

bool can_camp(const Game& game) {
    return game.rules.party_can_camp && !game.in_combat() &&
           (has_bit(game.map->generate, Map::CanRest) || game.encounter->is(Encounter::CanRest));
}

Task<> camp(Game& game) {
    if (!can_camp(game)) {
        co_return;
    }
    stop_walking(game);
    if (game.rest.turns_awake > 0) {
        co_await tell(game, Message::phrase("camp.not_tired", {{"count", game.rest.turns_awake}}));
        co_return;
    }
    const int turns = turns_to_sleep(game);
    bool disturbed = false;
    for (int i = 0; i < turns && game.state == Game::State::Playing; ++i) {
        for (const CreaturePtr& member : game.tome.creatures) {
            get_well(*member, game.rules);
            age_triggers(member->triggers);
        }
        co_await pass_time(game);
        disturbed = disturbed || co_await meet_wanderers(game);
    }
    if (game.state != Game::State::Playing) {
        co_return;
    }
    if (game.map->wander_interval > 0) {
        game.rest.turns_awake = turns_awake_after(game, disturbed);
    }
    game.rest.is_disturbed = disturbed;
    if (!disturbed) {
        co_await tell(game, Message::phrase("camp.rested", {{"count", turns}}));
    } else if (!game.in_combat()) {
        co_await wake_up(game);
    }
}

Task<> wake_up(Game& game) {
    if (std::exchange(game.rest.is_disturbed, false)) {
        co_await tell(game, Message::phrase("camp.disturbed"));
    }
}

Task<bool> meet_wanderers(Game& game) {
    if (!game.rules.monsters_wander || game.in_combat() || game.state != Game::State::Playing ||
        !std::exchange(game.walk.has_moved, false) || game.position() == game.walk.last_exit) {
        co_return false;
    }
    const Map& map = *game.map;
    Encounter& here = *game.encounter;
    if (!is_empty_place(here) || map.wandering_creatures.empty()) {
        co_return false;
    }
    here.creatures.clear();
    enum Classification { Monsters = 0, Hordes = 2 };  // other places are treasures and the like
    if (map.wander_hazard <= 0 || 100 * game.random.next() > map.wander_hazard ||
        (here.classification != Monsters && here.classification != Hordes)) {
        co_return false;
    }
    const double for_party = game.random.next() * static_cast<double>(game.tome.creatures.size());
    int count = vb::round(for_party + 3 * game.random.next());
    if (here.classification == Hordes) {
        count = vb::floor(count * 1.5);
    }
    for (int i = 0; i < count; ++i) {
        here.creatures.add()->copy_from(*game.random.one_of(map.wandering_creatures));
    }
    if (here.creatures.empty()) {
        co_return false;  // the original told about an attack all the same
    }
    here.set(Encounter::CanFight, true);
    co_await tell(game, Message::phrase("camp.wanderers"));
    co_await start_battle(game);
    co_return true;
}

void let_wanderers_go(Game& game) {
    if (game.rules.monsters_wander && game.encounter->index == 0) {
        game.encounter->creatures.clear();
    }
}

}  // namespace ors::core
