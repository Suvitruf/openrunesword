// An installed 2.6.x with the small world, on the disk of this computer.
#pragma once

#include <filesystem>
#include <fstream>
#include <string>

#include "core/files.h"
#include "small_world.h"

namespace ors::tests {

class SmallCommunity {
public:
    /// Tests from several files run at the same time, so each file needs a folder of its own. It
    /// is gone together with this object.
    explicit SmallCommunity(const std::string& name, const Contents& contents = small_world())
        : folder_(std::filesystem::temp_directory_path() / ("ors_community_" + name)) {
        for (const auto& [file, bytes] : contents) {
            const auto path = folder_ / file.substr(core::community_folder.size() + 1);
            std::filesystem::create_directories(path.parent_path());
            std::ofstream(path, std::ios::binary) << bytes;
        }
    }
    ~SmallCommunity() { std::filesystem::remove_all(folder_); }
    SmallCommunity(const SmallCommunity&) = delete;
    SmallCommunity& operator=(const SmallCommunity&) = delete;

    std::string folder() const { return folder_.generic_string(); }

private:
    std::filesystem::path folder_;
};

}  // namespace ors::tests
