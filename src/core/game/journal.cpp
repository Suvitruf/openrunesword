#include "core/game/journal.h"

#include <string>

#include "core/text.h"

namespace ors::core {
namespace {

Message part(const Journal& journal, int number) {
    return Message::from_tome(std::string(part_of(journal.text, number)));
}

}  // namespace

// 2004:Dt_Main.frm:7734
std::vector<JournalEntry> journal_entries(const Tome& tome) {
    std::vector<JournalEntry> entries;
    for (const auto& journal : tome.journals) {
        const std::string_view kind = part_of(journal->text, 1);
        if (!kind.starts_with("Quest") && !kind.starts_with("Map")) {
            entries.push_back({.text = Message::from_tome(journal->text)});
        }
    }
    return entries;
}

// 2004:Dt_Main.frm:7716
std::vector<JournalEntry> quests(const Tome& tome) {
    std::vector<JournalEntry> entries;
    for (const auto& journal : tome.journals) {
        if (part_of(journal->text, 1).starts_with("Quest")) {
            entries.push_back({.title = part(*journal, 2), .text = part(*journal, 3)});
        }
    }
    return entries;
}

}  // namespace ors::core
