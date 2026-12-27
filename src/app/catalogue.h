// All that can be played: the worlds and tomes of the game, those of 2.6.x and the tomes of the
// player.
#pragma once

#include <vector>

#include "core/files.h"
#include "core/game/tomes.h"
#include "core/player_files.h"
#include "core/world.h"

namespace ors::app {

class Catalogue {
public:
    /// `own` must stay there as long as the catalogue.
    Catalogue(core::GameFiles game, const core::PlayerFiles& own);

    /// The player has connected an installed 2.6.x, another one or none.
    void open(core::GameFiles game);
    /// Tomes of the player come and go: the editor of tomes may be open at the same time.
    void look_around();

    // These objects stay where they are, only what is inside changes.

    const core::GameFiles& files() const { return files_; }
    const std::vector<core::World>& worlds() const { return worlds_; }
    /// Sorted by name.
    const std::vector<core::TomeFile>& tomes() const { return tomes_; }

private:
    const core::PlayerFiles& own_;
    core::GameFiles game_;
    core::GameFiles files_;
    std::vector<core::World> worlds_;
    std::vector<core::TomeFile> tomes_of_game_;
    std::vector<core::TomeFile> tomes_;
};

}  // namespace ors::app
