// Which cells the party sees.
#pragma once

#include "core/model/model.h"

namespace ors::core {

/// Opens the cell of the party and what can be seen from it. An open cell stays open.
void look_around(Map& map, Point from);

}  // namespace ors::core
