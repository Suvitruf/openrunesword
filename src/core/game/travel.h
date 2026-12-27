// The party goes over the map and from one map to another.
#pragma once

#include <string_view>

#include "core/game/game.h"

namespace ors::core {

/// Where a tome or an entry point leads.
struct Destination {
    int area = 0;  // zero: out of the tome
    int map = 0;
    int entry = 0;               // an entry point of that map, or
    Point cell{};                // if there is none with this number, a cell
    std::string_view name = {};  // scripts may give the name of the map instead of its number
};

/// Begins the tome that is in the game, or goes on with it.
Task<> start_tome(Game& game);

/// The party appears on another map. A map that is not in the tome is reported to the player.
Task<> go_to_map(Game& game, Destination destination);

/// The party sets off. A goal that cannot be reached is replaced by the nearest cell.
void go_to_cell(Game& game, Point goal);

/// One step to a neighbour cell, for the keyboard. A wall stops the party, the original led it
/// around the wall.
void go_to_side(Game& game, int side);

/// Call it again and again while game.walk.moving is true.
Task<> take_step(Game& game);

/// What had to wait until a battle was over: a script of the tome may begin one on any step.
Task<> finish_arrival(Game& game);

/// If there is an exit where the party stands, asks whether to use it. 2004:Dt_Main.frm:12315
Task<> offer_exit(Game& game);

/// The party stays where it is.
void stop_walking(Game& game);

}  // namespace ors::core
