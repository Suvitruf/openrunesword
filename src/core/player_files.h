// Files that the game writes: characters and saved games.
#pragma once

#include <map>
#include <memory>
#include <optional>
#include <set>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace ors::core {

/// Names look like "Roster/Nira.rsc". Where the files are is not known here: on a disk or in the
/// memory of a browser.
class PlayerFiles {
public:
    virtual ~PlayerFiles() = default;

    /// Names of all files inside the folder and its folders, sorted: "Nira.rsc".
    virtual std::vector<std::string> list(std::string_view folder) const = 0;
    virtual std::optional<std::string> read(std::string_view name) const = 0;
    virtual bool write(std::string_view name, std::string_view bytes) = 0;
    virtual bool remove(std::string_view name) = 0;

    /// As long as the object lives, no other program can hold the same name. The system lets it go
    /// when this one ends, even if it falls. Null if another one has it.
    virtual std::shared_ptr<void> hold(std::string_view name);

protected:
    PlayerFiles() = default;
    PlayerFiles(const PlayerFiles&) = default;
    PlayerFiles& operator=(const PlayerFiles&) = default;
};

/// They are gone together with the object: for tests and for a game that plays by itself.
class FilesInMemory : public PlayerFiles {
public:
    std::vector<std::string> list(std::string_view folder) const override;
    std::optional<std::string> read(std::string_view name) const override;
    bool write(std::string_view name, std::string_view bytes) override;
    bool remove(std::string_view name) override;

private:
    std::map<std::string, std::string, std::less<>> files_;
};

/// For an author who tries a tome. What happens to the tome and to the characters stays in the
/// memory, so the roster and the adventures of the player are as they were before. Saved games and
/// settings are written as always.
class TrialFiles : public PlayerFiles {
public:
    explicit TrialFiles(std::unique_ptr<PlayerFiles> files) : files_(std::move(files)) {}

    std::vector<std::string> list(std::string_view folder) const override;
    std::optional<std::string> read(std::string_view name) const override;
    bool write(std::string_view name, std::string_view bytes) override;
    bool remove(std::string_view name) override;
    std::shared_ptr<void> hold(std::string_view name) override { return files_->hold(name); }

private:
    std::unique_ptr<PlayerFiles> files_;
    FilesInMemory changed_;
    std::set<std::string, std::less<>> removed_;  // they are still among files_
};

/// A name for a file from what the player has typed, without signs that some system does not allow.
/// Different texts may get the same one.
std::string file_name_for(std::string_view text);

}  // namespace ors::core
