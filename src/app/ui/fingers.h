// Fingers on the screen. One of them works like the left button of a mouse, two move the view
// and bring it closer.
#pragma once

#include <vector>

#include "app/ui/input.h"
#include "engine/view.h"

namespace ors::app {

class Fingers {
public:
    Fingers(engine::View& view, InputQueue& input) : view_(view), input_(input) {}

    void add(const SDL_TouchFingerEvent& event);
    /// Something else is on the screen now, so nobody will tell when they go up.
    void forget();

private:
    struct Finger {
        SDL_FingerID id;
        SDL_FPoint at;  // in pixels of the window
    };
    struct Tap {
        SDL_FPoint at;
        Uint64 time;
    };
    void touch(const Finger& finger);
    void move(SDL_FingerID id, SDL_FPoint to);
    void lift(SDL_FingerID id, Uint64 time);

    engine::View& view_;
    InputQueue& input_;
    std::vector<Finger> fingers_;
    bool points_ = false;  // there is only one finger, and there was no other one
    Tap last_tap_{outside, 0};
};

}  // namespace ors::app
