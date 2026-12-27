#include "app/game_folder.h"

#include <SDL3/SDL.h>

#include <algorithm>
#include <utility>
#include <vector>

#include "core/log.h"
#include "core/text.h"
#include "engine/storage.h"

namespace ors::app {
namespace {

/// Empty if this is not a game. It may be a whole disk with a million of other files.
core::GameFiles open(const std::string& folder) {
    const std::vector<std::string> names = engine::list_folder(folder);
    if (std::none_of(names.begin(), names.end(), [](const std::string& name) {
            return core::equal_ignoring_case(name, "Roster");
        })) {
        return {};
    }
    return {engine::list_files(folder),
            [folder](const std::string& name) { return engine::read_file(folder + "/" + name); }};
}

bool is_game(const core::GameFiles& files) {
    return !files.files_in("Data/Interface/WoodWeave").empty();
}

/// Only 2.6.x has a folder with settings for every world.
bool is_community_game(const core::GameFiles& files) {
    const std::vector<std::string> worlds = files.folders_in("Roster");
    return std::any_of(worlds.begin(), worlds.end(), [&](const std::string& world) {
        return !files.find("Roster/" + world, world + ".ini").empty();
    });
}

/// The chosen folder, or the first one of the usual places that has the right files.
std::string find_folder(const std::string& chosen, const char* variable, const char* beside_program,
                        const char* last, bool (*is_right)(const core::GameFiles&)) {
    std::vector<std::string> places;
    if (!chosen.empty()) {
        places.push_back(chosen);
    } else {
        if (const char* folder = SDL_getenv(variable)) {
            places.emplace_back(folder);
        }
        places.push_back(engine::program_folder() + beside_program);
        if (last != nullptr) {
            places.emplace_back(last);
        }
    }
    const auto found = std::find_if(places.begin(), places.end(), [&](const std::string& place) {
        return is_right(open(place));
    });
    return found == places.end() ? std::string{} : *found;
}

/// Nobody plays the films of The Hunt any more, so the port has copies of them.
core::GameFiles our_films() {
    std::vector<std::string> names;
    for (const std::string& name : engine::list_assets("video")) {
        names.push_back("Data/Video/" + name);
    }
    return {names, [](const std::string& name) {
                return engine::read_asset("video/" + std::string(core::name_of(name)));
            }};
}

/// Files of the second folder get names with "Community/" in front of them.
void add_community(core::GameFiles& files, const std::string& folder) {
    const std::string prefix = std::string(core::community_folder) + "/";
    std::vector<std::string> names = engine::list_files(folder);
    for (std::string& name : names) {
        name.insert(0, prefix);
    }
    files.add(names, [folder, size = prefix.size()](const std::string& name) {
        return engine::read_file(folder + "/" + name.substr(size));
    });
}

}  // namespace

core::GameFiles open_game_folder(const std::string& folder, const std::string& community) {
#ifdef ORS_DEVELOPER_DATA
    const char* const last = ORS_DEVELOPER_DATA;  // the sources of the port are on this computer
#else
    const char* const last = nullptr;
#endif
    const std::string game = find_folder(folder, "ORS_DATA", "data", last, is_game);
    if (game.empty()) {
        return {};
    }
    core::log_debug("Game files: {}", game);
    core::GameFiles files = our_films();
    files.add(engine::list_files(game),
              [game](const std::string& name) { return engine::read_file(game + "/" + name); });
    // Keep the same sound names in scripts and skins, even with a full copy of the old game.
    auto replacements = engine::list_assets("Data");
    for (std::string& name : replacements) {
        name.insert(0, "Data/");
    }
    files.add(replacements, engine::read_asset);
    const std::string more =
        find_folder(community, "ORS_COMMUNITY", "community", nullptr, is_community_game);
    if (!more.empty()) {
        core::log_debug("Files of 2.6: {}", more);
        add_community(files, more);
    } else if (!community.empty()) {
        core::log_warning("There is no RuneSword 2.6 in {}", community);
    }
    return files;
}

bool has_community_game(const std::string& folder) { return is_community_game(open(folder)); }

}  // namespace ors::app
