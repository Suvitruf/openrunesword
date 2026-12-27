// The known part of the map, four times smaller.
#pragma once

#include "app/ui/ui.h"
#include "core/game/game.h"

namespace ors::app::small_map {

inline constexpr float scale = 0.25F;

/// `centre` is a point on the picture of the whole world, see geometry.h.
void draw(Ui& ui, const core::Game& game, const SDL_FRect& area, SDL_FPoint centre);

}  // namespace ors::app::small_map
