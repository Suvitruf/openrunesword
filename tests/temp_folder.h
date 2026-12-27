// A folder on the disk of this computer, it is gone together with the object.
#pragma once

#include <filesystem>
#include <fstream>
#include <iterator>
#include <string>

namespace ors::tests {

class TempFolder {
public:
    /// Tests from several files run at the same time, so each file needs a folder of its own.
    explicit TempFolder(const std::string& name)
        : folder_(std::filesystem::temp_directory_path() / ("ors_" + name)) {
        std::filesystem::remove_all(folder_);
        std::filesystem::create_directories(folder_);
    }
    ~TempFolder() { std::filesystem::remove_all(folder_); }
    TempFolder(const TempFolder&) = delete;
    TempFolder& operator=(const TempFolder&) = delete;

    std::string path(const std::string& name) const { return (folder_ / name).generic_string(); }
    bool has(const std::string& name) const { return std::filesystem::exists(folder_ / name); }

    /// Returns the full name.
    std::string write(const std::string& name, const std::string& bytes) const {
        std::ofstream(folder_ / name, std::ios::binary) << bytes;
        return path(name);
    }
    std::string read(const std::string& name) const {
        std::ifstream file(folder_ / name, std::ios::binary);
        return {std::istreambuf_iterator<char>(file), {}};
    }

private:
    std::filesystem::path folder_;
};

}  // namespace ors::tests
