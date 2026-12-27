#include "core/files.h"

#include <algorithm>
#include <array>
#include <set>
#include <utility>

#include "core/text.h"

namespace ors::core {
namespace {

/// Lower case, "/" between folders, no slash at the end.
std::string normal(std::string_view name) {
    std::string result = to_lower(name);
    std::replace(result.begin(), result.end(), '\\', '/');
    while (result.ends_with('/')) {
        result.pop_back();
    }
    return result;
}

std::string join(std::string_view folder, std::string_view name) {
    std::string result(folder);
    if (!result.empty()) {
        result += '/';
    }
    return result.append(name);
}

std::vector<std::string> values(const std::map<std::string, std::string>& names) {
    std::vector<std::string> result;
    result.reserve(names.size());
    for (const auto& [key, name] : names) {
        result.push_back(name);
    }
    return result;
}

using Folders = std::vector<std::string>;

Folders common_folders(Asset kind) {
    switch (kind) {
        case Asset::Creature: return {"Data/Graphics/Creatures"};
        case Asset::Item: return {"Data/Graphics/Items"};
        case Asset::Tiles: return {"Data/Graphics/Tiles"};
        case Asset::Wallpaper: return {"Data/Graphics/Wallpapers"};
        case Asset::Effect:
            return {"Data/Graphics/Effects", "Data/Graphics/Creatures", "Data/Graphics/Tiles"};
        case Asset::CutScene: return {};
        case Asset::Sound: return {"Data/Sounds"};
        case Asset::Music: return {"Data/Music", "Data/Music/Combat", "Data/Music/Adventure"};
        case Asset::Video: return {"Data/Video"};
    }
    return {};
}

/// The common folders of 2.6.x that the release of 2004 does not have.
/// Dt_Main.frm:1139, 15055. The cut scenes are not where the original looks for them.
Folders more_common_folders(Asset kind) {
    switch (kind) {
        case Asset::Creature: return {"Data/Graphics/Portraits"};
        case Asset::CutScene: return {"Data/Cutscenes", "Data/Graphics/Cutscenes"};
        default: return {};
    }
}

/// 2.6.x looks also where pictures of another kind are. Dt_Main.frm:14794, 14939. The Land Beyond
/// shows creatures as cut scenes whose pictures its folder does not have any more.
Folders folders_of_other_kinds(Asset kind) {
    switch (kind) {
        case Asset::Creature: return {"Data/Graphics/Items"};
        case Asset::Item:
        case Asset::CutScene: return {"Data/Graphics/Creatures"};
        default: return {};
    }
}

/// Folders inside of a tome or of a world of 2.6.x, after that folder itself.
/// Dt_Main.frm:4989, 13589, 14653, 14784, 15045, modIOFunc.bas:42
Folders inner_folders(Asset kind) {
    switch (kind) {
        case Asset::Creature: return {"Creatures", "Portraits"};
        case Asset::Item: return {"Items"};
        case Asset::Tiles: return {"Tiles"};
        case Asset::Wallpaper: return {"Wallpapers"};
        case Asset::Effect: return {"Effects", "Creatures", "Tiles"};
        case Asset::Music: return {"Combat", "Adventure"};
        default: return {};
    }
}

Folders places_of_2004(Asset kind, std::string_view tome_folder) {
    Folders places = common_folders(kind);
    const bool common_first = kind == Asset::Sound || kind == Asset::Music || kind == Asset::Video;
    places.insert(common_first ? places.end() : places.begin(), std::string(tome_folder));
    return places;
}

Folders places_of_community(Asset kind, std::string_view tome_folder) {
    Folders own;
    for (const std::string& folder :
         {std::string(tome_folder), folder_of_world("Roster", tome_folder)}) {
        own.push_back(folder);
        for (const std::string& inner : inner_folders(kind)) {
            own.push_back(join(folder, inner));
        }
    }
    Folders places;
    for (const Folders& folders :
         {common_folders(kind), more_common_folders(kind), folders_of_other_kinds(kind)}) {
        for (const std::string& folder : folders) {
            places.push_back(join(community_folder, folder));
        }
    }
    const bool common_first = kind == Asset::Sound || kind == Asset::Video;
    places.insert(common_first ? places.end() : places.begin(), own.begin(), own.end());
    // 2.6.x lacks a few pictures of the first release.
    const Folders old = common_folders(kind);
    places.insert(places.end(), old.begin(), old.end());
    return places;
}

}  // namespace

std::string_view folder_of(std::string_view name) {
    const auto slash = name.rfind('/');
    return slash == std::string_view::npos ? std::string_view{} : name.substr(0, slash);
}

std::string_view name_of(std::string_view name) {
    const auto slash = name.rfind('/');
    return slash == std::string_view::npos ? name : name.substr(slash + 1);
}

bool is_community(std::string_view name) {
    return equal_ignoring_case(name.substr(0, name.find('/')), community_folder);
}

std::string folder_of_world(std::string_view kind, std::string_view tome_folder) {
    if (!is_community(tome_folder)) {
        return std::string(kind);
    }
    std::string_view rest = tome_folder;
    const auto next = [&rest] {
        const std::string_view folder = rest.substr(0, rest.find('/'));
        rest.remove_prefix(std::min(folder.size() + 1, rest.size()));
        return folder;
    };
    next();
    const bool is_library = equal_ignoring_case(next(), "Library");
    if (is_library && !equal_ignoring_case(next(), "Worlds")) {
        rest = {};
    }
    return join(join(community_folder, kind), next());
}

void GameFiles::add(const std::vector<std::string>& names, ReadFile read) {
    readers_.push_back(std::move(read));
    for (const std::string& name : names) {
        files_.insert_or_assign(normal(name), File{name, readers_.size() - 1});
        folders_[normal(folder_of(name))].files.insert_or_assign(to_lower(name_of(name)),
                                                                 name_of(name));
        for (std::string_view child = folder_of(name); !child.empty(); child = folder_of(child)) {
            folders_[normal(folder_of(child))].folders.emplace(to_lower(name_of(child)),
                                                               name_of(child));
        }
    }
    // A list of a disk may contain folders among files.
    for (const auto& [name, folder] : folders_) {
        if (files_.erase(name) > 0) {
            folders_.at(normal(folder_of(name))).files.erase(std::string(name_of(name)));
        }
    }
}

const GameFiles::Folder* GameFiles::folder(std::string_view name) const {
    const auto found = folders_.find(normal(name));
    return found == folders_.end() ? nullptr : &found->second;
}

std::string GameFiles::find(std::string_view name) const {
    const auto found = files_.find(normal(name));
    return found == files_.end() ? std::string{} : found->second.name;
}

std::string GameFiles::find(std::string_view folder, std::string_view name) const {
    return name.empty() ? std::string{} : find(join(folder, name));
}

std::optional<std::string> GameFiles::read(std::string_view name) const {
    const auto found = files_.find(normal(name));
    return found == files_.end() ? std::nullopt
                                 : readers_[found->second.reader](found->second.name);
}

std::vector<std::string> GameFiles::files_in(std::string_view name) const {
    const Folder* found = folder(name);
    return found ? values(found->files) : std::vector<std::string>{};
}

std::vector<std::string> GameFiles::folders_in(std::string_view name) const {
    const Folder* found = folder(name);
    return found ? values(found->folders) : std::vector<std::string>{};
}

std::string find_asset(const GameFiles& files, Asset kind, std::string_view tome_folder,
                       std::string_view name) {
    std::vector<std::string> names = names_of_asset(kind, name);
    const auto look_in = [&](const Folders& places) {
        for (const std::string& file : names) {
            for (const std::string& folder : places) {
                if (std::string found = files.find(folder, file); !found.empty()) {
                    return found;
                }
            }
        }
        return std::string{};
    };
    if (!is_community(tome_folder)) {
        return look_in(places_of_2004(kind, tome_folder));
    }
    const Folders places = places_of_community(kind, tome_folder);
    std::string found = look_in(places);
    if (found.empty()) {
        // Worlds and tomes write "Male_t4.bmp", but the file in 2.6.1 is "Male t4.bmp".
        for (std::string& file : names) {
            std::replace(file.begin(), file.end(), '_', ' ');
        }
        found = look_in(places);
    }
    return found;
}

std::vector<std::string> names_of_asset(Asset kind, std::string_view name) {
    std::string file(trim(name));
    if (file.empty()) {
        return {};
    }
    std::vector<std::string> names;
    if (kind == Asset::Sound && !is_readable(kind, file)) {
        file += ".wav";  // 2004:Dt.bas:184
    } else if ((kind == Asset::Music || kind == Asset::Video) && !is_readable(kind, file)) {
        for (const std::string_view ending : endings_of(kind)) {
            names.push_back(file.substr(0, file.rfind('.')).append(ending));
        }
    }
    names.push_back(std::move(file));
    return names;
}

std::span<const std::string_view> endings_of(Asset kind) {
    using namespace std::string_view_literals;
    static constexpr std::array sounds{".wav"sv};
    static constexpr std::array music{".mp3"sv, ".ogg"sv, ".wav"sv};
    static constexpr std::array films{".mpg"sv};
    static constexpr std::array scenes{".bmp"sv, ".jpg"sv, ".gif"sv};
    static constexpr std::array pictures{".bmp"sv};
    switch (kind) {
        case Asset::Sound: return sounds;
        case Asset::Music: return music;
        case Asset::Video: return films;
        case Asset::CutScene: return scenes;
        default: return pictures;
    }
}

bool is_readable(Asset kind, std::string_view name) {
    const std::string lower = to_lower(name);
    return std::ranges::any_of(endings_of(kind),
                               [&](std::string_view ending) { return lower.ends_with(ending); });
}

std::vector<std::string> list_assets(const GameFiles& files, Asset kind,
                                     std::string_view tome_folder) {
    const Folders places = is_community(tome_folder) ? places_of_community(kind, tome_folder)
                                                     : places_of_2004(kind, tome_folder);
    const Folders others = folders_of_other_kinds(kind);
    std::vector<std::string> own;
    std::vector<std::string> common;
    std::set<std::string> known;  // the first one hides others with the same name
    for (const std::string& folder : places) {
        if (std::any_of(others.begin(), others.end(), [&](const std::string& other) {
                return folder == join(community_folder, other);
            })) {
            continue;  // too many wrong ones
        }
        std::vector<std::string>& names = folder.starts_with(tome_folder) ? own : common;
        for (const std::string& name : files.files_in(folder)) {
            if (is_readable(kind, name) && known.insert(to_lower(name)).second) {
                names.push_back(name);
            }
        }
    }
    std::sort(common.begin(), common.end(),
              [](const std::string& a, const std::string& b) { return to_lower(a) < to_lower(b); });
    own.insert(own.end(), common.begin(), common.end());
    return own;
}

}  // namespace ors::core
