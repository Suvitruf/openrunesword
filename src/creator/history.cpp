#include "creator/history.h"

#include <algorithm>
#include <string_view>

namespace ors::creator {
namespace {

// Enough for a day of work: a map that is removed takes a few hundred kilobytes.
constexpr std::size_t most_bytes = 64 * 1024 * 1024;

/// How many first characters are the same.
std::size_t common_beginning(std::string_view a, std::string_view b) {
    const std::size_t size = std::min(a.size(), b.size());
    std::size_t same = 0;
    while (same < size && a[same] == b[same]) {
        ++same;
    }
    return same;
}

std::size_t common_end(std::string_view a, std::string_view b) {
    const std::size_t size = std::min(a.size(), b.size());
    std::size_t same = 0;
    while (same < size && a[a.size() - 1 - same] == b[b.size() - 1 - same]) {
        ++same;
    }
    return same;
}

}  // namespace

std::size_t History::Change::size() const {
    std::size_t sum = 0;
    for (const Difference& difference : differences) {
        sum += difference.before.size() + difference.after.size();
    }
    return sum;
}

bool History::add(const Files& changed, Path place) {
    Change change{{}, std::move(place)};
    for (const auto& [file, now] : changed) {
        const auto found = files_.find(file);
        std::string_view before = found == files_.end() ? std::string_view{} : found->second;
        std::string_view after = now;
        if (before == after) {
            continue;
        }
        const std::size_t at = common_beginning(before, after);
        before.remove_prefix(at);
        after.remove_prefix(at);
        const std::size_t end = common_end(before, after);
        before.remove_suffix(end);
        after.remove_suffix(end);
        change.differences.push_back({file, at, std::string(before), std::string(after)});
    }
    if (change.differences.empty()) {
        return false;
    }
    // Whatever has been undone is lost now.
    while (changes_.size() > done_) {
        size_ -= changes_.back().size();
        changes_.pop_back();
    }
    if (saved_ && *saved_ > done_) {
        saved_.reset();
    }
    size_ += change.size();
    changes_.push_back(std::move(change));
    redo();
    while (size_ > most_bytes && changes_.size() > 1) {
        size_ -= changes_.front().size();
        changes_.pop_front();
        --done_;
        saved_ = saved_ && *saved_ > 0 ? std::optional(*saved_ - 1) : std::nullopt;
    }
    return true;
}

std::optional<History::Move> History::undo() {
    if (!can_undo()) {
        return std::nullopt;
    }
    const Change& change = changes_[--done_];
    Move move{{}, change.place};
    for (const Difference& difference : change.differences) {
        replace(difference, difference.after, difference.before);
        move.files.push_back(difference.file);
    }
    return move;
}

std::optional<History::Move> History::redo() {
    if (!can_redo()) {
        return std::nullopt;
    }
    const Change& change = changes_[done_++];
    Move move{{}, change.place};
    for (const Difference& difference : change.differences) {
        replace(difference, difference.before, difference.after);
        move.files.push_back(difference.file);
    }
    return move;
}

void History::replace(const Difference& where, const std::string& old, const std::string& now) {
    ++version_;
    std::string& contents = files_[where.file];
    contents.replace(where.at, old.size(), now);
    if (contents.empty()) {
        files_.erase(where.file);
    }
}

}  // namespace ors::creator
