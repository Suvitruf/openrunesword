#include "core/game/examine.h"

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdlib>
#include <iterator>
#include <optional>
#include <utility>
#include <vector>

#include "core/game/bodies.h"
#include "core/game/combat.h"
#include "core/game/dialog.h"
#include "core/game/gear.h"
#include "core/game/inventory.h"
#include "core/game/locks.h"
#include "core/game/search.h"
#include "core/game/turn.h"
#include "core/script/interpreter.h"

namespace ors::core {
namespace {

constexpr const char* damaged = "Damaged ";

/// By Item::Wear: on the body, on the head...
constexpr std::array armor_phrases{
    "item.on_body", "item.on_head", "item.on_hand", "item.on_wrist", "item.on_back",
    "item.on_arm",  "item.on_feet", "item.on_neck", "item.on_waist", "item.on_finger"};

bool is_locked(const Item& item) {
    return item.is_family(ItemFamily::Locked) || item.is_family(ItemFamily::JammedShut);
}

/// Nothing for a container: it opens at once. A description may be empty, but without its window
/// the thing could not be used. 2004:Dt_Main.frm:9022
std::optional<Message> describe(const Game& game, const Item& item) {
    if (const CreaturePtr dead = find_dead_in(item)) {
        return describe_body(*dead);
    }
    if (item.is(Item::UseDescription)) {
        return Message::from_tome(item.comments);
    }
    if (item.wear_type() < Item::OneHand) {
        return Message::phrase(armor_phrases[static_cast<std::size_t>(item.wear_type())],
                               {{"item", item.title()}, {"percent", item.resistance}});
    }
    if (item.damage > 0) {
        const bool two_hands = item.wear_type() == Item::TwoHands;
        return Message::phrase(
            two_hands ? "item.damage_two_hands" : "item.damage",
            {{"item", item.name}, {"dice", Dice::from_code(item.damage - 1).text()}});
    }
    if (item.capacity == 0) {
        return Message::phrase("item.nothing_unusual",
                               {{"name", game.active->name}, {"item", item.title()}});
    }
    return std::nullopt;
}

/// Everything that the active creature sees, sentence by sentence. What it does not understand yet
/// stays unknown. Dt_Main.frm:10671
std::vector<Message> describe_closely(const Game& game, const Item& item) {
    const Creature& me = *game.active;
    const bool understands = item.is_examined() || me.level >= item.min_level();
    std::vector<Message> lines;
    const auto add = [&](const char* phrase, std::vector<Message::Value> more = {}) {
        more.push_back({"item", item.title()});
        more.push_back({"name", me.name});
        more.push_back({"size", std::vector{Message::phrase(size_phrase(item.size()))}});
        lines.push_back(Message::phrase(phrase, std::move(more)));
    };

    if (const CreaturePtr dead = find_dead_in(item)) {
        lines.push_back(describe_body(*dead));
        return lines;
    }
    if (item.is(Item::UseDescription) && !item.comments.empty()) {
        lines.push_back(Message::from_tome(item.comments));
    }
    if (item.wear_type() < Item::OneHand) {
        constexpr std::array unknown_armor{
            "item.worn_on_body",  "item.worn_on_head",  "item.worn_on_hand", "item.worn_on_wrist",
            "item.worn_on_back",  "item.worn_on_arm",   "item.worn_on_feet", "item.worn_on_neck",
            "item.worn_on_waist", "item.worn_on_finger"};
        const auto place = static_cast<std::size_t>(item.wear_type());
        add(understands ? armor_phrases[place] : unknown_armor[place],
            {{"percent", item.resistance}});
        if (item.fits_everybody() && item.size() != BodySize::Medium) {
            add("item.fits_everybody");
        }
    } else if (item.is_family(ItemFamily::Food)) {
        add("item.food");
    } else if (item.damage > 0) {
        const bool two_hands = item.wear_type() == Item::TwoHands;
        if (understands) {
            add(two_hands ? "item.damage_two_hands" : "item.damage",
                {{"dice", Dice::from_code(item.damage - 1).text()}});
        } else if (two_hands) {
            add("item.two_hands");
        }
    }
    if (item.capacity > 0) {
        add("item.stores");
    }

    struct Bonus {
        int points;
        const char* good;
        const char* bad;
    };
    const std::array bonuses{Bonus{item.damage_bonus, "item.damage_bonus", "item.damage_penalty"},
                             Bonus{item.attack_bonus, "item.attack_bonus", "item.attack_penalty"},
                             Bonus{item.defense, "item.defense_bonus", "item.defense_penalty"}};
    bool feels_more = false;
    for (const Bonus& bonus : bonuses) {
        if (bonus.points == 0) {
            continue;
        }
        if (knows_bonus(me, item, bonus.points)) {
            add(bonus.points > 0 ? bonus.good : bonus.bad, {{"points", std::abs(bonus.points)}});
        } else {
            feels_more = true;
        }
    }
    if (!understands) {
        add("item.unknown");
    } else if (feels_more) {
        add("item.more_to_discover");
    }
    if (lines.empty()) {
        add("item.nothing_unusual");
    }
    return lines;
}

/// The first look at a chest may set off its trap, and in a battle it takes the turn. The original
/// asked before the first look at anything, but only containers of all tomes have traps, and most
/// things nobody has ever examined. In a battle it did not ask at all. Dt_Main.frm:1951
Task<bool> dares_to_look(Game& game, ItemPtr item) {
    const CreaturePtr creature = game.active;
    const bool fights = game.in_combat();
    if (!game.rules.things_have_limits || item->is_examined() || find_dead_in(*item) ||
        (!fights && item->capacity == 0)) {
        co_return true;
    }
    Dialog question;
    question.text = Message::phrase(fights ? "item.examine_in_battle" : "item.may_be_trapped",
                                    {{"item", item->title()}, {"name", creature->name}});
    question.buttons = {Button::Yes, Button::No};
    const Answer answer = co_await game.host.show(std::move(question));
    if (answer.button != Button::Yes) {
        co_return false;
    }
    if (fights) {
        creature->set_action_points(0);
        add_ailment(*creature, "Examine item penalty", item->min_level() + 1, "DefenseBonus");
    }
    co_return true;
}

/// Force breaks some of the things inside. If the container itself is damaged, the original went
/// on and on breaking what it had just broken. 2004:Dt_Main.frm:9112
void damage_contents(Game& game, Item& container) {
    const bool broken_before = container.name.starts_with(damaged);
    const auto break_item = [](Item& item) {
        item.value = 1;
        item.name = damaged + item.name;
    };
    for (const ItemPtr& item : container.items.snapshot()) {
        if (broken_before) {
            container.items.remove(item);
            container.items.add()->name = "Damaged Junk";
        } else if (item->is_family(ItemFamily::Fragile)) {
            if (game.random.below(100) < 50) {
                break_item(*item);
            }
        } else if (!item->is_family(ItemFamily::Durable) && !item->is_money()) {
            if (game.random.below(100) < 10) {
                break_item(*item);
            }
        }
    }
}

/// 2004:Dt_Main.frm:9064
Task<> unlock(Game& game, ItemPtr item) {
    const auto report = [&](const char* phrase) {
        return tell(game,
                    Message::phrase(phrase, {{"name", game.active->name}, {"item", item->name}}));
    };
    const auto unlocked = [&] { item->family = static_cast<int>(ItemFamily::None); };

    if (const ItemPtr key = find_key(game, Lock::Container, item->keys())) {
        unlocked();
        co_await tell(game, Message::phrase("lock.key", {{"name", game.active->name},
                                                         {"item", item->name},
                                                         {"key", key->name}}));
        co_return;
    }

    game.globals.item_target = item;
    co_await ask_skills(game, item->is_family(ItemFamily::JammedShut) ? -100 : 0);
    game.globals.item_now = item;
    co_await fire(game, item, Event::PreUnlock);
    const int chance = game.globals.pick_lock_chance;

    Dialog question;
    question.text = Message::phrase("lock.locked", {{"item", item->name}});
    question.buttons = chance > 0 ? std::vector{Button::Bash, Button::Pick, Button::Done}
                                  : std::vector{Button::Bash, Button::Done};
    const Answer answer = co_await game.host.show(std::move(question));
    if (answer.button == Button::Bash) {
        damage_contents(game, *item);
        if (game.random.below(100) < game.active->strength_now() * 2) {
            co_await report("lock.bashed");
            unlocked();
        } else {
            co_await report("lock.not_bashed");
        }
    } else if (answer.button == Button::Pick) {
        if (game.random.below(100) < chance) {
            co_await report("lock.picked");
            unlocked();
        } else if (game.random.below(100) > chance) {
            co_await report("lock.jammed");
            item->family = static_cast<int>(ItemFamily::JammedShut);
        } else {
            co_await report("lock.not_picked");
        }
    }
}

/// The window of a thing. True if it is a container, which opens after that.
Task<bool> look(Game& game, ItemPtr item, bool can_use) {
    if (std::optional<Message> description = describe(game, *item)) {
        Dialog dialog;
        dialog.item = item;
        dialog.text = std::move(*description);
        if (can_use) {
            dialog.buttons = {item->count > 1 ? Button::Split : Button::Use, Button::Done};
        }
        const Answer answer = co_await game.host.show(std::move(dialog));
        if (answer.button == Button::Use || answer.button == Button::Split) {
            game.host.show_map();
            co_await use_item(game, item);
        }
    }
    co_return item->capacity > 0;
}

/// The same by the rules of 2.6.4: a container on the ground opens without a window, and one in the
/// bag only if the player uses it. A pile can be used and divided. modDialog.bas:898
Task<bool> look_closely(Game& game, ItemPtr item, bool can_use) {
    const bool is_container = item->capacity > 0;
    if (is_container && !can_use) {
        co_return true;
    }
    std::vector<Message> lines = describe_closely(game, *item);
    Dialog dialog;
    dialog.item = item;
    dialog.size_matters = true;
    dialog.text = std::move(lines.front());
    dialog.notes.assign(std::next(lines.begin()), lines.end());
    if (can_use) {
        const bool has_use =
            item->count == 1 || !item->triggers.empty() || item->is_family(ItemFamily::Food);
        dialog.buttons = has_use ? std::vector{Button::Use} : std::vector<Button>{};
        if (item->count > 1) {
            dialog.buttons.push_back(Button::Split);
        }
        dialog.buttons.push_back(Button::Done);
    }
    const Answer answer = co_await game.host.show(std::move(dialog));
    if (answer.button == Button::Split) {
        co_await split_pile(game, item);
    } else if (answer.button == Button::Use) {
        if (!is_container) {
            game.host.show_map();
        }
        co_await use_item(game, item);
        co_return is_container;
    }
    co_return false;
}

}  // namespace

Task<bool> examine_item(Game& game, ItemPtr item, bool can_use) {
    const CreaturePtr creature = game.active;
    const auto remember = [&] {
        game.globals.creature_now = creature;
        game.globals.item_now = item;
    };
    if (!co_await dares_to_look(game, item)) {
        co_return false;
    }
    if (game.rules.party_minds_traps) {
        co_await remove_traps(game);
    }
    remember();
    co_await fire(game, creature, Event::PreExamine);
    remember();
    if (!co_await fire(game, item, Event::PreExamine)) {
        co_return false;
    }

    const bool opens = game.rules.things_have_limits ? co_await look_closely(game, item, can_use)
                                                     : co_await look(game, item, can_use);
    bool open = false;
    if (opens) {
        if (is_locked(*item)) {
            co_await unlock(game, item);
        }
        open = !is_locked(*item) && co_await fire(game, item, Event::PreOpen);
    }
    if (game.rules.things_have_limits) {
        // Dt_Main.frm:10860
        const int secrets = std::max(std::abs(item->attack_bonus), std::abs(item->defense));
        item->set_examined(item->is_examined() || creature->level >= item->min_level() + secrets);
    }
    remember();
    co_await fire(game, item, Event::PostExamine);
    remember();
    co_await fire(game, creature, Event::PostExamine);
    co_return open;
}

}  // namespace ors::core
