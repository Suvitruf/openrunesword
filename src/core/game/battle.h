// Battles: who fights, whose turn it is and how it ends.
#pragma once

#include "core/game/game.h"

namespace ors::core {

/// Begins a battle with the creatures of the encounter. Like the original it does not wait for the
/// end: it returns when the first turn of a player comes, and the script that has begun the battle
/// goes on. 2004:Dt_Main.frm:4917
Task<> start_battle(Game& game);

/// The turn of the active creature is over. Returns when the turn of a player comes, or when the
/// battle is over. 2004:Dt_Main.frm:4438
Task<> next_turn(Game& game);

/// A script has changed who is here: some creatures leave the battle, others get a cell and an
/// initiative, and the round goes on. In the original it began anew from the second fighter, who
/// could have one turn after another without an end.
void gather_fighters(Game& game);

// What a player does with the active creature.

/// Goes closer if it has to, and strikes. 2004:Dt_Main.frm:14127
Task<> attack(Game& game, CreaturePtr target);
Task<> go_over_field(Game& game, Point cell);
/// Points that are left protect until the next turn, and the first enemy who comes close gets a
/// blow. 2004:Dt_Main.frm:3646
Task<> defend(Game& game);
/// Points that are left are for blows against everybody who comes in the range of the weapon. Only
/// in 2.6.4. Dt_Main.frm:4369
Task<> guard(Game& game);
/// The turn goes on at the end of the round. 2004:Dt_Main.frm:4425
Task<> wait_in_battle(Game& game);
/// Runs to the edge of the field. The party on the map leaves the place too, as soon as the battle
/// is over. 2004:Dt_Main.frm:12152
Task<> run_away(Game& game);

/// After everything that a player does: without action points or enemies the turn is over.
Task<> finish_battle_action(Game& game);

}  // namespace ors::core
