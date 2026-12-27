// The program without a screen: a tome that is being played, from the start to the end.
#pragma once

#include <algorithm>
#include <cstdint>
#include <memory>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include "core/game/gathering.h"
#include "core/game/roster.h"
#include "core/game/tomes.h"
#include "core/game/travel.h"
#include "core/player_files.h"
#include "core/world.h"
#include "test_host.h"

namespace ors::tests {

inline const core::GameFiles& files_of_2004() {
    static const core::GameFiles files = original_files();
    return files;
}

/// The files that a tome or a world in this folder needs.
inline const core::GameFiles& files_for(std::string_view folder) {
    return core::is_community(folder) ? files_of_both() : files_of_2004();
}

/// "Roster" is the world of 2004, "Community/Roster/Supers" is one of 2.6.x.
inline core::World world_in(const std::string& folder) {
    const std::vector<core::World> worlds = core::load_worlds(files_for(folder));
    const core::World* const world = core::find_world(worlds, folder);
    REQUIRE(world != nullptr);
    return *world;
}

/// A new copy every time.
inline core::TomeFile original_tome(const std::string& name) {
    static const std::vector<core::TomeFile> tomes = core::list_tomes(files_of_2004());
    const auto found = std::find_if(tomes.begin(), tomes.end(), [&](const core::TomeFile& file) {
        return file.tome->name == name;
    });
    REQUIRE(found != tomes.end());
    return {found->folder, found->file, std::make_shared<core::Tome>(*found->tome)};
}
/// The same for a tome of 2.6.x. It has a folder like "Community/Tomes/Eternia/The Hunt".
inline core::TomeFile community_tome(const std::string& folder) {
    static const std::vector<core::TomeFile> tomes = core::list_tomes(files_of_both());
    const auto found = std::find_if(tomes.begin(), tomes.end(), [&](const core::TomeFile& file) {
        return file.folder == folder;
    });
    REQUIRE(found != tomes.end());
    return {found->folder, found->file, std::make_shared<core::Tome>(*found->tome)};
}

struct Session {
    TestHost host;
    core::Game game;

    Session(core::PlayerFiles& player_files, core::TomeFile file, std::uint32_t seed = 1,
            const core::GameFiles& files = files_of_2004())
        : game(files, host, seed) {
        host.answer = core::Button::Done;
        game.player_files = &player_files;
        if (core::is_community(file.folder)) {
            game.rules = core::rules_for(core::load_worlds(files), file.folder);
        }
        game.tome = std::move(*file.tome);
        game.tome_folder = std::move(file.folder);
        game.tome_file = std::move(file.file);
    }

    void add_ready_party() {
        const std::vector<core::World> worlds = core::load_worlds(game.files);
        const core::World* const world = core::find_world(worlds, game.tome_folder);
        REQUIRE(world != nullptr);
        core::Roster roster(*game.player_files, core::folder_of_world("Roster", game.tome_folder));
        core::Gathering gathering(game.tome, roster);
        core::vb::Random random(1);
        while (gathering.add_ready(*world, random)) {
        }
    }

    /// Until the party stops for any reason.
    void walk_to(core::Point cell) {
        core::go_to_cell(game, cell);
        for (int i = 0; i < 500 && game.walk.moving && !game.in_combat(); ++i) {
            run(core::take_step(game));
        }
    }
};

}  // namespace ors::tests
