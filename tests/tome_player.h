// Who plays whole tomes. The same tests are in two programs: in one of them the player has windows
// and a mouse, in the other one only the rules.
#pragma once

#include <algorithm>
#include <cstdint>
#include <memory>
#include <string>
#include <string_view>

#include "core/game/roster.h"
#include "player.h"

#ifdef ORS_HAS_WINDOWS
#include "finger_player.h"
#include "gamepad_player.h"
#include "mouse_player.h"
#else
#include "blind_player.h"
#endif

namespace ors::tests {

#ifdef ORS_HAS_WINDOWS
using TomePlayer = MousePlayer;

/// Begins this tome or makes a new one. With ORS_HANDS=fingers in the environment there is no
/// mouse, but a touch screen, and with ORS_HANDS=gamepad there is only a gamepad.
template <class Tome>
std::unique_ptr<TomePlayer> new_player(const Tome& tome, std::uint32_t seed = 1) {
    const char* const variable = SDL_getenv("ORS_HANDS");
    const std::string_view hands = variable != nullptr ? variable : "";
    if (hands == "fingers") {
        return std::make_unique<FingerPlayer>(tome, seed);
    }
    if (hands == "gamepad") {
        return std::make_unique<GamepadPlayer>(tome, seed);
    }
    return std::make_unique<MousePlayer>(tome, seed);
}
#else
using TomePlayer = BlindPlayer;

template <class Tome>
std::unique_ptr<TomePlayer> new_player(const Tome& tome, std::uint32_t seed = 1) {
    return std::make_unique<BlindPlayer>(tome, seed);
}
#endif

/// Somebody has come back from the tome with this thing.
inline bool has_brought(TomePlayer& player, const std::string& tome, const std::string& thing) {
    const core::Roster roster(player.files(), core::folder_of_world("Roster", tome));
    const auto characters = roster.characters();
    return std::any_of(characters.begin(), characters.end(), [&](const auto& character) {
        return !character->on_adventure() && find_in_bag(character->items, thing);
    });
}

}  // namespace ors::tests
