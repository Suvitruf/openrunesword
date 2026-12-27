// The files of the player on the disk, or in the storage of the browser.
#pragma once

#include <memory>
#include <string>
#include <utility>

#include "app/options.h"
#include "core/player_files.h"

namespace ors::app {

class PlayerFolder : public core::PlayerFiles {
public:
    /// The folder has "/" at the end.
    explicit PlayerFolder(std::string folder) : folder_(std::move(folder)) {}

    std::vector<std::string> list(std::string_view folder) const override;
    std::optional<std::string> read(std::string_view name) const override;
    bool write(std::string_view name, std::string_view bytes) override;
    bool remove(std::string_view name) override;
    std::shared_ptr<void> hold(std::string_view name) override;

private:
    std::string path_of(std::string_view name) const { return folder_ + std::string(name); }

    std::string folder_;
};

/// Where this program keeps the files of the player. A robot has a memory of its own instead,
/// unless it gets a folder.
std::unique_ptr<core::PlayerFiles> open_player_files(const Options& options);
/// The same place on the disk, with "/" at the end.
std::string player_folder(const Options& options);

}  // namespace ors::app
