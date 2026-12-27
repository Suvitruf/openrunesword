// Where creatures and things of an encounter stand and lie on its map.
#pragma once

#include "core/game/game.h"

namespace ors::core {

/// A free spot on a random cell of the encounter. A creature that finds none stands where another
/// one is. 2004:Random.bas:2339
void place_creature(Game& game, const Encounter& encounter, Creature& creature);
void place_item(Game& game, const Encounter& encounter, Item& item);
/// The same, on a map where the party is not yet.
void place_creature(vb::Random& random, const Map& map, const Encounter& encounter,
                    Creature& creature);
void place_item(vb::Random& random, const Map& map, const Encounter& encounter, Item& item);

/// Things that scripts and generators create have no cell yet, that is, they are at 0, 0. The
/// original looked for one while it was drawing the map. 2004:Dt_Main.frm:13525
void place_new_items(Game& game, const Encounter& encounter);

}  // namespace ors::core
