#include "app/catalogue.h"

#include <utility>

#include "core/game/saves.h"

namespace ors::app {

Catalogue::Catalogue(core::GameFiles game, const core::PlayerFiles& own) : own_(own) {
    open(std::move(game));
}

void Catalogue::open(core::GameFiles game) {
    game_ = std::move(game);
    worlds_ = core::load_worlds(game_);
    tomes_of_game_ = core::list_tomes(game_);
    look_around();
}

void Catalogue::look_around() {
    files_ = game_;
    core::add_own_tomes(files_, own_);
    tomes_ = tomes_of_game_;
    for (const core::World& world : worlds_) {
        for (core::TomeFile& file : core::list_own_tomes(own_, world.folder)) {
            // The player may have put a tome where the game has the same one.
            std::erase_if(tomes_, [&](const core::TomeFile& other) {
                return core::is_same_tome(file, other);
            });
            tomes_.push_back(std::move(file));
        }
    }
    core::sort_tomes(tomes_);
}

}  // namespace ors::app
