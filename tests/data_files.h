// Files of the original game for tests.
#pragma once

#include <cstddef>
#include <filesystem>
#include <fstream>
#include <optional>
#include <set>
#include <string>
#include <vector>

#include "core/files.h"
#include "core/text.h"

namespace ors::tests {

inline std::filesystem::path original_data() { return ORS_GAME_DATA; }

/// Sounds that tomes name, but they are not in the public repository, see original/README.md.
inline bool is_left_out(const std::string& sound) {
    static const std::set<std::string> names{"magic.wav",  "magic2.wav", "magic3.wav", "magic4.wav",
                                             "magic5.wav", "magic6.wav", "magic7.wav", "zap11.wav",
                                             "zap12.wav",  "zap13.wav"};
    return names.contains(core::to_lower(sound));
}

/// An installed 2.6.x. Its files belong to other people and are not in the repository. Tests that
/// need them are skipped if nobody has put them there: `* doctest::skip(!has_community_data())`.
inline std::filesystem::path community_data() { return ORS_COMMUNITY_DATA; }
inline bool has_community_data() {
    return std::filesystem::is_directory(community_data() / "Roster" / "Eternia");
}

/// The tutorial from the manuals of the original. It belongs to its authors too, see
/// original/README.md. Tests that need it do nothing if nobody has put it there.
inline std::filesystem::path tutorial_data() {
    return std::filesystem::path(ORS_SOURCE_DIR) / "original" / "RS2Docs" / "Tome Tutorial";
}
inline bool has_tutorial_data() { return std::filesystem::is_directory(tutorial_data()); }

inline std::string read_file(const std::filesystem::path& path) {
    std::string bytes(static_cast<std::size_t>(std::filesystem::file_size(path)), '\0');
    std::ifstream(path, std::ios::binary)
        .read(bytes.data(), static_cast<std::streamsize>(bytes.size()));
    return bytes;
}

/// Everything except the sources.
inline std::vector<std::filesystem::path> files_inside(const std::filesystem::path& folder) {
    std::vector<std::filesystem::path> files;
    std::filesystem::recursive_directory_iterator entries(folder);
    for (const auto& entry : entries) {
        if (entry.path().filename() == "Source") {
            entries.disable_recursion_pending();
        } else if (entry.is_regular_file()) {
            files.push_back(entry.path());
        }
    }
    return files;
}

inline const std::vector<std::filesystem::path>& all_files() {
    // The disk is slow in the web build, so it is searched once.
    static const std::vector<std::filesystem::path> all = files_inside(original_data());
    return all;
}

/// Files with this extension, for example ".rsa".
inline std::vector<std::filesystem::path> files_with(const std::string& extension) {
    std::vector<std::filesystem::path> found;
    for (const auto& path : all_files()) {
        if (core::to_lower(path.extension().string()) == extension) {
            found.push_back(path);
        }
    }
    return found;
}

inline core::GameFiles original_files() {
    std::vector<std::string> names;
    for (const auto& path : all_files()) {
        names.push_back(path.lexically_relative(original_data()).generic_string());
    }
    return {names, [](const std::string& name) {
                return std::optional(read_file(original_data() / name));
            }};
}

/// The same together with 2.6.x, as the program sees them.
inline const core::GameFiles& files_of_both() {
    static const core::GameFiles files = [] {
        const std::string prefix = std::string(core::community_folder) + "/";
        std::vector<std::string> names;
        for (const auto& path : all_files()) {
            names.push_back(path.lexically_relative(original_data()).generic_string());
        }
        for (const auto& path : files_inside(community_data())) {
            names.push_back(prefix + path.lexically_relative(community_data()).generic_string());
        }
        return core::GameFiles(names, [prefix](const std::string& name) {
            return std::optional(read_file(core::is_community(name)
                                               ? community_data() / name.substr(prefix.size())
                                               : original_data() / name));
        });
    }();
    return files;
}

}  // namespace ors::tests
