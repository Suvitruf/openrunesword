// What happens when time passes.
#pragma once

#include <string>
#include <string_view>

#include "core/game/game.h"
#include "core/script/interpreter.h"

namespace ors::core {

/// A turn passes for the whole world: time, runes, the party and the encounter where it is.
/// 2004:Dt_Main.frm:8604
Task<> pass_turn(Game& game);

/// Moves the clock and tells the scripts of the tome about it. 2004:Dt_Main.frm:8678
Task<> pass_time(Game& game);

/// A tenth of a second in the world of the player has passed. This time goes only while the game
/// waits for a command: scripts can count it or move something meanwhile.
/// 2004:Dt_Main.frm:14269
Task<> pass_real_time(Game& game);

/// Every so many points of movement are a turn. 2004:Dt_Main.frm:12209
Task<> spend_steps(Game& game, int points);

/// After everything that the active creature does: without action points it lets time pass, and in
/// a battle its turn is over.
/// 2004:Dt_Main.frm:8256
Task<> finish_action(Game& game);

/// Action points come back and all bonuses go. Triggers set them again every turn.
/// 2004:Dt_Main.frm:8532
void begin_turn(Creature& creature);

/// At the beginning of each of its next turns the creature loses up to 10 points of a variable that
/// scripts know, "Health" or "DefenseBonus". Without a number of turns it never ends.
/// Dt_Main.frm:3131, Dt_Main.frm:1869
void add_ailment(Creature& creature, std::string name, int turns, std::string_view variable,
                 int style = 0);

/// Triggers that last a number of turns lose one, those without any left disappear.
/// 2004:Dt_Main.frm:8749
void age_triggers(Collection<Trigger>& triggers);

}  // namespace ors::core
