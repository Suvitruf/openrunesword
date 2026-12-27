#include "core/game/combat.h"

#include <algorithm>
#include <numeric>
#include <string>
#include <utility>

#include "core/game/bodies.h"
#include "core/game/dialog.h"
#include "core/game/gear.h"
#include "core/game/items.h"
#include "core/model/names.h"
#include "core/script/interpreter.h"
#include "core/vb.h"

namespace ors::core {
namespace {

/// A part of the damage that armour or resistance takes away. A negative part is a weakness.
int percent_of(int damage, int percent) { return vb::floor(damage * (percent / 100.0)); }

Task<> play_death(Game& game, CreaturePtr target) {
    if (std::string own = target->take_sound(Creature::Sound::Die); !own.empty()) {
        co_await game.host.play_sound(std::move(own), false);
        co_return;
    }
    const char* const sound = !target->is(Creature::Friendly) ? "MonsDie"
                              : target->is(Creature::Male)    ? "PCDie"
                                                              : "PCDie2";
    co_await game.host.play_sound(sound, true);
}

/// The active creature gets a point for the enemy it has killed. Dt_Main.frm:1304
void count_death(Game& game, const CreaturePtr& target) {
    if (game.rules.dead_become_bodies) {
        remember_death(game, *target);
    }
    if (game.rules.deeds_are_counted && game.in_combat() && game.active != target) {
        ++game.active->record().kills;
        report(game, Message::phrase("combat.killed",
                                     {{"killer", game.active->name}, {"name", target->name}}));
    }
}

/// Which part of the body is hit, 0-7. A trigger may have chosen it, it counts from 1. The number
/// is not cleared before the next attack, so without one the next blow comes a part lower.
int choose_body_part(Game& game) {
    const int chosen = game.globals.armor_roll;
    return chosen > 0 ? std::min(chosen - 1, 7) : game.random.below(8);
}

void report_resistance(Game& game, int style, int percent) {
    if (percent < -200) {
        report(game, Message::phrase("combat.crippling_damage"));
    } else if (percent < -100) {
        report(game, Message::phrase("combat.triple_damage"));
    } else if (percent < 0) {
        report(game, Message::phrase("combat.double_damage"));
    } else if (percent > 0) {
        // The original could never say that somebody is immune, it checked that too late.
        const char* const key = percent >= 100 ? "combat.immune." : "combat.resists.";
        report(game, Message::phrase(key + std::to_string(style)));
    }
}

/// The player sees all numbers without the bonuses that nobody has discovered. When the dice seem
/// to be wrong because of them, somebody wonders. Dt_Main.frm:4610, Dt_Main.frm:4891
void explain_roll(Game& game, const Creature& target, bool hit) {
    const int roll = game.globals.attack_roll;
    const bool by_friend = game.active->is(Creature::Friendly);
    if (!hit && roll >= known_defense(target, game.rules)) {
        report(game, by_friend ? Message::phrase("battle.should_have_hit")
                               : Message::phrase("battle.lucky_me", {{"name", target.name}}));
    } else if (hit && by_friend &&
               roll - hidden_bonuses(*game.active, game.rules).attack < target.defense()) {
        report(game, Message::phrase("battle.lucky_hit"));
    }
}

}  // namespace

void report(Game& game, Message message) {
    Fighter* const fighter = game.battle ? game.battle->find(game.active) : nullptr;
    if (fighter != nullptr) {
        constexpr std::size_t most_lines = 8;
        std::vector<Message>& lines = fighter->lines;
        if (lines.size() == most_lines) {
            lines.erase(lines.begin());
        }
        lines.push_back(std::move(message));
    }
}

void show_line(Game& game, Message message) {
    if (game.in_combat()) {
        report(game, std::move(message));
    } else {
        game.host.show_line(message);
    }
}

Task<> apply_damage(Game& game, CreaturePtr target, int damage) {
    if (!target->is_alive()) {
        co_return;
    }
    Globals& globals = game.globals;
    globals.damage_roll = damage;
    co_await fire_with_items(game, target, Event::PreApplyDamage);

    target->set_hp(target->hp - globals.damage_roll);

    globals.creature_now = target;
    globals.item_now = target->item_in_hand();
    co_await fire(game, game.tome, Event::PostApplyDamage);
    co_await fire_with_items(game, target, Event::PostApplyDamage);
    if (!target->is_alive()) {
        co_await fire_with_items(game, target, Event::PreDeath);
    }
    if (!target->is_alive()) {
        count_death(game, target);
        co_await play_death(game, target);
        co_await fire_with_items(game, target, Event::PostDeath);
    }
}

Task<bool> roll_attack(Game& game, int style, int bonus) {
    Globals& globals = game.globals;
    globals.damage_style = style;
    globals.attack_roll = bonus + game.active->attack_bonus();
    globals.armor_roll = 0;
    globals.damage_roll = 0;
    if (game.battle) {
        game.battle->opponent = globals.creature_target;
        game.battle->dice = {};
    }

    co_await fire_with_items(game, globals.creature_target, Event::PreAttacked, game.active);
    co_await fire_with_items(game, game.active, Event::PreRollAttack);

    const int die = throw_dice(game, 1, 20).front();
    if (game.battle) {
        game.battle->dice.attack = die;
        game.battle->dice.attack_bonus = globals.attack_roll;
        co_await game.host.show_moment(Moment::AttackDie);
    }
    globals.attack_roll += die;

    co_await fire_with_items(game, game.active, Event::PostRollAttack);

    globals.creature_now = game.active;
    globals.item_now = game.active->item_in_hand();
    co_await fire(game, globals.creature_target, Event::PostAttacked);
    for (Cursor cursor(globals.creature_target->items); const ItemPtr item = cursor.next();) {
        if (item->is_ready()) {
            // The original asks the weapon of the target every time instead of the worn item.
            globals.creature_now = game.active;
            globals.item_now = globals.creature_target->item_in_hand();
            co_await fire(game, globals.item_now, Event::PostAttacked);
        }
    }

    const ItemPtr weapon = game.active->item_in_hand();
    if (globals.attack_roll == 1 && weapon->name != "Hand" &&
        game.random.die(20) > game.active->agility_now()) {
        co_await tell(game, Message::phrase("combat.fumble",
                                            {{"name", game.active->name}, {"item", weapon->name}}));
        co_await drop_item(game, game.active, weapon);
    }

    const bool hit = globals.attack_roll >= globals.creature_target->defense();
    if (game.rules.deeds_are_counted) {
        auto& record = game.active->record();
        ++(hit ? record.hits : record.misses);  // a miss of a player counted twice
    }
    explain_roll(game, *globals.creature_target, hit);
    if (!hit) {
        co_await game.host.play_sound("miss" + std::to_string(game.random.die(4)), true);
    }
    globals.item_now = game.active->item_in_hand();
    co_return hit;
}

Task<int> roll_damage(Game& game, DamageRoll roll) {
    Globals& globals = game.globals;
    if (!globals.creature_target->is_alive()) {
        co_return 0;
    }
    globals.damage_roll += game.active->damage_bonus + roll.bonus;
    if (game.active->item_in_hand()->min_range(game.rules) < 2) {
        globals.damage_roll += vb::fix((game.active->strength_now() - 10) / 3.0);
    }
    globals.damage_style = roll.style;
    if (game.battle) {
        game.battle->opponent = globals.creature_target;
    }

    if (roll.check_armor) {
        co_await fire_with_items(game, game.active, Event::PreRollArmorChit);
    }
    globals.armor_roll = choose_body_part(game);
    const auto part = static_cast<std::size_t>(globals.armor_roll);
    globals.hit_location = body_part_name(globals.creature_target->body[part].type);
    if (roll.check_armor) {
        co_await fire_with_items(game, game.active, Event::PostRollArmorChit);
    }

    co_await fire_with_items(game, game.active, Event::PreRollDamage);
    if (roll.dice) {
        const int bonus = globals.damage_roll + roll.dice->bonus;
        const auto dice = throw_dice(game, roll.dice->count, roll.dice->sides);
        if (game.battle) {
            game.battle->dice.sides = roll.dice->sides;
            game.battle->dice.damage = dice;
            game.battle->dice.damage_bonus = bonus;
            co_await game.host.show_moment(Moment::DamageDice);
        }
        globals.damage_roll = std::accumulate(dice.begin(), dice.end(), bonus);
    } else {
        globals.damage_roll = roll.number ? roll.number() : 0;
    }
    co_await fire_with_items(game, game.active, Event::PostRollDamage);

    // A trigger may have chosen another target.
    const CreaturePtr target = globals.creature_target;
    int& damage = globals.damage_roll;
    if (globals.attack_roll >= target->defense() * 2) {
        damage *= 2;
        report(game, Message::phrase("combat.great_hit"));
    }
    if (roll.style >= 1 && roll.style <= 8) {
        const int percent = target->damage_resistance(roll.style);
        damage -= percent_of(damage, percent);
        report_resistance(game, roll.style, percent);
    }
    if (roll.check_armor && damage > 0) {
        const int percent = target->body_resistance_with_armor(globals.armor_roll);
        if (percent > 0) {
            const int absorbed = percent_of(damage, percent);
            damage -= absorbed;
            report(game, Message::phrase("combat.armor_absorbs", {{"damage", absorbed}}));
        }
    }
    damage = std::max(damage, 0);
    const int type = target->body[static_cast<std::size_t>(globals.armor_roll)].type;
    constexpr int last_type = 10;
    const bool names_part = roll.check_armor && type >= 0 && type <= last_type;
    const int seen = std::max(damage - hidden_bonuses(*game.active, game.rules).damage, 0);
    report(game,
           Message::phrase(names_part ? "combat.hit_part." + std::to_string(type) : "combat.hit",
                           {{"damage", seen}}));

    if (damage > 0) {
        const std::string sound = target->take_sound(Creature::Sound::Hit);
        co_await game.host.play_sound(sound.empty() ? "hit" : sound, true);
        co_await apply_damage(game, target, damage);
    } else {
        co_await game.host.play_sound("armor", true);
    }
    if (game.rules.deeds_are_counted) {
        int& record = game.active->record().record_damage;
        record = std::max(record, globals.damage_roll);
    }
    co_return globals.damage_roll;
}

}  // namespace ors::core
