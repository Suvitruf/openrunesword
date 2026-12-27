// What the game runs on.
#pragma once

#include <SDL3/SDL_hints.h>
#include <SDL3/SDL_platform_defines.h>

namespace ors::engine {

/// A phone or a tablet: fingers instead of a mouse, and one program has the whole display.
#if defined(SDL_PLATFORM_ANDROID) || defined(SDL_PLATFORM_IOS)
inline constexpr bool is_phone = true;
#else
inline constexpr bool is_phone = false;
#endif

/// There is no desktop with other windows around the game. It is so in the game mode of Steam too,
/// for example on a Steam Deck: Steam sets this variable there.
inline bool has_whole_display() { return is_phone || SDL_GetHintBoolean("SteamGamepadUI", false); }

}  // namespace ors::engine
