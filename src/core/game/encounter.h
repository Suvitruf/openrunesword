// The party comes to a place where something is going on.
#pragma once

#include "core/game/game.h"

namespace ors::core {

/// Goes through everything that awaits the party in the encounter where it stands now: scripts,
/// the description and the choice between talk, fight and flight. 2004:Dt_Main.frm:12396
Task<> enter_encounter(Game& game);

/// Runs the scripts of the place where the party stands. "CreatureNow" is the active member, and
/// "ItemNow" is what it holds. The original took the creature of the last event, maybe a monster or
/// nobody at all: gifts were lost, and things disappeared from a wrong bag.
Task<bool> fire_on_visit(Game& game, Event event);

/// The encounter where the party stands. A blank one if there is none, its number is 0.
std::shared_ptr<Encounter> encounter_here(const Game& game);

/// A script changes the map around the party. The encounter where it stands may appear or
/// disappear. 2004:Events.bas:2165
Task<> set_active(Game& game, std::shared_ptr<Encounter> encounter, bool active);

}  // namespace ors::core
