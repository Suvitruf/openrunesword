// The items of the main menu are painted in English. For other languages the words are erased, and
// new ones are written in the same place.
#pragma once

#include <SDL3/SDL.h>

#include "engine/picture.h"

namespace ors::app {

struct BlankMenu {
    engine::Picture picture;
    // How the words were painted
    SDL_Color colour{};
    SDL_Color lit_colour{};
};

/// Takes the same picture twice: as it is, and with lit words. That shows where the words are.
BlankMenu erase_words(const engine::Picture& picture, const engine::Picture& lit);

}  // namespace ors::app
