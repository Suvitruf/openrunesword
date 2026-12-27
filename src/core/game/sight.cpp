#include "core/game/sight.h"

#include <algorithm>
#include <array>

namespace ors::core {
namespace {

// Six broken rays into one quarter, 0 is up-left and 1 is up-right. 2004:Dt_Main.frm:9835
constexpr int end = -1;
constexpr std::array<std::array<int, 6>, 6> rays{{
    {0, 0, 0, 0, end, end},
    {0, 0, 1, 0, 0, end},
    {0, 1, 0, 1, 0, 1},
    {1, 0, 1, 0, 1, 0},
    {1, 1, 0, 1, 1, end},
    {1, 1, 1, 1, end, end},
}};

}  // namespace

// 2004:Dt_Main.frm:12239
void look_around(Map& map, Point from) {
    map.reveal(from.x, from.y);
    for (const bool mirror_up : {false, true}) {
        for (const bool mirror_right : {false, true}) {
            for (const auto& ray : rays) {
                Point cell = from;
                for (int side : ray) {
                    if (side == end) {
                        break;
                    }
                    if (side == 0 && mirror_up) {
                        side = 3;
                    } else if (side == 1 && mirror_right) {
                        side = 2;
                    }
                    if (map.blocks_view(cell.x, cell.y, side)) {
                        break;
                    }
                    cell = Map::neighbour(cell.x, cell.y, side);
                    // The original stays at the edge and looks along it.
                    cell.x = std::clamp(cell.x, 0, map.last_x());
                    cell.y = std::clamp(cell.y, 0, map.last_y());
                    map.reveal(cell.x, cell.y);
                }
            }
        }
    }
}

}  // namespace ors::core
