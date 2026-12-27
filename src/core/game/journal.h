// What scripts have written into the journal of the party.
#pragma once

#include <vector>

#include "core/game/message.h"
#include "core/model/model.h"

namespace ors::core {

struct JournalEntry {
    Message title{};  // only quests have it
    Message text{};
};

/// In the order in which they were written.
std::vector<JournalEntry> journal_entries(const Tome& tome);
std::vector<JournalEntry> quests(const Tome& tome);

}  // namespace ors::core
