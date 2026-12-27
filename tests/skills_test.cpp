// The player raises skills and uses them.
#include "core/game/skills.h"

#include <doctest/doctest.h>

#include <memory>
#include <optional>
#include <string>
#include <variant>
#include <vector>

#include "core/game/sorcery.h"
#include "core/log.h"
#include "core/script/variables.h"
#include "core/world.h"
#include "test_host.h"

using namespace ors::core;
using namespace ors::tests;

namespace {

using Names = std::vector<std::string>;

struct Stage {
    TestHost host;
    GameFiles files{{}, [](const std::string&) { return std::optional<std::string>(); }};
    Game game{files, host, 1};
    CreaturePtr hero, victim;

    Stage() {
        game.map = std::make_shared<Map>();
        game.map->resize(3, 3);
        game.map->runes.fill(2);
        game.encounter = game.map->encounters.add();
        hero = add_hero(game.tome, "Nira");
        hero->hp = hero->hp_max = 20;
        hero->skill_points = 20;
        game.active = hero;
        victim = game.encounter->creatures.add();
        victim->name = "Goblin";
        victim->hp = 0;
        victim->family = 1;  // sentient
    }
    TriggerPtr add_skill(const char* name, Event event, int cost = 5, int points = 5) {
        const TriggerPtr trigger = add_sound(hero->triggers, event, name);
        trigger->set(Trigger::Skill, true);
        trigger->turns = cost;
        trigger->skill_points = points;
        return trigger;
    }
    static TriggerPtr add_spell(Collection<Trigger>& triggers, const char* name, Event event,
                                std::vector<int> runes, int flags = 0) {
        const TriggerPtr spell = triggers.add();
        spell->name = name;
        spell->type = static_cast<int>(event);
        Statement statement;
        statement.kind = static_cast<int>(Op::Runes);
        std::copy(runes.begin(), runes.end(), statement.b.begin());
        statement.b[6] = flags;
        spell->statements.push_back(statement);
        Statement sound;
        sound.kind = static_cast<int>(Op::PlaySound);
        sound.text = name;
        spell->statements.push_back(sound);
        return spell;
    }
    int runes_on_map() const {
        int count = 0;
        for (const int rune : game.map->runes) {
            count += rune;
        }
        return count;
    }
    std::string said() const { return host.dialogs.empty() ? "" : host.dialogs.back().text.text; }
};

Names names(const std::vector<Skill>& skills) {
    Names result;
    for (const Skill& skill : skills) {
        result.push_back((skill.owner ? skill.owner->name + "/" : "") + skill.trigger->name);
    }
    return result;
}

/// Says the number of the level that Post-RaiseSkill and Pre-RaiseSkill see.
void add_level_check(Trigger& skill, Event event) {
    const TriggerPtr check = skill.triggers.add();
    check->type = static_cast<int>(event);
    Statement speech;
    speech.kind = static_cast<int>(Op::DialogShow);
    speech.text = "DM|[CreatureNow.Name] [Global.SkillLevel]";
    check->statements.push_back(speech);
}

Names speeches(const TestHost& host) {
    Names result;
    for (const Dialog& dialog : host.dialogs) {
        result.push_back(fill_in(dialog.text.text, [&](std::string_view place) {
            for (const Message::Value& value : dialog.text.values) {
                if (value.name == place) {
                    const auto* number = std::get_if<std::int64_t>(&value.value);
                    return std::optional(number ? std::to_string(*number)
                                                : std::get<std::string>(value.value));
                }
            }
            return std::optional<std::string>();
        }));
    }
    return result;
}

}  // namespace

TEST_CASE("the list has skills first, then spells") {
    Stage world;
    Stage::add_spell(world.hero->triggers, "Light", Event::OnCast, {1});
    world.add_skill("Swimming", Event::None);
    const auto weakness = world.add_skill("Fear of Rats", Event::PreTurn, 0, 0);
    const auto school = world.add_skill("Fire Magic", Event::None);
    Stage::add_spell(school->triggers, "Fire Ball", Event::OnCastTarget, {5, 5});
    const auto innate = world.add_skill("Bite", Event::OnSkillTarget);
    innate->set(Trigger::Skill, false);
    add_sound(world.hero->triggers, Event::PostTurn, "Poison");

    const auto skills = skills_of(*world.hero);
    CHECK(names(skills) ==
          Names{"Swimming", "Fear of Rats", "Fire Magic", "Bite", "Light", "Fire Magic/Fire Ball"});
    CHECK_FALSE(is_usable(*skills[0].trigger));
    CHECK(is_usable(*innate));
    CHECK(is_usable(*skills[5].trigger));
    CHECK(level_of(*skills[0].trigger) == 1);
    CHECK_FALSE(level_of(*weakness));
    CHECK_FALSE(can_raise(*world.hero, *weakness));
    CHECK_FALSE(level_of(*skills[4].trigger));
}

TEST_CASE("points are spent and taken back until the window is closed") {
    Stage world;
    const auto skill = world.add_skill("Swimming", Event::None);
    add_level_check(*skill, Event::PreRaiseSkill);
    add_level_check(*skill, Event::PostRaiseSkill);
    begin_raising(*world.hero);
    CHECK_FALSE(can_lower(*skill));
    for (int i = 0; i < 6; ++i) {
        run(raise_skill(world.game, world.hero, skill));
    }
    CHECK(world.hero->skill_points == 0);  // four levels, there are no points for more
    CHECK(level_of(*skill) == 5);
    CHECK(speeches(world.host) == Names{"Nira 1", "Nira 2", "Nira 3", "Nira 4"});
    lower_skill(*world.hero, *skill);
    CHECK(level_of(*skill) == 4);
    CHECK(world.hero->skill_points == 5);

    world.host.clear();
    run(finish_raising(world.game, world.hero));
    CHECK(speeches(world.host) == Names{"Nira 2", "Nira 3", "Nira 4"});
    CHECK_FALSE(can_lower(*skill));
    run(finish_raising(world.game, world.hero));
    CHECK(world.host.dialogs.size() == 3);  // once for each level
}

TEST_CASE("a script may forbid to raise a skill") {
    Stage world;
    const auto skill = world.add_skill("Swimming", Event::None);
    make_fail(*add_sound(skill->triggers, Event::PreRaiseSkill, "no"));
    begin_raising(*world.hero);
    run(raise_skill(world.game, world.hero, skill));
    CHECK(world.host.sounds == Names{"no"});
    CHECK(level_of(*skill) == 1);
    CHECK(world.hero->skill_points == 20);
}

TEST_CASE("a skill is used by those who can act") {
    Stage world;
    const auto skill = world.add_skill("Hide", Event::OnSkillUse);
    run(use_skill(world.game, {skill}));
    CHECK(world.host.sounds == Names{"Hide"});
    CHECK(world.host.creature_choices.empty());

    world.host.clear();
    world.hero->set(Creature::Frozen, true);
    run(use_skill(world.game, {skill}));
    CHECK(world.host.sounds.empty());
    CHECK(world.said() == "skills.cannot_act");
}

TEST_CASE("a skill asks for a target, even for a dead one") {
    Stage world;
    const auto skill = world.add_skill("Healing", Event::OnSkillTarget);
    world.host.creature = [&](const std::vector<CreaturePtr>& list) {
        CHECK(list.size() == 2);
        return world.victim;
    };
    run(use_skill(world.game, {skill}));
    CHECK(world.game.globals.creature_target == world.victim);
    CHECK(world.host.sounds == Names{"Healing"});

    world.host.clear();
    world.host.creature = [](const auto&) { return CreaturePtr(); };
    run(use_skill(world.game, {skill}));
    CHECK(world.host.sounds.empty());

    // A portrait under the mouse is a target already.
    world.host.clear();
    run(use_skill(world.game, {skill}, world.hero));
    CHECK(world.host.creature_choices.empty());
    CHECK(world.game.globals.creature_target == world.hero);
    CHECK(world.host.sounds == Names{"Healing"});
}

TEST_CASE("a spell takes runes from the map") {
    Stage world;
    const auto spell = Stage::add_spell(world.hero->triggers, "Light", Event::OnCast, {3, 3, 7});
    run(use_skill(world.game, {spell}));
    CHECK(world.host.sounds == Names{"Light"});
    CHECK(world.runes_on_map() == 40 - 3);
    CHECK(world.game.map->runes[2] == 0);

    world.host.clear();
    run(use_skill(world.game, {spell}));
    CHECK(world.host.sounds.empty());
    REQUIRE(world.host.lines.size() == 1);
    CHECK(world.host.lines[0].text == "skills.no_runes");
    CHECK(world.runes_on_map() == 40 - 3);
}

TEST_CASE("a spell needs two equal runes") {
    Stage world;
    const auto spell = Stage::add_spell(world.hero->triggers, "Fire", Event::OnCast, {5, 5});
    world.game.map->runes[4] = 1;
    const int points = world.hero->action_points();
    run(use_skill(world.game, {spell}));
    CHECK(world.host.sounds.empty());
    REQUIRE(world.host.lines.size() == 1);
    CHECK(world.host.lines[0].text == "skills.no_runes");
    CHECK(world.game.map->runes[4] == 1);
    CHECK(world.hero->action_points() == points);

    world.game.map->runes[4] = 2;
    run(use_skill(world.game, {spell}));
    CHECK(world.host.sounds == Names{"Fire"});
    CHECK(world.game.map->runes[4] == 0);
}

TEST_CASE("the target may resist a spell with a vice") {
    Stage world;
    constexpr int may_save = 0x2;
    const auto spell =
        Stage::add_spell(world.hero->triggers, "Rage", Event::OnCastTarget, {1}, may_save);
    spell->set(Trigger::Wrath, true);
    world.host.creature = [&](const auto&) { return world.victim; };
    world.victim->wrath = 0;  // any throw is higher
    run(use_skill(world.game, {spell}));
    CHECK(world.said() == "vice.saved");
    CHECK(world.host.sounds.empty());
    CHECK(world.runes_on_map() == 40);
    CHECK(world.game.globals.save_style == 0);

    world.host.clear();
    world.victim->wrath = 20;
    run(use_skill(world.game, {spell}));
    CHECK(world.host.sounds == Names{"Rage"});
    CHECK(world.game.globals.save_style == 0);

    // A member under the right button does not resist.
    world.host.clear();
    world.hero->wrath = 0;
    run(use_skill(world.game, {spell}, world.hero));
    CHECK(world.host.sounds == Names{"Rage"});
}

TEST_CASE("the right button remembers one skill") {
    Stage world;
    const auto skill = world.add_skill("Hide", Event::OnSkillUse);
    const auto school = world.add_skill("Fire Magic", Event::None);
    const auto spell = Stage::add_spell(school->triggers, "Fire Ball", Event::OnCastTarget, {5});
    CHECK_FALSE(quick_skill(*world.hero));
    set_quick_skill(*world.hero, Skill{skill});
    CHECK(quick_skill(*world.hero) == Skill{skill});
    set_quick_skill(*world.hero, Skill{spell, school});
    CHECK(quick_skill(*world.hero) == Skill{spell, school});
    CHECK_FALSE(is_quick(*world.hero, {skill}));
    set_quick_skill(*world.hero, std::nullopt);
    CHECK_FALSE(quick_skill(*world.hero));
}

TEST_CASE("a real skill does what its description promises") {
    // "Special abilities in tumbling and jumping. +1 Agility each time you increase this Skill."
    const auto worlds = load_worlds(original_files());
    REQUIRE_FALSE(worlds.empty());
    Stage world;
    const auto hero = std::make_shared<Creature>(*worlds.front().kingdoms.front().character);
    TriggerPtr acrobatics;
    for (const Skill& skill : skills_of(*hero)) {
        if (skill.trigger->name == "Acrobatics") {
            acrobatics = skill.trigger;
        }
    }
    REQUIRE(acrobatics);
    const int agility = hero->agility;
    hero->skill_points = 60;
    begin_raising(*hero);
    run(raise_skill(world.game, hero, acrobatics));
    run(raise_skill(world.game, hero, acrobatics));
    CHECK(hero->agility == agility);
    run(finish_raising(world.game, hero));
    CHECK(hero->agility == agility + 2);
    CHECK(hero->skill_points == 60 - 2 * acrobatics->turns);
}

TEST_CASE("skills of the ready characters work on every level") {
    const GameFiles files = original_files();
    const auto worlds = load_worlds(files);
    REQUIRE_FALSE(worlds.empty());
    int raised = 0;
    int used = 0;
    for (const Kingdom& kingdom : worlds.front().kingdoms) {
        Stage world;
        world.game.tome.creatures.clear();
        const auto hero = std::make_shared<Creature>(*kingdom.character);
        world.game.tome.creatures.append(hero);
        world.game.active = world.hero = hero;
        world.host.creature = [](const auto& list) {
            return list.empty() ? nullptr : list.front();
        };
        CAPTURE(hero->name);
        for (const Skill& skill : skills_of(*hero)) {
            if (!level_of(*skill.trigger)) {
                continue;
            }
            CAPTURE(skill.trigger->name);
            hero->skill_points = 1000;
            begin_raising(*hero);
            for (int i = 0; i < 5; ++i) {
                run(raise_skill(world.game, hero, skill.trigger));
            }
            raised += *level_of(*skill.trigger) - skill.trigger->temp_skill / skill.trigger->turns;
            run(finish_raising(world.game, hero));
        }
        for (const Skill& skill : skills_of(*hero)) {
            CAPTURE(skill.trigger->name);
            hero->set_hp(hero->hp_max);
            hero->set(Creature::Frozen, false);
            world.game.map->runes.fill(9);
            run(use_skill(world.game, skill));
            used += is_usable(*skill.trigger) ? 1 : 0;
        }
    }
    MESSAGE("raised " << raised << " levels, used " << used << " skills and spells");
    CHECK(raised > 500);
    CHECK(used > 100);
}
