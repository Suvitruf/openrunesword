// Where rooms and passages of a map lie. No walls yet: every cell only knows its area.
#pragma once

#include "core/model/model.h"
#include "core/vb.h"

namespace ors::core {

/// How a map is laid out: the field default_style.
enum class MapStyle { Tetris, Cavern, Tubes, Rectangles, HugeCavern, None };

/// Adds rooms and passages until the map has as many rooms as it should. Every room is a new
/// encounter. Passages have negative numbers in the cells, each one has its own.
void lay_out(vb::Random& random, Map& map, MapStyle style);

}  // namespace ors::core
