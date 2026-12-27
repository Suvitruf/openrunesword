// Everything that the author can undo.
#pragma once

#include <cstddef>
#include <deque>
#include <map>
#include <optional>
#include <string>
#include <utility>
#include <vector>

#include "creator/objects.h"

namespace ors::creator {

/// Files of a tome, as they would be on the disk, together with all their former contents. Only
/// the difference between two states is kept, so there may be thousands of them.
class History {
public:
    /// Contents by number: 0 is the tome itself, the others are its areas.
    using Files = std::map<int, std::string>;

    explicit History(Files files = {}) : files_(std::move(files)) {}

    const Files& files() const { return files_; }

    /// New contents of some files, all together one change. Empty contents mean that there is no
    /// such file any more. The place is that of the object the author has worked on. False if
    /// nothing is different.
    bool add(const Files& changed, Path place);

    struct Move {
        std::vector<int> files;  // numbers of those that are different now
        Path place;
    };
    /// One change back or forward. Nothing if there is none.
    std::optional<Move> undo();
    std::optional<Move> redo();
    bool can_undo() const { return done_ > 0; }
    bool can_redo() const { return done_ < changes_.size(); }

    /// These contents are on the disk now.
    void mark_saved() { saved_ = done_; }
    bool is_saved() const { return saved_ == done_; }
    /// Not even the first contents have ever been there.
    void mark_new() { saved_.reset(); }

    /// Another number means: the files are different now.
    int version() const { return version_; }

private:
    /// The place in a file where one text has replaced another one.
    struct Difference {
        int file = 0;
        std::size_t at = 0;
        std::string before;
        std::string after;
    };
    struct Change {
        std::vector<Difference> differences;
        Path place;

        std::size_t size() const;
    };

    void replace(const Difference& where, const std::string& old, const std::string& now);

    Files files_;
    std::deque<Change> changes_;
    std::size_t done_ = 0;  // so many of them, the rest have been undone
    std::size_t size_ = 0;  // of all of them, in bytes
    std::optional<std::size_t> saved_ = 0;
    int version_ = 0;
};

}  // namespace ors::creator
