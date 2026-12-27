// The page with everything that is known about a creature.
#pragma once

#include <vector>

#include "core/game/game.h"

namespace ors::core {

struct StatusLine {
    enum class Kind { Heading, Text, Gap };
    Kind kind = Kind::Text;
    Message text;
    Message value{};  // of `text`, if it is a table: "Lunacy", "Average"
};

/// 2004:Dt_Main.frm:2330
std::vector<StatusLine> status_lines(const Creature& creature);

/// Lets scripts of the active creature count what the page shows. 2004:Dt_Main.frm:2366
Task<> update_status(Game& game);

}  // namespace ors::core
