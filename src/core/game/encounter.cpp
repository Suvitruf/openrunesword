#include "core/game/encounter.h"

#include <algorithm>
#include <cstdint>
#include <map>
#include <string>
#include <utility>
#include <vector>

#include "core/game/battle.h"
#include "core/game/bodies.h"
#include "core/game/dialog.h"
#include "core/game/search.h"
#include "core/game/talk.h"
#include "core/game/themes.h"
#include "core/game/travel.h"
#include "core/game/turn.h"
#include "core/script/interpreter.h"
#include "core/text.h"

namespace ors::core {
namespace {

/// Who is here and can act.
struct Company {
    int count = 0;
    bool friendly = true;  // all of them
    bool aggressive = false;
};

Company look_at(const Encounter& encounter) {
    Company company;
    for (const CreaturePtr& creature : encounter.creatures) {
        if (creature->can_act()) {
            ++company.count;
            company.friendly = company.friendly && creature->is(Creature::Friendly);
            company.aggressive = company.aggressive || creature->is(Creature::Aggressive);
        }
    }
    return company;
}

/// What the author has written about the first visit, or about the later ones.
std::string text_of(const Encounter& encounter) {
    return encounter.is(Encounter::HaveEntered) ? std::string(part_of(encounter.second_entry, 1))
                                                : encounter.first_entry;
}

/// In 2.6.4 a friend may be so aggressive that nobody can ignore it.
bool insists_on_talk(const Encounter& encounter, const Company& company, const Ruleset& rules) {
    return rules.enemies_do_not_wait && company.count > 0 && company.friendly &&
           company.aggressive && encounter.is(Encounter::CanTalk);
}

/// Enemies attack without a question if the author says nothing about them. Dt_Main.frm:14184
///
/// When the party came for the first time, the original did once more what the player had chosen in
/// the last window, whatever that was. So it began a battle with aggressive ones, as its comment
/// promises, and said nothing about others. Here the player learns about them.
bool attack_at_once(const Encounter& encounter, const Company& company, const Ruleset& rules) {
    return rules.enemies_do_not_wait && company.count > 0 && !company.friendly &&
           encounter.is(Encounter::CanFight) && text_of(encounter).empty() &&
           (company.aggressive || encounter.is(Encounter::HaveEntered));
}

/// 2004:Dt_Main.frm:12444, Dt_Main.frm:14078
std::vector<Button> choices(const Encounter& encounter, const Company& company,
                            const Ruleset& rules) {
    const bool can_talk = encounter.is(Encounter::CanTalk);
    if (company.count == 0 || (company.friendly && !can_talk)) {
        return {Button::Done};
    }
    if (insists_on_talk(encounter, company, rules)) {
        return {Button::Talk};
    }
    if (company.friendly) {
        return {Button::Ignore, Button::Talk};
    }
    if (attack_at_once(encounter, company, rules)) {
        return {Button::Fight};
    }
    if (company.aggressive) {
        return can_talk ? std::vector{Button::Fight, Button::Talk} : std::vector{Button::Fight};
    }
    if (can_talk && encounter.is(Encounter::CanFlee)) {
        return {Button::Ignore, Button::Fight, Button::Flee, Button::Talk};
    }
    return {Button::Ignore, Button::Fight, can_talk ? Button::Talk : Button::Flee};
}

/// A phrase about everybody who is alive: "2 Rats and an Orc", by name. Among those who are ready
/// for a battle the original also counted friends, but it left out their names.
/// Dt_Main.frm:14142, Dt_Main.frm:5712
Message name_them(const Encounter& encounter, const char* phrase, bool only_enemies) {
    std::map<std::string, std::int64_t> kinds;
    for (const CreaturePtr& creature : encounter.creatures) {
        if (creature->is_alive() && !(only_enemies && creature->is(Creature::Friendly))) {
            ++kinds[creature->name];
        }
    }
    std::vector<Message> list;
    for (const auto& [name, count] : kinds) {
        list.push_back(Message::phrase(count == 1 ? "list.one" : "list.several",
                                       {{"name", name}, {"count", count}}));
    }
    return Message::phrase(phrase, {{"list", std::move(list)}});
}

/// What the player reads. Empty if there is nothing new to say.
/// 2004:Dt_Main.frm:12487, Dt_Main.frm:14120
Message describe(const Encounter& encounter, const Company& company, const Ruleset& rules) {
    const bool first_time = !encounter.is(Encounter::HaveEntered);
    const std::string text = text_of(encounter);
    if (!text.empty()) {
        // The generator has written it, so nobody could translate it beforehand.
        for (const bool several : {false, true}) {
            if (!encounter.creatures.empty() &&
                text == description_of(encounter.creatures[0]->name, several)) {
                return Message::phrase(several ? "encounter.some" : "encounter.somebody",
                                       {{"name", encounter.creatures[0]->name}});
            }
        }
        return Message::from_tome(text);
    }
    if (attack_at_once(encounter, company, rules)) {
        return name_them(encounter, first_time ? "encounter.enemies" : "encounter.enemies_again",
                         /*only_enemies=*/true);
    }
    const bool may_wait = rules.enemies_do_not_wait || !company.aggressive;
    if (company.count == 0 || (!first_time && may_wait)) {
        return {};
    }
    const auto count = static_cast<std::int64_t>(encounter.creatures.size());
    if (count > 1 && rules.enemies_do_not_wait) {
        return name_them(encounter, "encounter.company", /*only_enemies=*/false);
    }
    return Message::phrase(count == 1 ? "encounter.one" : "encounter.many",
                           {{"name", encounter.creatures[0]->name}, {"count", count}});
}

// 2004:Dt_Main.frm:12160
Task<> flee(Game& game) {
    if (game.random.below(100) < game.encounter->chance_to_flee) {
        go_to_cell(game, game.walk.retreat);
    } else {
        co_await tell(game, Message::phrase("encounter.no_escape"));
    }
}

}  // namespace

Task<bool> fire_on_visit(Game& game, Event event) {
    game.globals.creature_now = game.active;
    game.globals.item_now = game.active->item_in_hand();
    co_return co_await fire(game, game.encounter, event);
}

// Any trigger may move the party, so the encounter is looked up again every time.
Task<> enter_encounter(Game& game) {
    if (game.rules.party_minds_traps) {
        co_await remove_traps(game, /*only_place=*/true);
    }
    co_await fire_on_visit(game, Event::PreEnterEncounter);
    if (game.encounter->is(Encounter::GenerateUponEntry)) {
        make_encounter(game.random, game.rules, *game.map, *game.encounter);
    }
    if (game.rules.dead_become_bodies) {
        clear_the_dead(game);
    }
    co_await fire_on_visit(game, Event::PostStepEncounter);

    const Company company = look_at(*game.encounter);
    std::shared_ptr<Encounter> talks_in;  // null if the party does not want to talk
    Dialog dialog;
    if (!game.in_combat()) {  // otherwise a script has begun a battle
        dialog.text = describe(*game.encounter, company, game.rules);
        if (dialog.text.empty() && insists_on_talk(*game.encounter, company, game.rules)) {
            talks_in = game.encounter;
        }
    }
    if (!dialog.text.empty()) {
        const bool somebody = !game.encounter->creatures.empty();
        if (somebody) {
            dialog.speaker = game.encounter->creatures[0];
            dialog.buttons = choices(*game.encounter, company, game.rules);
        }
        const Answer answer = co_await game.host.show(std::move(dialog));
        switch (answer.button) {
            case Button::Talk: talks_in = game.encounter; break;
            case Button::Flee: co_await flee(game); break;
            case Button::Fight: co_await start_battle(game); break;
            case Button::Ignore: co_await fire_on_visit(game, Event::OnIgnore); break;
            default: break;
        }
        if (somebody && !game.in_combat()) {
            co_await finish_action(game);
        }
    }

    game.encounter->set(Encounter::HaveEntered, true);
    if (!co_await fire_on_visit(game, Event::PostEnterEncounter)) {
        game.walk.goal = game.position();
        stop_walking(game);
    }
    // The window of the original opened earlier, but the scripts above did not wait for it.
    if (talks_in == game.encounter && !game.in_combat()) {
        co_await talk(game);
    }
}

std::shared_ptr<Encounter> encounter_here(const Game& game) {
    auto here = game.map->encounter_at(game.tome.map_x, game.tome.map_y);
    return here ? here : std::make_shared<Encounter>();
}

Task<> set_active(Game& game, std::shared_ptr<Encounter> encounter, bool active) {
    if (encounter->is_active() == active) {
        co_return;
    }
    encounter->set_active(active);
    if (encounter->index == 0 || encounter_here(game)->index != encounter->index) {
        co_return;
    }
    if (active) {
        game.encounter = encounter_here(game);
        co_await enter_encounter(game);
    } else {
        game.encounter = std::make_shared<Encounter>();
    }
}

}  // namespace ors::core
