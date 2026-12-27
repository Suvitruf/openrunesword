#include "core/player_files.h"

#include <algorithm>
#include <array>

#include "core/files.h"
#include "core/text.h"

namespace ors::core {
namespace {

/// Windows takes "con.rsc" for the console.
bool is_device(std::string_view name) {
    const std::string lower = to_lower(name.substr(0, name.find('.')));
    constexpr std::array<std::string_view, 4> devices{"con", "prn", "aux", "nul"};
    if (std::find(devices.begin(), devices.end(), lower) != devices.end()) {
        return true;
    }
    return lower.size() == 4 && (lower.starts_with("com") || lower.starts_with("lpt")) &&
           lower[3] >= '0' && lower[3] <= '9';
}

/// The roster, copies of tomes and the place where the player has left the program.
bool is_part_of_adventure(std::string_view name) {
    if (is_community(name)) {
        name.remove_prefix(std::min(community_folder.size() + 1, name.size()));
    }
    const std::string_view folder = name.substr(0, name.find('/'));
    return folder == "Roster" || folder == "World" || folder == "Interrupted";
}

}  // namespace

std::shared_ptr<void> PlayerFiles::hold(std::string_view /*name*/) {
    return std::make_shared<int>();  // no other program sees these files
}

std::vector<std::string> FilesInMemory::list(std::string_view folder) const {
    const std::string start = std::string(folder) + "/";
    std::vector<std::string> names;
    for (const auto& [name, bytes] : files_) {
        if (name.starts_with(start)) {
            names.push_back(name.substr(start.size()));
        }
    }
    return names;
}

std::optional<std::string> FilesInMemory::read(std::string_view name) const {
    const auto file = files_.find(name);
    return file == files_.end() ? std::nullopt : std::optional(file->second);
}

bool FilesInMemory::write(std::string_view name, std::string_view bytes) {
    files_.insert_or_assign(std::string(name), std::string(bytes));
    return true;
}

bool FilesInMemory::remove(std::string_view name) {
    const auto file = files_.find(name);
    if (file == files_.end()) {
        return false;
    }
    files_.erase(file);
    return true;
}

std::vector<std::string> TrialFiles::list(std::string_view folder) const {
    std::vector<std::string> names = files_->list(folder);
    const std::string start = std::string(folder) + "/";
    std::erase_if(names, [&](const std::string& name) { return removed_.contains(start + name); });
    const std::vector<std::string> changed = changed_.list(folder);
    names.insert(names.end(), changed.begin(), changed.end());
    std::sort(names.begin(), names.end());
    names.erase(std::unique(names.begin(), names.end()), names.end());
    return names;
}

std::optional<std::string> TrialFiles::read(std::string_view name) const {
    auto bytes = changed_.read(name);
    return bytes || removed_.contains(name) ? std::move(bytes) : files_->read(name);
}

bool TrialFiles::write(std::string_view name, std::string_view bytes) {
    return is_part_of_adventure(name) ? changed_.write(name, bytes) : files_->write(name, bytes);
}

bool TrialFiles::remove(std::string_view name) {
    if (!is_part_of_adventure(name)) {
        return files_->remove(name);
    }
    const bool was_there = read(name).has_value();
    changed_.remove(name);
    removed_.emplace(name);
    return was_there;
}

std::string file_name_for(std::string_view text) {
    constexpr std::string_view forbidden = "<>:\"/\\|?*";
    std::string name(text);
    std::replace_if(
        name.begin(), name.end(),
        [&](char sign) {
            return static_cast<unsigned char>(sign) < ' ' ||
                   forbidden.find(sign) != std::string_view::npos;
        },
        '_');
    const bool is_folder_above = name.find_first_not_of('.') == std::string::npos;
    return name.empty() || is_folder_above || is_device(name) ? "_" + name : name;
}

}  // namespace ors::core
