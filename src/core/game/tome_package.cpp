#include "core/game/tome_package.h"

#include <algorithm>
#include <memory>
#include <utility>
#include <vector>

#include "core/archive.h"
#include "core/game/saves.h"
#include "core/log.h"
#include "core/model/file_format.h"
#include "core/text.h"

namespace ors::core {
namespace {

constexpr std::string_view shelf_name = "Tomes";

std::string shelf_of(std::string_view world) {
    return std::string(community_folder).append("/").append(shelf_name).append("/").append(world);
}

/// Every folder and the name. No name can lead out of the folder of the player.
std::vector<std::string> split(std::string_view path) {
    std::vector<std::string> names;
    while (!path.empty()) {
        const std::string_view name = path.substr(0, path.find('/'));
        path.remove_prefix(std::min(name.size() + 1, path.size()));
        if (!name.empty()) {
            names.push_back(file_name_for(name));
        }
    }
    return names;
}

template <class Iterator>
std::string join(Iterator begin, Iterator end) {
    std::string path;
    for (; begin != end; ++begin) {
        path += (path.empty() ? "" : "/") + *begin;
    }
    return path;
}

auto find_folder(const std::vector<std::string>& names, std::string_view folder) {
    return std::ranges::find_if(
        names, [&](const std::string& name) { return equal_ignoring_case(name, folder); });
}

const ArchivedFile* find_tome(const std::vector<ArchivedFile>& archive) {
    const auto depth = [](const ArchivedFile& file) { return std::ranges::count(file.name, '/'); };
    const ArchivedFile* tome = nullptr;
    for (const ArchivedFile& file : archive) {
        if (to_lower(file.name).ends_with(".tom") && (!tome || depth(file) < depth(*tome)) &&
            from_bytes<Tome>(file.bytes).object) {
            tome = &file;
        }
    }
    return tome;
}

/// The maps of 2.6.x have a version, those of 2004 have none.
bool is_from_community(const std::vector<ArchivedFile>& archive) {
    return std::ranges::any_of(archive, [](const ArchivedFile& file) {
        const auto plot =
            to_lower(file.name).ends_with(".rsa") ? from_bytes<Plot>(file.bytes).object : nullptr;
        return plot &&
               std::ranges::any_of(plot->maps, [](const auto& map) { return map->version > 0; });
    });
}

}  // namespace

std::string write_package(const TomePackage& package) {
    std::string_view folder = package.folder;
    if (is_community(folder)) {
        folder.remove_prefix(community_folder.size() + 1);
    }
    std::vector<ArchivedFile> archive;
    for (const auto& [name, bytes] : package.files) {
        archive.push_back({std::string(folder) + "/" + name, bytes});
    }
    return write_archive(archive);
}

std::optional<TomePackage> read_package(std::string_view bytes, const GameFiles& files) {
    auto archive = read_archive(bytes);
    const ArchivedFile* const tome = archive ? find_tome(*archive) : nullptr;
    if (!tome) {
        return std::nullopt;
    }
    const std::vector<std::string> folders = split(folder_of(tome->name));
    const auto shelf = find_folder(folders, shelf_name);
    TomePackage package{.file = file_name_for(name_of(tome->name))};
    // Between the shelf and the folder of the tome there is its world, if it has one.
    package.folder = folders.end() - shelf > 2     ? shelf_of(*(shelf + 1))
                     : is_from_community(*archive) ? shelf_of("Eternia")
                                                   : std::string(shelf_name);
    const bool has_folder = !folders.empty() && folders.end() - shelf != 1;
    package.folder +=
        "/" + (has_folder ? folders.back() : package.file.substr(0, package.file.rfind('.')));

    for (ArchivedFile& file : *archive) {
        const std::vector<std::string> names = split(file.name);
        const auto data = find_folder(names, "Data");
        if (data != names.end()) {
            // The game may have this file already.
            const std::string common = join(data, names.end());
            const bool is_known =
                !files.find(common).empty() ||
                (is_community(package.folder) && !files.find(community_folder, common).empty());
            if (!is_known) {
                package.files.emplace(names.back(), std::move(file.bytes));
            }
        } else if (names.size() > folders.size() &&
                   std::equal(folders.begin(), folders.end(), names.begin())) {
            package.files.insert_or_assign(join(names.begin() + std::ssize(folders), names.end()),
                                           std::move(file.bytes));
        }
    }
    return package;
}

bool has_world(const GameFiles& files, std::string_view folder) {
    return !is_community(folder) || !files.files_in(folder_of_world("Roster", folder)).empty();
}

FolderOwner owner_of_folder(const GameFiles& files, const PlayerFiles& own,
                            std::string_view folder) {
    const std::vector<std::string> names = files.files_in(folder);
    const bool is_own = std::ranges::any_of(names, [&](const std::string& name) {
        return own.read(std::string(folder) + "/" + name).has_value();
    });
    return names.empty() ? FolderOwner::Nobody : is_own ? FolderOwner::Player : FolderOwner::Game;
}

std::string folder_beside_game(const GameFiles& files, const PlayerFiles& own,
                               const std::string& folder) {
    std::string result = folder;
    for (int number = 2; owner_of_folder(files, own, result) == FolderOwner::Game; ++number) {
        result = folder + " " + std::to_string(number);
    }
    return result;
}

bool install(const TomePackage& package, PlayerFiles& own) {
    bool done = true;
    for (const auto& [name, bytes] : package.files) {
        done = own.write(package.folder + "/" + name, bytes) && done;
    }
    if (!done) {
        return false;
    }
    // The former tome may have had another name or more areas.
    for (const std::string& name : own.list(package.folder)) {
        const std::string lower = to_lower(name);
        const bool is_new = std::ranges::any_of(
            package.files, [&](const auto& file) { return equal_ignoring_case(file.first, name); });
        if (!is_new && (lower.ends_with(".tom") || lower.ends_with(".rsa"))) {
            own.remove(package.folder + "/" + name);
        }
    }
    renew_tome(own, {.folder = package.folder, .file = package.file});
    return true;
}

}  // namespace ors::core
