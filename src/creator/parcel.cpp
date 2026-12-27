#include "creator/parcel.h"

#include <algorithm>
#include <array>
#include <optional>

#include "core/files.h"
#include "core/player_files.h"
#include "core/text.h"
#include "creator/needs.h"

namespace ors::creator {
namespace {

/// Every file is here too, whatever folder it has come from.
constexpr std::string_view anywhere = "Anywhere";

std::string inside(std::string_view folder, std::string_view name) {
    const bool has_both = !folder.empty() && !name.empty();
    return std::string(folder).append(has_both ? "/" : "").append(name);
}

/// "RuneSword II/Library/Fazzits Games/Sword.rsi" -> "Fazzits Games"
std::string folder_in_library(std::string_view path, std::string_view otherwise) {
    const std::string folder = folder_name_for(core::folder_of(path));
    std::string_view found = folder;
    for (std::string_view rest = folder; !rest.empty();) {
        const std::string_view name = rest.substr(0, rest.find('/'));
        rest.remove_prefix(std::min(name.size() + 1, rest.size()));
        if (core::equal_ignoring_case(name, "Library")) {
            found = rest;
            break;
        }
    }
    return std::string(found.empty() ? otherwise : found);
}

}  // namespace

bool is_library_object(std::string_view name) {
    constexpr std::array kinds{Kind::Area,     Kind::Map,  Kind::Theme,   Kind::Encounter,
                               Kind::Creature, Kind::Item, Kind::Trigger, Kind::Conversation};
    const std::string lower = core::to_lower(name);
    return std::ranges::any_of(kinds,
                               [&](Kind kind) { return lower.ends_with(extension_of(kind)); });
}

Parcel parcel_of(const std::vector<core::ArchivedFile>& files, std::string_view folder) {
    std::map<std::string, const core::ArchivedFile*> sources;
    for (const core::ArchivedFile& file : files) {
        const std::string name = core::file_name_for(core::name_of(file.name));
        const std::string place = inside(own_library, folder_in_library(file.name, folder));
        sources.try_emplace(inside(place, name), &file);
        sources.try_emplace(inside(anywhere, name), &file);
    }
    std::vector<std::string> names;
    for (const auto& [name, file] : sources) {
        names.push_back(name);
    }
    const core::GameFiles all(
        names, [&](const std::string& name) { return std::optional(sources.at(name)->bytes); });

    Parcel parcel;
    std::set<const core::ArchivedFile*> known;
    for (const LibraryFile& file : list_library(all)) {
        if (!is_library_object(file.name)) {
            continue;  // a tome
        }
        const core::ArchivedFile* const source = sources.at(all.find(file.path()));
        known.insert(source);
        const Object object = read_library(all, file);
        if (!object) {
            parcel.damaged.push_back(file.name);
            continue;
        }
        const std::string path = own_path(file);
        parcel.objects.push_back(file);
        parcel.files[path] = source->bytes;
        for (const Need& need : needs_of(object)) {
            std::string found = core::find_asset(all, need.kind, file.place(), need.name);
            if (found.empty()) {
                found = core::find_asset(all, need.kind, anywhere, need.name);
            }
            if (found.empty()) {
                for (const std::string& name : core::names_of_asset(need.kind, need.name)) {
                    parcel.missing.insert(core::file_name_for(name));
                }
                continue;
            }
            const core::ArchivedFile* const companion = sources.at(found);
            known.insert(companion);
            parcel.files[inside(core::folder_of(path), core::name_of(found))] = companion->bytes;
        }
    }
    for (const core::ArchivedFile& file : files) {
        if (known.contains(&file)) {
            continue;
        }
        const std::string name = core::file_name_for(core::name_of(file.name));
        if (!folder.empty() && core::to_lower(name).ends_with(".txt")) {
            // "Read me" of an archive stays where its author has put it.
            const std::string place = folder_in_library(file.name, folder);
            parcel.files[own_path({.folder = place, .name = name})] = file.bytes;
        } else {
            parcel.others.push_back(file.name);
        }
    }
    return parcel;
}

}  // namespace ors::creator
