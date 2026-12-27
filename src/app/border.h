// The frame around the screen. It is made of one piece of 90 x 16 and two corners.
#pragma once

#include "app/ui/ui.h"

namespace ors::app {

// 2004:Dt_Main.frm:9566
void draw_border(Ui& ui);

/// One more row inside, above the party.
void draw_border_row(Ui& ui, float y);

}  // namespace ors::app
