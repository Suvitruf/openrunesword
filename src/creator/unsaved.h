// Copies of tomes that are not saved yet, for the case that the editor falls. A copy lies in the
// folder of the player only as long as there is something to save. So if there is one without its
// editor, that editor has fallen.
#pragma once

#include <cstddef>
#include <cstdint>
#include <map>
#include <memory>
#include <optional>
#include <set>
#include <string>
#include <vector>

#include "core/files.h"
#include "core/player_files.h"

namespace ors::creator {

/// Everything that an author needs to go on with a tome.
struct UnsavedTome {
    std::string name{};
    std::string shelf{};   // "Tomes", "Community/Tomes/Eternia"
    std::string folder{};  // "Tomes/The Hunt", empty if the tome has never been saved
    std::string file{};    // "hunt.tom"
    /// What would be in the folder of the tome: the tome, its areas, and pictures and sounds that
    /// are not there yet.
    std::map<std::string, std::string> files{};
    std::set<std::string> added{};  // those that the author has added, see Desk::added_files()
    std::int64_t time = 0;          // of the copy, in seconds since 1970
    std::uint32_t on_disk = 0;      // the tome in its folder at that time, see sum_of_tome()
};

/// Another number means: this tome has been saved since then. 0 if there is no such tome.
std::uint32_t sum_of_tome(const core::GameFiles& files, const std::string& folder,
                          const std::string& file);

class UnsavedCopies {
public:
    explicit UnsavedCopies(core::PlayerFiles& files) : files_(files) {}

    /// The copy of this editor, there is only one tome on its desk. If the copy cannot be written,
    /// returns false, and the former one stays.
    bool write(const UnsavedTome& tome);
    /// There is nothing to save any more.
    void forget();
    bool empty() const { return id_.empty(); }
    /// Of the last copy, in bytes.
    std::size_t size() const { return size_; }

    /// What another editor has left. Nobody else finds it as long as the object lives.
    struct Found {
        std::string id{};
        std::shared_ptr<void> hold{};
        std::optional<UnsavedTome> tome{};  // nothing if the copy is damaged
    };
    /// The newest first. Copies of editors that still run are not among them.
    std::vector<Found> find();
    void remove(const Found& copy);
    /// The author goes on with this tome, so the copy belongs to this editor now.
    void take_over(Found copy);

private:
    core::PlayerFiles& files_;
    std::string id_;  // of the own copy, empty if there is none
    std::shared_ptr<void> hold_;
    std::size_t size_ = 0;
};

}  // namespace ors::creator
