#include "creator/unsaved.h"

#include <algorithm>
#include <string_view>
#include <utility>

#include "core/archive.h"
#include "core/json.h"
#include "core/log.h"
#include "core/model/file_format.h"

namespace ors::creator {
namespace {

constexpr std::string_view folder_of_copies = "Unsaved";
constexpr std::string_view description = "copy.json";
constexpr std::string_view copy_ending = ".zip";
constexpr std::string_view hold_ending = ".lock";

std::string path_of(std::string_view id, std::string_view ending) {
    return std::string(folder_of_copies).append("/").append(id).append(ending);
}

/// The same place as in a package, so a copy can also be opened as one, see TomePackage.
std::string folder_inside(const UnsavedTome& tome) {
    const std::string stem = tome.file.substr(0, tome.file.rfind('.'));
    std::string folder = tome.folder.empty() ? tome.shelf + "/" + stem : tome.folder;
    if (core::is_community(folder)) {
        folder.erase(0, core::community_folder.size() + 1);
    }
    return folder + "/";
}

std::string pack(const UnsavedTome& tome) {
    core::Json json;
    json["version"] = 1;
    json["name"] = tome.name;
    json["shelf"] = tome.shelf;
    json["folder"] = tome.folder;
    json["file"] = tome.file;
    json["added"] = tome.added;
    json["time"] = tome.time;
    json["on_disk"] = tome.on_disk;
    std::vector<core::ArchivedFile> archive{{std::string(description), core::to_text(json)}};
    for (const auto& [name, bytes] : tome.files) {
        archive.push_back({folder_inside(tome) + name, bytes});
    }
    return core::write_archive(archive, core::Packing::Fast);
}

std::optional<UnsavedTome> unpack(std::string_view bytes) {
    auto archive = core::read_archive(bytes);
    if (!archive) {
        return std::nullopt;
    }
    const auto text = std::ranges::find(*archive, description, &core::ArchivedFile::name);
    const core::Json json = text == archive->end() ? core::Json() : core::parse_json(text->bytes);
    if (!json.is_object()) {
        return std::nullopt;
    }
    UnsavedTome tome;
    core::read(json, "name", tome.name);
    core::read(json, "shelf", tome.shelf);
    core::read(json, "folder", tome.folder);
    core::read(json, "file", tome.file);
    core::read(json, "time", tome.time);
    std::int64_t sum = 0;
    core::read(json, "on_disk", sum);
    tome.on_disk = static_cast<std::uint32_t>(sum);
    if (const auto added = json.find("added"); added != json.end() && added->is_array()) {
        for (const core::Json& name : *added) {
            if (name.is_string()) {
                tome.added.insert(name.get<std::string>());
            }
        }
    }
    const std::string folder = folder_inside(tome);
    for (core::ArchivedFile& file : *archive) {
        if (file.name.starts_with(folder)) {
            tome.files.emplace(file.name.substr(folder.size()), std::move(file.bytes));
        }
    }
    return tome.files.contains(tome.file) ? std::optional(std::move(tome)) : std::nullopt;
}

}  // namespace

std::uint32_t sum_of_tome(const core::GameFiles& files, const std::string& folder,
                          const std::string& file) {
    std::string all = files.read(folder + "/" + file).value_or("");
    const auto tome = core::from_bytes<core::Tome>(all).object;
    if (!tome) {
        return 0;
    }
    for (const auto& area : tome->areas) {
        all += files.read(folder + "/" + area->file_name).value_or("");
    }
    return core::checksum(all);
}

bool UnsavedCopies::write(const UnsavedTome& tome) {
    std::string id = id_;
    std::shared_ptr<void> hold = hold_;
    if (id.empty()) {
        // Another editor may have begun its copy in the same second.
        const std::vector<std::string> names = files_.list(folder_of_copies);
        const auto is_taken = [&](const std::string& number) {
            return std::ranges::any_of(
                names, [&](const std::string& name) { return name.starts_with(number + "."); });
        };
        std::int64_t number = tome.time;
        while (is_taken(std::to_string(number))) {
            ++number;
        }
        id = std::to_string(number);
        hold = files_.hold(path_of(id, hold_ending));
    }
    const std::string bytes = pack(tome);
    if (!hold || !files_.write(path_of(id, copy_ending), bytes)) {
        core::log_warning("There is no copy of the changes in {}", tome.name);
        return false;
    }
    id_ = std::move(id);
    hold_ = std::move(hold);
    size_ = bytes.size();
    return true;
}

void UnsavedCopies::forget() {
    if (!id_.empty()) {
        files_.remove(path_of(id_, copy_ending));
        hold_.reset();
        id_.clear();
    }
}

std::vector<UnsavedCopies::Found> UnsavedCopies::find() {
    std::set<std::string> names;
    std::set<std::string> ids;
    for (const std::string& name : files_.list(folder_of_copies)) {
        names.insert(name);
        ids.insert(name.substr(0, name.find('.')));
    }
    ids.erase(id_);
    std::vector<Found> result;
    for (const std::string& id : ids) {
        auto hold = files_.hold(path_of(id, hold_ending));
        if (!hold) {
            continue;  // its editor is still there
        }
        // This one has fallen while it was writing.
        if (const std::string unfinished = id + std::string(copy_ending) + ".tmp";
            names.contains(unfinished)) {
            files_.remove(path_of(unfinished, {}));
        }
        if (const auto bytes = files_.read(path_of(id, copy_ending))) {
            result.push_back({id, std::move(hold), unpack(*bytes)});
        }
    }
    std::ranges::stable_sort(result, std::ranges::greater{},
                             [](const Found& copy) { return copy.tome ? copy.tome->time : 0; });
    return result;
}

void UnsavedCopies::remove(const Found& copy) { files_.remove(path_of(copy.id, copy_ending)); }

void UnsavedCopies::take_over(Found copy) {
    forget();
    id_ = std::move(copy.id);
    hold_ = std::move(copy.hold);
}

}  // namespace ors::creator
