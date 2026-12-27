#include "core/model/file_format.h"

#include <doctest/doctest.h>

#include "data_files.h"

using namespace ors::core;

namespace {

/// Reads every file with the extension, writes it back and compares. Returns their number.
template <class T>
int check_round_trip(const std::string& extension) {
    int count = 0;
    for (const auto& path : ors::tests::files_with(extension)) {
        CAPTURE(path.string());
        const std::string bytes = ors::tests::read_file(path);
        const Loaded<T> loaded = from_bytes<T>(bytes);
        REQUIRE_MESSAGE(loaded.object, loaded.error);
        CHECK(to_bytes(*loaded.object) == bytes);
        ++count;
    }
    return count;
}

Conversation small_conversation() {
    Conversation conversation;
    conversation.name = "Борис";
    conversation.index = -2;
    conversation.topics.add()->say = "";
    return conversation;
}

}  // namespace

TEST_CASE("All 121 files of 2004 are read and written back byte for byte") {
    CHECK(check_round_trip<Tome>(".tom") == 10);
    CHECK(check_round_trip<Plot>(".rsa") == 12);
    CHECK(check_round_trip<Map>(".rsm") == 3);
    CHECK(check_round_trip<Theme>(".rsr") == 20);
    CHECK(check_round_trip<Creature>(".rsc") == 69);
    CHECK(check_round_trip<Item>(".rsi") == 6);
    CHECK(check_round_trip<Trigger>(".rst") == 1);
    CHECK(check_round_trip<Encounter>(".rse") == 0);
    CHECK(check_round_trip<Conversation>(".rsq") == 0);
}

TEST_CASE("Text is written in UTF-8, numbers are cut to their size") {
    Conversation conversation = small_conversation();
    conversation.flags = 300;
    conversation.version = -40000;
    const auto loaded = from_bytes<Conversation>(to_bytes(conversation));
    REQUIRE(loaded.object);
    CHECK(loaded.object->name == "Борис");
    CHECK(loaded.object->index == -2);
    CHECK(loaded.object->flags == 255);
    CHECK(loaded.object->version == -32768);
    REQUIRE(loaded.object->topics.size() == 1);
    CHECK(loaded.object->topics[0]->say == "");
}

TEST_CASE("Files of 2.6.x have more fields") {
    Creature creature;
    creature.version = 261;
    creature.home = "Eternia";
    creature.infos.version = 261;
    creature.infos.hits = 100'000;
    creature.infos.killed_by = "Rat";
    const auto loaded = from_bytes<Creature>(to_bytes(creature));
    REQUIRE_MESSAGE(loaded.object, loaded.error);
    CHECK(loaded.object->home == "Eternia");
    CHECK(loaded.object->infos.hits == 100'000);
    CHECK(loaded.object->infos.killed_by == "Rat");

    Map map;
    map.version = 251;
    map.wander_hazard = 3;
    map.wandering_creatures.add();
    const auto loaded_map = from_bytes<Map>(to_bytes(map));
    REQUIRE_MESSAGE(loaded_map.object, loaded_map.error);
    CHECK(loaded_map.object->wander_hazard == 3);
    CHECK(loaded_map.object->wandering_creatures.size() == 1);
}

TEST_CASE("A damaged file gives an error, not a crash") {
    const std::string good = to_bytes(small_conversation());
    for (std::size_t size = 0; size < good.size(); ++size) {
        const auto loaded = from_bytes<Conversation>(std::string_view(good).substr(0, size));
        CHECK(loaded.object == nullptr);
        CHECK_FALSE(loaded.error.empty());
    }
    CHECK(from_bytes<Conversation>(good + "x").error == "1 extra bytes at the end");

    // Any byte may be wrong. The result does not matter, only that there is one.
    const auto files = ors::tests::files_with(".rsm");
    REQUIRE_FALSE(files.empty());
    std::string bytes = ors::tests::read_file(files.front());
    for (std::size_t i = 0; i < bytes.size(); i += 97) {
        const char old = bytes[i];
        bytes[i] = '\xFF';
        const auto loaded = from_bytes<Map>(bytes);
        CHECK((loaded.object == nullptr) == !loaded.error.empty());
        bytes[i] = old;
    }
}

TEST_CASE("Objects inside each other cannot overflow the stack") {
    auto trigger = std::make_shared<Trigger>();
    for (int i = 0; i < 1000; ++i) {
        auto outer = std::make_shared<Trigger>();
        outer->triggers.append(trigger);
        trigger = outer;
    }
    const auto loaded = from_bytes<Trigger>(to_bytes(*trigger));
    CHECK(loaded.object == nullptr);
    CHECK(loaded.error.find("inside each other") != std::string::npos);
}
