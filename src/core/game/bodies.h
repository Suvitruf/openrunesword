// What is left of the dead by the rules of 2.6.4: a thing that can be carried, with everything that
// the creature had. Its trigger "Dead body" holds the creature itself, scripts of healers take it
// out from there.
//
// In the original a body appeared at the moment of death, but the creature stayed in the battle or
// on the map too. At the next visit it left another body with the same things. Here the dead are
// either creatures or bodies: a member of the party until the turn ends, others until the end of
// the battle.
#pragma once

#include "core/game/game.h"

namespace ors::core {

/// Writes down when the creature has died, and in a battle also who has killed it.
void remember_death(const Game& game, Creature& dead);

/// The dead of the party become bodies. Those whom a spell has raised for some turns stay as they
/// are, they have a trigger "Limited duration". True if somebody has left the party.
/// Dt_Main.frm:10210
bool part_with_the_dead(Game& game);

/// The dead of the encounter become bodies. Dt_Main.frm:14033
void clear_the_dead(Game& game);

/// The creature whose body this is, null if this is another thing.
CreaturePtr find_dead_in(const Item& item);

/// What the player reads about a body.
Message describe_body(const Creature& dead);

}  // namespace ors::core
