// The map with everything that stands on it.
#pragma once

#include <optional>

#include "app/map/geometry.h"
#include "app/ui/ui.h"
#include "core/game/game.h"

namespace ors::app {

class MapView {
public:
    static constexpr SDL_FRect area{32, 16, 736, 452};  // on the screen

    void draw(Ui& ui, const core::Game& game);

    /// The cell under a point of the screen.
    core::Point cell_under(SDL_FPoint point) const;

    /// Shifts the view by half of a cell's diagonal. It never goes too far from the party.
    /// 2004:Dt_Main.frm:12909
    void scroll(core::Game& game, int right, int down);
    /// The map goes after a finger: how far it has slid, nothing if it does not slide any more.
    void drag(core::Game& game, const std::optional<SDL_FPoint>& way);

    /// Moves the view after the party, so that it does not come too close to the border. The
    /// original did not do this, the player had to scroll the map all the time.
    /// On another map the party is in the middle.
    void follow(core::Game& game);

private:
    void draw_cell(Ui& ui, const core::Game& game, const TilePicture& tiles, core::Point cell);
    void draw_objects(Ui& ui, const core::Game& game, core::Point cell);
    void draw_exit_signs(Ui& ui, const core::Map& map, core::Point cell);
    void load_shadows(Ui& ui);

    const core::Map* followed_map_ = nullptr;
    const core::Map* drawn_map_ = nullptr;
    SDL_FPoint corner_{};  // of the area, on the picture of the world

    // The rules know the place of the view only in halves of a cell. A finger leaves it between
    // them, and it stays there until something else moves it.
    core::Point place_{};
    SDL_FPoint rest_{};
    std::optional<SDL_FPoint> drag_start_;

    std::string skin_;
    engine::Texture unknown_;  // a black floor
    engine::Texture dim_;      // for cells on the border of what is known
};

}  // namespace ors::app
