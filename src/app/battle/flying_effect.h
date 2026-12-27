// Fire, an arrow or a flash over the field of a battle.
#pragma once

#include "app/ui/ui.h"
#include "core/game/host.h"

namespace ors::app {

class FlyingEffect {
public:
    /// Middles of the picture at the beginning and at the end.
    struct Path {
        SDL_FPoint from;
        SDL_FPoint to;
        bool to_the_left = false;  // the picture is mirrored
    };

    /// The film has all frames in a row. The larger the pace, the longer it takes.
    FlyingEffect(const engine::Texture& film, const core::Effect& effect, const Path& path,
                 double pace);

    bool is_over() const { return seconds_ >= duration_; }
    void draw(Ui& ui);

private:
    /// `way` goes from 0 to 1.
    void draw_frame(Ui& ui, int frame, double way) const;

    const engine::Texture& film_;
    core::Effect::Style style_;
    int frames_;
    float width_;  // of a frame
    Path path_;
    int prints_ = 0;  // in the trail
    double duration_ = 0;
    double seconds_ = 0;
};

}  // namespace ors::app
