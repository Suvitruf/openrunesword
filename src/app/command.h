// What the player wants to do on the main screen.
#pragma once

#include <optional>

#include "app/ui/action.h"
#include "core/model/model.h"

namespace ors::app {

struct Command {
    Action action = Action::None;
    /// The party goes there, in a battle the active creature.
    std::optional<core::Point> cell{};
    /// Becomes the active one, in a battle it is attacked. With the action QuickSkill it is the
    /// target of the skill.
    core::CreaturePtr member{};
};

}  // namespace ors::app
