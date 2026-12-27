// Pictures of dice.
#pragma once

#include "app/ui/ui.h"

namespace ors::app {

constexpr float die_size = 40;

/// Where a die lies in the file: a column and a row. The side is from 1, or the die is in the air:
/// 0, -1, -2 or -3.
SDL_Point place_of_die(int sides, int side);

void draw_die(Ui& ui, int sides, int side, float x, float y);

}  // namespace ors::app
