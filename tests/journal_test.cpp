#include "core/game/journal.h"

#include <doctest/doctest.h>

using namespace ors::core;

TEST_CASE("quests and other entries of the journal are apart") {
    Tome tome;
    CHECK(journal_entries(tome).empty());
    CHECK(quests(tome).empty());

    // As the scripts write them, see AddJournalEntry and AddQuest.
    tome.journals.add()->text = "We landed on Tosspot Isle.";
    tome.journals.add()->text = "Quest|Kill the Lich|The password is NEVERWINTER.";
    tome.journals.add()->text = "Map|a note that the original does not show";
    tome.journals.add()->text = "The bridge is broken.";

    const auto entries = journal_entries(tome);
    REQUIRE(entries.size() == 2);
    CHECK(entries[0].text.text == "We landed on Tosspot Isle.");
    CHECK(entries[1].text.text == "The bridge is broken.");
    const auto tasks = quests(tome);
    REQUIRE(tasks.size() == 1);
    CHECK(tasks[0].title.text == "Kill the Lich");
    CHECK(tasks[0].text.text == "The password is NEVERWINTER.");
}
