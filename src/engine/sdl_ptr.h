// Owning pointers to SDL objects.
#pragma once

#include <SDL3/SDL.h>

#include <memory>

namespace ors::engine {

struct SdlDeleter {
    void operator()(SDL_Window* window) const { SDL_DestroyWindow(window); }
    void operator()(SDL_Renderer* renderer) const { SDL_DestroyRenderer(renderer); }
    void operator()(SDL_Surface* surface) const { SDL_DestroySurface(surface); }
    void operator()(SDL_Texture* texture) const { SDL_DestroyTexture(texture); }
    void operator()(SDL_Gamepad* gamepad) const { SDL_CloseGamepad(gamepad); }
};

template <class T>
using SdlPtr = std::unique_ptr<T, SdlDeleter>;

}  // namespace ors::engine
