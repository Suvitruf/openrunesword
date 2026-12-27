// Two fighters below the field instead of the party: who has its turn and whom it attacks.
#pragma once

#include <cstddef>

#include "app/ui/ui.h"
#include "core/game/game.h"

namespace ors::app {

class FightPanel {
public:
    static constexpr float left = 129;
    static constexpr float top = 500;
    static constexpr float width = 542;
    static constexpr float height = 84;

    /// The dice of the last blow are shown between the two, if there are any.
    void draw(Ui& ui, const core::Game& game, const core::CreaturePtr& opponent,
              const core::BattleDice* dice);

    /// Dice that fly do not show what they will be.
    enum class Rolling { Nothing, Attack, Damage };
    void roll(Rolling what) { rolling_ = what; }

private:
    void draw_dice(Ui& ui, const core::BattleDice& dice);

    Rolling rolling_ = Rolling::Nothing;
    double seconds_ = 0;
    Uint64 random_ = 1;  // not the one of the rules: a picture must not change the game
};

}  // namespace ors::app
