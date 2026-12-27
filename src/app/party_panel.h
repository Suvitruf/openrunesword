// Portraits of the party below the map. They work in windows with things and skills too, but not
// in a battle: two fighters are shown there instead.
#pragma once

#include <cstddef>
#include <vector>

#include "app/ui/ui.h"
#include "core/game/game.h"

namespace ors::app {

class PartyPanel {
public:
    static constexpr float top = 500;
    static constexpr float height = 84;
    static constexpr float left = 79;

    explicit PartyPanel(const core::Game& game) : game_(game) {}

    void draw(Ui& ui);

    /// On a small display a window comes so close that the row is out of sight. Then the
    /// portraits stand beside the window while it is open, or the row stays in sight if they
    /// have no room there. Call it in every frame.
    void stand_beside(Ui& ui, const SDL_FRect& window);

    /// The member that the player has just clicked or has chosen with a key. Null if nobody.
    core::CreaturePtr clicked_member(Ui& ui);
    /// The same for the right button.
    core::CreaturePtr target_member(Ui& ui) const;

    /// The portrait at this point and the bar of health on the right of it.
    static void draw_member(Ui& ui, const core::Creature& creature, float x, float y);

    /// Something that is dropped here is for a member of the party.
    bool has_place(SDL_FPoint point) const;
    /// Whose portrait is under this point. The space between portraits belongs to the left one.
    core::CreaturePtr member_at(SDL_FPoint point) const;

private:
    static constexpr float place_width = 122;
    static constexpr std::size_t places = 5;

    static float place_left(std::size_t place) {
        return left + static_cast<float>(place) * place_width;
    }
    static SDL_FRect place_area(std::size_t place) {
        return {place_left(place) + 32, top, 90, height};
    }
    void keep_active_in_view();
    core::CreaturePtr member_by_key(const Ui& ui) const;

    const core::Game& game_;
    std::size_t first_ = 0;          // the party can be larger than five places
    std::vector<SDL_FRect> beside_;  // the places of all members beside a window
};

}  // namespace ors::app
