#include "core/game/food.h"

#include <algorithm>
#include <utility>

#include "core/game/combat.h"
#include "core/game/items.h"
#include "core/game/turn.h"

namespace ors::core {
namespace {

/// What food does, as a type of damage.
enum Taste : int {
    Plain = 1,
    Healing,
    Harmful,
    Restful,
    Tiring,
    Poisonous,
    Cursed,
    Unknown,  // nobody knows it before
};

/// The original wanted to add a random number, but that was always 0. Zero turns mean for ever, the
/// comment says so.
int turns_of_curse(int level) {
    if (level < 1 || level > 40) {
        return 0;
    }
    return level + (level <= 5 ? 5 : level <= 10 ? 20 : level <= 20 ? 50 : 100);
}

}  // namespace

bool is_eaten(const Item& item, const Ruleset& rules) {
    if (!rules.food_is_eaten || !item.is_family(ItemFamily::Food)) {
        return false;
    }
    const int taste = item.damage_type();
    const bool has_script =
        std::any_of(item.triggers.begin(), item.triggers.end(), [](const TriggerPtr& trigger) {
            return trigger->event() == Event::OnUseOnItem ||
                   trigger->event() == Event::OnUseOnCreature ||
                   trigger->event() == Event::OnUseInEncounter;
        });
    return taste > Plain || (taste == Plain && !has_script);
}

void eat(Game& game, ItemPtr food) {
    const CreaturePtr eater = game.active;
    if (food->damage_type() == Unknown) {
        food->set_damage_type(game.random.below(Unknown));
        food->damage = game.random.below(9);
    }
    int& points = game.globals.damage_roll;
    points = 0;
    if (food->damage > 0) {
        const Dice dice = Dice::from_code(food->damage - 1);
        points = dice.bonus;
        for (int i = 0; i < dice.count; ++i) {
            points += game.random.die(dice.sides);
        }
    }

    const char* phrase = "food.eaten";
    switch (food->damage_type()) {
        case Healing:
            eater->set_hp(eater->hp + points);
            phrase = "food.healing";
            break;
        case Harmful:
            eater->set_hp(eater->hp - points);
            phrase = "food.harmful";
            break;
        case Restful:
            eater->set_eternium(eater->eternium + points, game.rules);
            phrase = "food.restful";
            break;
        case Tiring:
            eater->set_eternium(eater->eternium - points, game.rules);
            phrase = "food.tiring";
            break;
        case Poisonous:
            eater->set_hp(eater->hp - points);
            add_ailment(*eater, "Poisoned food", food->min_level(), "Health", Trigger::Poison);
            phrase = "food.poisonous";
            break;
        case Cursed:
            add_ailment(*eater, "Cursed food", turns_of_curse(food->min_level()), "StrengthBonus",
                        Trigger::Curse);
            phrase = "food.cursed";
            break;
        default: break;
    }
    if (!food->take_one()) {
        remove_item(eater->items, food);
    }
    Message message = Message::phrase(phrase, {{"name", eater->name}, {"item", food->name}});
    if (game.in_combat()) {
        report(game, std::move(message));
    } else {
        game.host.show_brief(eater, std::move(message));
    }
}

}  // namespace ors::core
