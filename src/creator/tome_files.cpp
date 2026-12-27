#include "creator/tome_files.h"

#include <algorithm>
#include <array>
#include <map>
#include <optional>
#include <set>
#include <sstream>
#include <utility>

#include "core/game/tomes.h"
#include "core/model/file_format.h"
#include "core/text.h"

namespace ors::creator {
namespace {

std::string join(std::string_view folder, std::string_view name) {
    return std::string(folder).append("/").append(name);
}

/// Files of a folder and of the folders in it: "Bear.bmp", "Combat/Drums.mid".
std::vector<std::string> list_inside(const core::GameFiles& files, const std::string& folder) {
    std::vector<std::string> names = files.files_in(folder);
    for (const std::string& inner : files.folders_in(folder)) {
        for (const std::string& name : list_inside(files, join(folder, inner))) {
            names.push_back(join(inner, name));
        }
    }
    return names;
}

/// Pictures and sounds, or a text for the reader. The tome itself and its areas are another matter,
/// and what Windows leaves there nobody needs.
bool is_companion(std::string_view name) {
    const std::string lower = core::to_lower(core::name_of(name));
    return !lower.ends_with(".tom") && !lower.ends_with(".rsa") && lower != "thumbs.db" &&
           lower != "desktop.ini";
}

bool is_old_format(core::Asset kind, std::string_view name) {
    return (kind == core::Asset::Music || kind == core::Asset::Video) &&
           !core::is_readable(kind, name);
}

/// Other tomes may lie there too.
bool is_shelf(const core::GameFiles& files, std::string_view folder) {
    if (folder.ends_with('/')) {
        folder.remove_suffix(1);
    }
    return std::ranges::any_of(core::list_shelves(files), [&](const std::string& shelf) {
        return core::equal_ignoring_case(shelf, folder);
    });
}

/// What an ordinary installation of 2.6.x has. The first line is the number of names.
class StandardFiles {
public:
    explicit StandardFiles(const core::GameFiles& files) {
        std::istringstream list(
            files.read(join(core::community_folder, "Data/Stock/RSStock.txt")).value_or(""));
        std::string name;
        std::getline(list, name);
        while (std::getline(list, name)) {
            std::erase_if(name, [](char sign) { return sign == '\r' || sign == '"'; });
            names_.insert(core::to_lower(core::trim(name)));
        }
    }

    bool has(std::string_view path) const {
        return !core::is_community(path) || names_.contains(core::to_lower(core::name_of(path)));
    }

private:
    std::set<std::string> names_;
};

}  // namespace

std::optional<core::Asset> kind_of_file(std::string_view name) {
    using core::Asset;
    // A picture can be of any kind. Most of them are creatures, and only scenes can be JPG.
    for (const Asset kind :
         {Asset::Creature, Asset::CutScene, Asset::Sound, Asset::Music, Asset::Video}) {
        if (core::is_readable(kind, name)) {
            return kind;
        }
    }
    const std::string lower = core::to_lower(name);
    return lower.ends_with(".mid")   ? std::optional(Asset::Music)
           : lower.ends_with(".avi") ? std::optional(Asset::Video)
                                     : std::nullopt;
}

bool FileOfTome::is_old() const { return !is_missing() && kind && is_old_format(*kind, path); }

std::vector<FileOfTome> files_of_tome(const core::GameFiles& files, const Document& document,
                                      const std::string& folder,
                                      const std::vector<std::string>& added) {
    // A file has one line, whatever it is used for and however it is written.
    std::map<std::string, FileOfTome> found;
    const auto line_of = [&](const Need& need, const std::string& path) -> FileOfTome& {
        FileOfTome& file = found[core::to_lower(path.empty() ? "?" + need.name : path)];
        if (file.uses.empty()) {
            file.kind = need.kind;
            file.name = need.name;
            file.path = path;
        }
        return file;
    };
    visit_places(document.tome(), {}, [&](const Path& place, const Object& object) {
        for (const auto& [need, key, line] : files_of(object)) {
            const std::string path = core::find_asset(files, need.kind, folder, need.name);
            FileOfTome& file = line_of(need, path);
            file.uses.push_back({place, key, line});
            if (path.empty() || !is_old_format(need.kind, need.name) || file.is_old()) {
                continue;
            }
            // Another file is played, and the original would like to have the old one.
            file.name = core::name_of(path);
            if (const std::string own = files.find(folder, need.name); !own.empty()) {
                FileOfTome& old = line_of(need, own);
                old.instead = path;
                old.uses.push_back({place, key, line});
            }
        }
    });
    std::vector<std::string> others = added;
    if (!is_shelf(files, folder)) {
        const std::vector<std::string> inside = files.files_in(folder);
        others.insert(others.end(), inside.begin(), inside.end());
    }
    for (const std::string& name : others) {
        const std::string path = files.find(folder, name);
        if (!path.empty() && is_companion(name)) {
            found.try_emplace(core::to_lower(path), kind_of_file(name), name, path);
        }
    }
    std::vector<FileOfTome> result;
    for (auto& [key, file] : found) {
        result.push_back(std::move(file));
    }
    std::ranges::stable_sort(result, {},
                             [](const FileOfTome& file) { return core::to_lower(file.name); });
    return result;
}

bool is_hidden(const core::GameFiles& files, core::Asset kind, const std::string& folder,
               const std::string& name) {
    const std::string found = core::find_asset(files, kind, folder, name);
    if (found.empty() || core::equal_ignoring_case(core::folder_of(found), folder)) {
        return false;
    }
    const std::string own = join(folder, name);
    const core::GameFiles both({found, own}, {});
    return core::find_asset(both, kind, folder, name) != own;
}

core::TomePackage pack_tome(const core::GameFiles& files, const Document& document) {
    const std::string& folder = document.folder();
    core::TomePackage package{.folder = folder, .file = document.file()};
    const auto take = [&](const std::string& name, const std::string& path) {
        if (auto bytes = files.read(path)) {
            package.files.emplace(name, std::move(*bytes));
        }
    };
    take(package.file, join(folder, package.file));
    // Only the saved tome knows the names of its areas.
    if (const auto tome = core::from_bytes<core::Tome>(package.files[package.file]).object) {
        for (const auto& area : tome->areas) {
            take(area->file_name, join(folder, area->file_name));
        }
    }
    if (is_shelf(files, folder)) {
        package.folder = join(folder, package.file.substr(0, package.file.rfind('.')));
    } else {
        for (const std::string& name : list_inside(files, folder)) {
            if (is_companion(name)) {
                take(name, join(folder, name));
            }
        }
    }
    const StandardFiles standard(files);
    for (const FileOfTome& file : files_of_tome(files, document, folder)) {
        const bool is_here = core::equal_ignoring_case(core::folder_of(file.path), folder);
        if (!file.is_missing() && (is_here || !standard.has(file.path))) {
            take(std::string(core::name_of(file.path)), file.path);
        }
    }
    return package;
}

}  // namespace ors::creator
