// The field of a battle with everybody who fights.
#pragma once

#include <functional>
#include <optional>
#include <string_view>
#include <vector>

#include "app/battle/flying_effect.h"
#include "app/map/map_view.h"
#include "app/ui/ui.h"
#include "core/game/game.h"

namespace ors::app {

class FieldView {
public:
    static constexpr SDL_FRect area = MapView::area;  // on the screen

    /// What the player looks at.
    struct Marks {
        core::CreaturePtr target;        // red, if the active creature can strike it from here
        core::CreaturePtr teller;        // what has happened in its last turn is written above it
        std::vector<core::Point> steps;  // where the active creature would go
    };

    void draw(Ui& ui, const core::Game& game, const Marks& marks);

    /// Shows the effect, `is_playing` until it is over.
    void play(Ui& ui, const core::Effect& effect, double pace);
    /// The same with frames of a film instead of a creature. Without such a film nothing happens.
    void animate(Ui& ui, core::CreaturePtr creature, std::string_view film, int frames);
    bool is_playing() const { return (effect_ && !effect_->is_over()) || animation_; }

    static SDL_FRect cell_area(core::Point cell);
    /// The cell under a point of the screen, the nearest one if the point is outside.
    static core::Point cell_at(SDL_FPoint point);

    using Fits = std::function<bool(const core::CreaturePtr&)>;
    /// Who stands under a point of the screen. The one in front of all others counts.
    static core::CreaturePtr fighter_at(Ui& ui, const core::Battle& battle, SDL_FPoint point,
                                        const Fits& fits);

private:
    /// A creature that does not look like itself.
    struct Animation {
        core::CreaturePtr creature;
        const engine::Texture* film = nullptr;  // all frames in a row
        int frames = 1;
        double seconds = 0;  // since the first frame
    };

    static void draw_points(Ui& ui, const core::Creature& active);
    void draw_animation(Ui& ui) const;
    static void draw_lines(Ui& ui, const core::Fighter& fighter);

    std::optional<FlyingEffect> effect_;
    std::optional<Animation> animation_;
};

}  // namespace ors::app
