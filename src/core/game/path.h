// The way of the party over the map.
#pragma once

#include <optional>
#include <vector>

#include "core/model/model.h"

namespace ors::core {

/// Cells to go through, the last one is the goal. The way is not always the shortest one,
/// and if there is none, it leads to the cell nearest to the goal. Empty: stay.
std::vector<Point> find_path(const Map& map, Point from, Point to);

}  // namespace ors::core
