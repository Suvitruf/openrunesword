// The page of the inventory with everything that is known about a creature.
#pragma once

#include "app/ui/ui.h"
#include "core/model/model.h"

namespace ors::app {

class StatusPage {
public:
    /// The corner of the window is at `x`, `y`.
    void frame(Ui& ui, const core::Creature& creature, float x, float y);

private:
    int first_line_ = 0;
};

}  // namespace ors::app
