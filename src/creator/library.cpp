#include "creator/library.h"

#include <algorithm>
#include <array>
#include <map>
#include <memory>
#include <optional>
#include <tuple>
#include <utility>

#include "core/game/corrections.h"
#include "core/log.h"
#include "core/model/file_format.h"
#include "core/text.h"

namespace ors::creator {
namespace {

using Shelf = LibraryFile::Shelf;

constexpr std::string_view library_folder = "Library";
constexpr std::string_view own_files = "Own";  // no release has such a folder

std::string join(std::string_view folder, std::string_view name) {
    std::string result(folder);
    if (!folder.empty() && !name.empty()) {
        result += '/';
    }
    return result.append(name);
}

std::string root_of(Shelf shelf) {
    const std::string_view above = shelf == Shelf::Own         ? own_files
                                   : shelf == Shelf::Community ? core::community_folder
                                                               : std::string_view{};
    return join(above, library_folder);
}

constexpr std::array<std::pair<Kind, std::string_view>, 9> extensions{{
    {Kind::Tome, ".tom"},
    {Kind::Area, ".rsa"},
    {Kind::Map, ".rsm"},
    {Kind::Theme, ".rsr"},
    {Kind::Encounter, ".rse"},
    {Kind::Creature, ".rsc"},
    {Kind::Item, ".rsi"},
    {Kind::Trigger, ".rst"},
    {Kind::Conversation, ".rsq"},
}};

/// Files of a folder and of all folders inside.
void look_in(const core::GameFiles& files, Shelf shelf, const std::string& folder,
             std::vector<LibraryFile>& found) {
    const std::string place = join(root_of(shelf), folder);
    for (const std::string& name : files.files_in(place)) {
        const std::string lower = core::to_lower(name);
        for (const auto& [kind, extension] : extensions) {
            if (lower.ends_with(extension)) {
                found.push_back({shelf, folder, name, kind});
            }
        }
    }
    for (const std::string& inner : files.folders_in(place)) {
        look_in(files, shelf, join(folder, inner), found);
    }
}

/// The number that its entry points have for it: that of its former tome.
int number_of(const core::Plot& plot) {
    std::map<int, int> links;
    for (const auto& map : plot.maps) {
        for (const auto& entry : map->entry_points) {
            if (entry->area_index > 0 && plot.maps.find(entry->map_index)) {
                ++links[entry->area_index];
            }
        }
    }
    const auto most = std::ranges::max_element(links, {}, &std::pair<const int, int>::second);
    return most == links.end() ? 1 : most->first;
}

}  // namespace

std::string_view LibraryFile::title() const {
    return std::string_view(name).substr(0, name.rfind('.'));
}

std::string LibraryFile::place() const { return join(root_of(shelf), folder); }

std::string_view extension_of(Kind kind) {
    const auto found =
        std::ranges::find(extensions, kind, &std::pair<Kind, std::string_view>::first);
    return found == extensions.end() ? std::string_view{} : found->second;
}

void add_own_library(core::GameFiles& files, const core::PlayerFiles& own) {
    std::vector<std::string> names;
    for (const std::string& name : own.list(library_folder)) {
        names.push_back(join(root_of(Shelf::Own), name));
    }
    files.add(names, [&own](const std::string& name) {
        return own.read(std::string_view(name).substr(own_files.size() + 1));
    });
}

std::vector<LibraryFile> list_library(const core::GameFiles& files) {
    std::vector<LibraryFile> found;
    for (const Shelf shelf : {Shelf::Own, Shelf::Game, Shelf::Community}) {
        look_in(files, shelf, {}, found);
    }
    std::ranges::stable_sort(found, {}, [](const LibraryFile& file) {
        return std::tuple(file.shelf, core::to_lower(file.folder), core::to_lower(file.name));
    });
    return found;
}

Object read_library(const core::GameFiles& files, const LibraryFile& file) {
    const std::string name = file.path();
    const auto bytes = files.read(name);
    const bool is_of_game = file.shelf != LibraryFile::Shelf::Own;
    switch (file.kind) {
        case Kind::Tome: return core::open_file<core::Tome>(name, bytes);
        case Kind::Area:
            if (auto plot = core::open_file<core::Plot>(name, bytes)) {
                auto area = std::make_shared<core::Area>();
                area->name = file.title();
                area->index = number_of(*plot);
                if (is_of_game) {
                    core::correct_mistakes(*plot, {});
                }
                area->plot = std::move(plot);
                return area;
            }
            return {};
        case Kind::Map: {
            auto map = core::open_file<core::Map>(name, bytes);
            if (map && is_of_game) {
                core::correct_mistakes(*map);
            }
            return map;
        }
        case Kind::Theme: return core::open_file<core::Theme>(name, bytes);
        case Kind::Encounter: return core::open_file<core::Encounter>(name, bytes);
        case Kind::Creature: return core::open_file<core::Creature>(name, bytes);
        case Kind::Item: return core::open_file<core::Item>(name, bytes);
        case Kind::Trigger: return core::open_file<core::Trigger>(name, bytes);
        case Kind::Conversation: return core::open_file<core::Conversation>(name, bytes);
        default: return {};
    }
}

std::string own_path(const LibraryFile& file) {
    return join(join(library_folder, file.folder), file.name);
}

bool write_library(core::PlayerFiles& own, const LibraryFile& file, const Object& object) {
    std::optional<std::string> bytes;
    const auto take = [&bytes](const auto& part) {
        if (part) {
            bytes = core::to_bytes(*part);
        }
    };
    take(object.as<core::Map>());
    take(object.as<core::Theme>());
    take(object.as<core::Encounter>());
    take(object.as<core::Creature>());
    take(object.as<core::Item>());
    take(object.as<core::Trigger>());
    take(object.as<core::Conversation>());
    if (const auto area = object.as<core::Area>()) {
        take(area->plot);
    }
    const std::string name = own_path(file);
    if (!bytes || !own.write(name, *bytes)) {
        core::log_error("Cannot write {}", name);
        return false;
    }
    return true;
}

std::string folder_name_for(std::string_view text) {
    std::string result;
    while (!text.empty()) {
        const std::string_view part = text.substr(0, text.find_first_of("/\\"));
        text.remove_prefix(std::min(part.size() + 1, text.size()));
        const std::string name =
            core::trim(part).empty() ? std::string() : core::file_name_for(core::trim(part));
        if (!name.empty()) {
            result += (result.empty() ? "" : "/") + name;
        }
    }
    return result;
}

}  // namespace ors::creator
