// The page with everything that is known about a creature.
#include "core/game/status.h"

#include <doctest/doctest.h>

#include <algorithm>
#include <cstdint>
#include <optional>
#include <string>
#include <variant>
#include <vector>

#include "core/script/variables.h"
#include "test_host.h"

using namespace ors::core;
using namespace ors::tests;

namespace {

using Kind = StatusLine::Kind;

/// Phrases with the first number or name in them: "status.sharp 5".
std::string describe(const Message& message) {
    std::string text = message.text;
    if (!message.values.empty()) {
        const auto& value = message.values.front().value;
        const auto* number = std::get_if<std::int64_t>(&value);
        text += " " + (number ? std::to_string(*number) : std::get<std::string>(value));
    }
    return text;
}

std::vector<std::string> page_of(const Creature& creature) {
    std::vector<std::string> lines;
    for (const StatusLine& line : status_lines(creature)) {
        std::string text = line.kind == Kind::Heading ? "# " : "";
        text += describe(line.text);
        if (!line.value.empty()) {
            text += ": " + describe(line.value);
        }
        lines.push_back(line.kind == Kind::Gap ? "" : text);
    }
    return lines;
}

}  // namespace

TEST_CASE("the page of status tells the deeds of a creature if somebody has counted them") {
    const auto part_of = [](const Creature& creature) {
        std::vector<std::string> lines = page_of(creature);
        const auto title = std::find(lines.begin(), lines.end(), "# status.deeds");
        lines.erase(lines.begin(), title);
        return lines;
    };
    using Lines = std::vector<std::string>;
    Creature creature;
    CHECK(part_of(creature).empty());

    creature.record();
    CHECK(part_of(creature) ==
          Lines{"# status.deeds", "status.battles: status.number 0",
                "status.kills: status.number 0", "status.record_xp: status.number 0",
                "status.record_damage: status.number 0", "status.hits: status.number 0",
                "status.misses: status.number 0", "status.accuracy: status.no_share",
                "status.spells_cast: status.number 0", "status.spells_failed: status.number 0",
                "status.aptitude: status.no_share", "status.deaths: status.number 0",
                "status.tomes: status.number 0", "status.age: status.time 0"});

    creature.record() = {.version = 261,
                         .kills = 3,
                         .record_damage = 17,
                         .record_xp = 1200,
                         .hits = 2,
                         .misses = 1,
                         .battles = 5,
                         .spells_cast = 8,
                         .spells_failed = 2,
                         .deaths = 1,
                         .tomes = 4,
                         .age = 2 * 100'000 + 3 * 10'000 + 7 * 200 + 5,
                         .killed_by = "an Orc",
                         .died_on = "2nd day of the 11th moon of the year 1000"};
    CHECK(part_of(creature) ==
          Lines{"# status.deeds", "status.battles: status.number 5",
                "status.kills: status.number 3", "status.record_xp: status.number 1200",
                "status.record_damage: status.number 17", "status.hits: status.number 2",
                "status.misses: status.number 1", "status.accuracy: status.share 66",
                "status.spells_cast: status.number 8", "status.spells_failed: status.number 2",
                "status.aptitude: status.share 75", "status.deaths: status.number 1",
                "status.killed_by: status.name Orc", "status.died_on: status.date 2",
                "status.tomes: status.number 4", "status.age: status.time 2"});
    const std::vector<StatusLine> lines = status_lines(creature);
    std::vector<std::int64_t> age;
    for (const Message::Value& value : lines.back().value.values) {
        age.push_back(std::get<std::int64_t>(value.value));
    }
    CHECK(age == std::vector<std::int64_t>{2, 3, 7});
}

TEST_CASE("the page of status has vices, experience and resistances") {
    Creature creature;
    creature.lunacy = 14;
    creature.revelry = 15;
    creature.wrath = 17;
    creature.pride = 18;
    creature.greed = 19;
    creature.lust = 20;
    creature.level = 2;
    creature.experience = 1500;
    creature.skill_points = 7;
    creature.set_resistance_type_bonus(0, 3);
    using Lines = std::vector<std::string>;
    CHECK(page_of(creature) == Lines{"# status.vices",
                                     "status.lunacy: status.superb",
                                     "status.revelry: status.great",
                                     "status.wrath: status.good",
                                     "status.pride: status.average",
                                     "status.greed: status.weak",
                                     "status.lust: status.uncontrolled",
                                     "",
                                     "# status.experience",
                                     "status.points_now 1500",
                                     "status.points_next 3000",
                                     "status.skill_points 7",
                                     "",
                                     "# status.resistances",
                                     "status.sharp 30",
                                     "status.blunt 0",
                                     "status.cold 0",
                                     "status.heat 0",
                                     "status.evil 0",
                                     "status.holy 0",
                                     "status.energy 0",
                                     "status.mind 0"});
}

TEST_CASE("curses and poisons are effects, skills and spells are not") {
    Creature creature;
    const auto add = [&](const char* name, Event event, int style) {
        const TriggerPtr trigger = creature.triggers.add();
        trigger->name = name;
        trigger->type = static_cast<int>(event);
        trigger->style = style;
    };
    add("Swordsmanship", Event::OnSkillUse, Trigger::Skill);
    add("Snake Bite", Event::PostTurn, Trigger::Poison);
    add("Fire Ball", Event::OnCast, Trigger::Magic);
    add("Bless", Event::PreAttacked, Trigger::Magic | Trigger::Timed);
    const auto lines = page_of(creature);
    REQUIRE(lines.size() > 4);
    CHECK(lines[0] == "# status.effects");
    CHECK(lines[1] == "Snake Bite");
    CHECK(lines[2] == "Bless");
    CHECK(lines[3].empty());
    CHECK(lines[4] == "# status.vices");
}

TEST_CASE("scripts of the creature count what the page shows") {
    TestHost host;
    const GameFiles files{{}, [](const std::string&) { return std::optional<std::string>(); }};
    Game game{files, host, 1};
    game.active = add_hero(game.tome, "Borak");
    const TriggerPtr trigger = game.active->triggers.add();
    trigger->name = "Kills";
    trigger->type = static_cast<int>(Event::OnStatus);
    trigger->var_a = 3;
    const auto counter = script::find_variable("TriggerNow", "ByteA");
    REQUIRE(counter);
    Statement statement;
    statement.kind = static_cast<int>(Op::Let);
    statement.b = {counter->context, counter->number, 0, script::PositiveContext, 5};
    trigger->statements.push_back(statement);
    run(update_status(game));

    const auto lines = page_of(*game.active);
    const auto title = std::find(lines.begin(), lines.end(), "# status.statistics");
    REQUIRE(title != lines.end());
    CHECK(*(title + 1) == "Kills: 5");
}
