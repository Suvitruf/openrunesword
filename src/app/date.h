// The time outside of the game, for the list of saved games.
#pragma once

#include <cstdint>
#include <string>

#include "app/texts.h"

namespace ors::app {

/// Seconds since 1970.
std::int64_t now();

/// "Thu Dec 24 2026 15:04", as the clock of the player shows it.
std::string date_text(const Texts& texts, std::int64_t seconds);

}  // namespace ors::app
