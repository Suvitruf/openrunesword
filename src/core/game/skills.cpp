#include "core/game/skills.h"

#include <algorithm>

#include "core/game/battle.h"
#include "core/game/combat.h"
#include "core/game/dialog.h"
#include "core/game/sorcery.h"
#include "core/game/targets.h"
#include "core/script/interpreter.h"

namespace ors::core {
namespace {

/// The player points at the target before the skill begins.
bool needs_target(const Trigger& trigger) {
    return trigger.event() == Event::OnSkillTarget || trigger.event() == Event::OnCastTarget;
}

Task<> run_skill(Game& game, TriggerPtr trigger) {
    game.globals.creature_now = game.active;
    game.globals.item_now = game.active->item_in_hand();
    co_await fire_trigger(game, triggers_of(game.active), trigger);
}

Task<> cast_spell(Game& game, TriggerPtr spell, bool target_may_save) {
    const auto statement = runes_of(*spell);
    if (!statement) {
        co_await run_skill(game, spell);
        co_return;
    }
    if (target_may_save && spell->event() == Event::OnCastTarget) {
        constexpr int may_save = 0x2;
        game.globals.save_style = has_bit(statement->b[6], may_save) ? spell->style : 0;
        const bool saved = co_await resists(game, game.globals.creature_target);
        // The original did not clear it, and the next target of any script could resist.
        game.globals.save_style = 0;
        if (saved) {
            co_return;
        }
    }
    if (Fighter* const fighter = game.battle ? game.battle->find(game.active) : nullptr) {
        // The original remembered only a target of the right button of the mouse.
        fighter->spell_target =
            spell->event() == Event::OnCastTarget ? game.globals.creature_target : nullptr;
    }
    Runes runes{};
    std::copy_n(statement->b.begin(), runes.size(), runes.begin());
    if (can_take_runes(game, *game.active, runes) == RuneResult::Taken) {
        co_await take_runes(game, game.active, runes);
    } else {
        show_line(game, Message::phrase("skills.no_runes"));
    }
}

}  // namespace

bool is_usable(const Trigger& trigger) {
    return is_spell(trigger) || trigger.event() == Event::OnSkillUse ||
           trigger.event() == Event::OnSkillTarget;
}

bool is_spell(const Trigger& trigger) {
    return trigger.event() == Event::OnCast || trigger.event() == Event::OnCastTarget;
}

std::vector<Skill> skills_of(const Creature& creature) {
    const auto is_skill = [](const Trigger& trigger) {
        return trigger.is(Trigger::Skill) || trigger.event() == Event::OnSkillUse ||
               trigger.event() == Event::OnSkillTarget;
    };
    std::vector<Skill> result;
    for (const TriggerPtr& trigger : creature.triggers) {
        if (is_skill(*trigger)) {
            result.push_back({trigger});
        }
    }
    for (const TriggerPtr& trigger : creature.triggers) {
        if (!is_skill(*trigger) && is_spell(*trigger)) {
            result.push_back({trigger});
        }
        if (trigger->is(Trigger::Skill)) {
            for (const TriggerPtr& inner : trigger->triggers) {
                if (is_spell(*inner)) {
                    result.push_back({inner, trigger});
                }
            }
        }
    }
    return result;
}

std::optional<int> level_of(const Trigger& trigger) {
    if (is_spell(trigger) || trigger.turns <= 0) {
        return std::nullopt;
    }
    return trigger.skill_points / trigger.turns;
}

std::optional<Statement> runes_of(const Trigger& spell) {
    const auto& statements = spell.statements;
    const auto runes = std::find_if(statements.begin(), statements.end(),
                                    [](const Statement& s) { return s.op() == Op::Runes; });
    return runes == statements.end() ? std::nullopt : std::optional(*runes);
}

void begin_raising(Creature& creature) {
    for (const TriggerPtr& trigger : creature.triggers) {
        trigger->temp_skill = trigger->skill_points;
    }
}

bool can_raise(const Creature& creature, const Trigger& trigger) {
    return level_of(trigger) && creature.skill_points >= trigger.turns;
}

bool can_lower(const Trigger& trigger) {
    return level_of(trigger) && trigger.skill_points - trigger.turns >= trigger.temp_skill;
}

Task<> raise_skill(Game& game, CreaturePtr creature, TriggerPtr trigger) {
    if (!can_raise(*creature, *trigger)) {
        co_return;
    }
    game.globals.creature_now = creature;
    game.globals.skill_level = *level_of(*trigger);
    if (co_await fire(game, trigger, Event::PreRaiseSkill) && can_raise(*creature, *trigger)) {
        trigger->skill_points += trigger->turns;
        creature->skill_points -= trigger->turns;
    }
}

void lower_skill(Creature& creature, Trigger& trigger) {
    if (can_lower(trigger)) {
        trigger.skill_points -= trigger.turns;
        creature.skill_points += trigger.turns;
    }
}

Task<> finish_raising(Game& game, CreaturePtr creature) {
    for (Cursor cursor(creature->triggers); const TriggerPtr trigger = cursor.next();) {
        if (!trigger->is(Trigger::Skill) || !level_of(*trigger) ||
            trigger->skill_points <= trigger->temp_skill) {
            continue;
        }
        const int before = trigger->temp_skill / trigger->turns;
        const int after = *level_of(*trigger);
        trigger->temp_skill = trigger->skill_points;
        for (int level = before + 1; level <= after; ++level) {
            game.globals.skill_level = level;
            game.globals.creature_now = creature;
            co_await fire(game, trigger, Event::PostRaiseSkill);
        }
    }
}

Task<> use_skill(Game& game, Skill skill, CreaturePtr target) {
    if (!game.active->can_act()) {
        co_await tell(game, Message::phrase("skills.cannot_act", {{"name", game.active->name}}));
        co_return;
    }
    const TriggerPtr trigger = skill.trigger;
    const bool chooses = !target && needs_target(*trigger);
    if (chooses) {
        constexpr int anywhere = 99;
        target = co_await target_creature(game, anywhere, TargetKind::Anybody, true);
        if (!target) {
            co_return;
        }
    }
    if (target) {
        game.globals.creature_target = target;
    }
    if (is_spell(*trigger)) {
        co_await cast_spell(game, trigger, chooses);
    } else if (is_usable(*trigger)) {
        co_await run_skill(game, trigger);
    }
    co_await finish_battle_action(game);
}

// The creature remembers the numbers of triggers: of the skill and of the spell inside it. A saved
// game and the original have them in the same order. 2004:Dt_Main.frm:7926
std::optional<Skill> quick_skill(const Creature& creature) {
    for (const Skill& skill : skills_of(creature)) {
        if (is_quick(creature, skill)) {
            return skill;
        }
    }
    return std::nullopt;
}

bool is_quick(const Creature& creature, const Skill& skill) {
    return creature.combat_action1 == skill.trigger->index &&
           creature.combat_action2 == (skill.owner ? skill.owner->index : 0);
}

void set_quick_skill(Creature& creature, const std::optional<Skill>& skill) {
    creature.combat_action1 = skill ? skill->trigger->index : 0;
    creature.combat_action2 = skill && skill->owner ? skill->owner->index : 0;
}

}  // namespace ors::core
