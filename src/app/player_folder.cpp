#include "app/player_folder.h"

#include <SDL3/SDL.h>

#include <algorithm>
#include <utility>

#include "core/log.h"
#include "engine/storage.h"

namespace ors::app {

std::vector<std::string> PlayerFolder::list(std::string_view folder) const {
    const std::string path = path_of(folder);
    std::vector<std::string> names = engine::list_files(path);
    std::erase_if(names, [&](const std::string& name) {
        SDL_PathInfo info;
        return !SDL_GetPathInfo((path + "/" + name).c_str(), &info) ||
               info.type != SDL_PATHTYPE_FILE;
    });
    std::sort(names.begin(), names.end());
    return names;
}

std::optional<std::string> PlayerFolder::read(std::string_view name) const {
    return engine::read_file(path_of(name));
}

bool PlayerFolder::write(std::string_view name, std::string_view bytes) {
    if (engine::write_file(path_of(name), bytes)) {
        return true;
    }
    core::log_error("Cannot write {}: {}", name, SDL_GetError());
    return false;
}

bool PlayerFolder::remove(std::string_view name) {
    if (!engine::remove_file(path_of(name))) {
        core::log_error("Cannot remove {}: {}", name, SDL_GetError());
        return false;
    }
    // A folder without files goes too, the system refuses to remove any other.
    for (auto slash = name.rfind('/'); slash != std::string_view::npos; slash = name.rfind('/')) {
        name = name.substr(0, slash);
        if (!engine::remove_file(path_of(name))) {
            break;
        }
    }
    return true;
}

std::shared_ptr<void> PlayerFolder::hold(std::string_view name) {
    std::shared_ptr<void> hold = engine::hold_file(path_of(name));
    if (!hold) {
        return nullptr;
    }
    // Nobody needs the file itself, but it has to be let go before it can be removed.
    const auto let_go = [folder = *this, file = std::string(name),
                         hold](void* /*nothing*/) mutable {
        hold.reset();
        folder.remove(file);
    };
    return {hold.get(), let_go};
}

std::string player_folder(const Options& options) {
    if (options.player_folder.empty()) {
        return engine::player_folder();
    }
    return options.player_folder + (options.player_folder.ends_with('/') ? "" : "/");
}

std::unique_ptr<core::PlayerFiles> open_player_files(const Options& options) {
    std::unique_ptr<core::PlayerFiles> files;
    if (options.plays_by_itself() && options.player_folder.empty()) {
        files = std::make_unique<core::FilesInMemory>();
    } else {
        files = std::make_unique<PlayerFolder>(player_folder(options));
    }
    return options.trial ? std::make_unique<core::TrialFiles>(std::move(files)) : std::move(files);
}

}  // namespace ors::app
