// The party sleeps, monsters wander and runes grow: what 2.6.4 has added to the course of time.
#include "core/game/rest.h"

#include <doctest/doctest.h>

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <set>
#include <string>
#include <vector>

#include "camp.h"
#include "core/game/battle.h"
#include "core/game/combat.h"
#include "core/game/turn.h"

using namespace ors::core;
using namespace ors::tests;

namespace {

/// A party of two on an empty cell of a map where rats wander.
struct Wilderness : Camp {
    Wilderness() {
        game.rules = community_rules();
        game.tome.map_x = 5;
        game.tome.map_y = 6;
        game.walk.goal = game.position();
        game.encounter = std::make_shared<Encounter>();
        allow_rest(true);
        const auto rat = game.map->wandering_creatures.add();
        rat->name = "Rat";
        rat->hp = rat->hp_max = 5;
        for (const auto& member : {borak, nira}) {
            member->set(Creature::DmControlled, false);
        }
    }
    void allow_rest(bool allowed) {
        game.map->generate = with_bit(game.map->generate, Map::CanRest, allowed);
    }
    /// The party has come here a moment ago.
    void walk() { game.walk.has_moved = true; }

    /// How many monsters attack in this turn.
    std::size_t attackers() {
        walk();
        run(pass_turn(game));
        return game.in_combat() ? game.encounter->creatures.size() : 0;
    }
    std::vector<std::string> phrases() const {
        std::vector<std::string> texts;
        for (const Dialog& dialog : host.dialogs) {
            texts.push_back(dialog.text.text);
        }
        return texts;
    }
    /// Enemies lie down one after another.
    void win() {
        while (game.in_combat()) {
            for (const CreaturePtr& creature : game.encounter->creatures.snapshot()) {
                if (creature->is_alive()) {
                    run(apply_damage(game, creature, 1000));
                }
            }
            run(next_turn(game));
        }
    }
};

using Phrases = std::vector<std::string>;

}  // namespace

TEST_CASE("the author decides where the party can sleep") {
    Wilderness camp;
    Game& game = camp.game;
    CHECK(can_camp(game));
    camp.allow_rest(false);
    CHECK_FALSE(can_camp(game));
    game.encounter->set(Encounter::CanRest, true);
    CHECK(can_camp(game));
    game.battle = std::make_shared<Battle>();
    CHECK_FALSE(can_camp(game));
    game.battle = nullptr;
    game.rules = {};
    CHECK_FALSE(can_camp(game));
    const int turn = game.tome.turn;
    run(ors::core::camp(game));
    CHECK(game.tome.turn == turn);
}

TEST_CASE("everybody gets well while the party sleeps") {
    std::set<int> nights;
    std::set<int> days;
    for (std::uint32_t seed = 1; seed <= 40; ++seed) {
        CAPTURE(seed);
        const bool at_night = seed % 2 == 0;
        Wilderness camp;
        Game& game = camp.game;
        game.random = vb::Random(seed);
        game.map->wander_interval = 100;
        game.tome.turn = at_night ? 120 : 50;
        game.tome.turn += at_night ? 31 : 0;  // the evening begins at 151
        camp.borak->hp = 1;
        camp.borak->will = 10;
        camp.nira->hp_max = 1000;
        camp.nira->hp = 100;
        const auto poison = camp.nira->triggers.add();
        poison->set(Trigger::Timed, true);
        poison->turns = 200;

        run(ors::core::camp(game));
        const int slept = 200 - poison->turns;
        (at_night ? nights : days).insert(slept);
        CHECK(game.tome.turn == ((at_night ? 151 : 50) + slept - 1) % 200 + 1);
        CHECK(camp.borak->hp == 20);
        CHECK(camp.borak->eternium == camp.borak->eternium_max(game.rules));
        CHECK(camp.nira->hp > 100 + slept);  // the worse it is, the faster
        CHECK(camp.nira->hp < 1000);
        CHECK(camp.nira->infos.age == slept);
        CHECK(camp.phrases() == Phrases{"camp.rested"});
        CHECK(std::get<std::int64_t>(camp.host.dialogs[0].text.values[0].value) == slept);
        CHECK(game.rest.turns_awake >= 95);
        CHECK(game.rest.turns_awake <= 105);
    }
    CHECK(*nights.begin() >= 57);
    CHECK(*nights.rbegin() <= 73);
    CHECK(nights.size() > 5);
    CHECK(*days.begin() >= 14);
    CHECK(*days.rbegin() <= 30);
}

TEST_CASE("the party has to be tired before it can sleep again") {
    Wilderness camp;
    Game& game = camp.game;
    game.rest.turns_awake = 2;
    const int turn = game.tome.turn;
    run(ors::core::camp(game));
    CHECK(camp.phrases() == Phrases{"camp.not_tired"});
    CHECK(std::get<std::int64_t>(camp.host.dialogs[0].text.values[0].value) == 2);
    CHECK(game.tome.turn == turn);
    run(pass_turn(game));
    run(pass_turn(game));
    CHECK(game.rest.turns_awake == 0);
    camp.host.clear();
    run(ors::core::camp(game));
    CHECK(camp.phrases() == Phrases{"camp.rested"});
    CHECK(game.rest.turns_awake == 0);  // the author has not set any interval
}

TEST_CASE("monsters look for the party on empty cells") {
    std::set<std::size_t> counts;
    int attacks = 0;
    for (std::uint32_t seed = 1; seed <= 60; ++seed) {
        CAPTURE(seed);
        Wilderness camp;
        Game& game = camp.game;
        game.random = vb::Random(seed);
        game.map->wander_hazard = 100;
        const std::size_t count = camp.attackers();
        counts.insert(count);
        if (count == 0) {
            CHECK(camp.phrases().empty());  // the original told about nobody
            continue;
        }
        ++attacks;
        CHECK(camp.phrases().front() == "camp.wanderers");
        CHECK(game.encounter->creatures[0]->name == "Rat");
        CHECK(game.encounter->creatures[0] != game.map->wandering_creatures[0]);
    }
    CHECK(attacks > 45);
    CHECK(*counts.rbegin() == 5);  // as many as the party has members and three more

    // The danger is a part of a hundred.
    attacks = 0;
    for (std::uint32_t seed = 1; seed <= 200; ++seed) {
        Wilderness camp;
        camp.game.random = vb::Random(seed);
        camp.game.map->wander_hazard = 30;
        attacks += camp.attackers() > 0 ? 1 : 0;
    }
    CHECK(attacks > 30);
    CHECK(attacks < 75);
}

TEST_CASE("where monsters do not come") {
    const auto attacks = [](auto prepare) {
        std::size_t total = 0;
        for (std::uint32_t seed = 1; seed <= 20; ++seed) {
            Wilderness camp;
            camp.game.random = vb::Random(seed);
            camp.game.map->wander_hazard = 100;
            prepare(camp);
            total += camp.attackers();
        }
        return total;
    };
    CHECK(attacks([](Wilderness&) {}) > 20);
    CHECK(attacks([](Wilderness& camp) { camp.game.map->wander_hazard = 0; }) == 0);
    CHECK(attacks([](Wilderness& camp) { camp.game.map->wandering_creatures.clear(); }) == 0);
    CHECK(attacks([](Wilderness& camp) { camp.game.encounter->name = "Meadow"; }) == 0);
    CHECK(attacks([](Wilderness& camp) { camp.game.walk.last_exit = camp.game.position(); }) == 0);
    CHECK(attacks([](Wilderness& camp) { camp.game.rules = {}; }) == 0);

    // Without a step they look for the party only once.
    Wilderness camp;
    camp.game.map->wander_hazard = 100;
    for (int i = 0; i < 20; ++i) {
        run(pass_turn(camp.game));
    }
    CHECK_FALSE(camp.game.in_combat());
}

TEST_CASE("monsters go on if nobody has died, otherwise they stay with the bodies") {
    for (const bool somebody_dies : {false, true}) {
        CAPTURE(somebody_dies);
        Wilderness camp;
        Game& game = camp.game;
        game.map->wander_hazard = 100;
        while (camp.attackers() < 2) {
            camp.win();
            game.encounter = std::make_shared<Encounter>();
            game.map->at(5, 6).encounter = 0;
        }
        const std::size_t count = game.encounter->creatures.size();
        if (somebody_dies) {
            run(apply_damage(game, game.encounter->creatures[0], 1000));
        }
        flee_from_battle(game);
        REQUIRE_FALSE(game.in_combat());
        const auto here = game.map->encounter_at(5, 6);
        CHECK((here != nullptr) == somebody_dies);
        if (here) {
            CHECK(here->creatures.size() == count - 1);
            CHECK(here->items.size() == 1);
            CHECK(here->creatures[0]->map_x == 5);
        } else {
            CHECK(game.encounter->creatures.empty());
        }
    }
}

TEST_CASE("a battle in the night") {
    int disturbed = 0;
    for (std::uint32_t seed = 1; seed <= 20; ++seed) {
        CAPTURE(seed);
        Wilderness camp;
        Game& game = camp.game;
        game.random = vb::Random(seed);
        game.map->wander_interval = 100;
        game.map->wander_hazard = 100;
        camp.borak->hp = 1;
        camp.walk();
        const int turn = game.tome.turn;
        run(ors::core::camp(game));
        CHECK(game.tome.turn >= turn + 14);  // the night has passed before the battle
        CHECK(camp.borak->hp > 10);
        if (!game.in_combat()) {
            CHECK(camp.phrases() == Phrases{"camp.rested"});
            continue;
        }
        ++disturbed;
        CHECK(game.rest.turns_awake >= 47);
        CHECK(game.rest.turns_awake <= 53);
        CHECK(camp.phrases() == Phrases{"camp.wanderers"});
        camp.host.clear();
        camp.win();
        CHECK(camp.phrases().back() == "camp.disturbed");
        CHECK_FALSE(game.rest.is_disturbed);
    }
    CHECK(disturbed > 10);
}

TEST_CASE("runes grow as the file of the world says") {
    Wilderness camp;
    Game& game = camp.game;
    std::array<int, 20> grown{};
    constexpr int turns = 20'000;
    for (int i = 0; i < turns; ++i) {
        game.map->runes.fill(0);
        run(pass_turn(game));
        for (std::size_t rune = 0; rune < grown.size(); ++rune) {
            grown[rune] += game.map->runes[rune];
        }
    }
    // One turn of ten brings runes at all.
    const auto percent = [&](std::size_t rune) { return grown[rune] * 1000.0 / turns; };
    for (const std::size_t rune : {0U, 4U, 8U, 12U}) {
        CHECK(percent(rune) == doctest::Approx(10).epsilon(0.2));
    }
    for (const std::size_t rune : {2U, 7U, 11U, 15U}) {
        CHECK(percent(rune) == doctest::Approx(30).epsilon(0.15));
    }
    for (const std::size_t rune : {1U, 3U, 16U, 19U}) {
        CHECK(percent(rune) == doctest::Approx(20).epsilon(0.15));
    }

    for (int i = 0; i < 2000; ++i) {
        run(pass_turn(game));
    }
    using Runes = std::array<int, 20>;
    CHECK(game.map->runes == Runes{1, 2, 3, 2, 1, 2, 2, 3, 1, 2, 2, 3, 1, 2, 2, 3, 2, 2, 2, 2});
}
