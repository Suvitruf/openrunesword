#include "core/game/inventory.h"

#include <algorithm>
#include <array>

#include "core/game/dialog.h"
#include "core/game/doors.h"
#include "core/game/food.h"
#include "core/game/gear.h"
#include "core/game/items.h"
#include "core/game/place.h"
#include "core/game/targets.h"
#include "core/script/interpreter.h"
#include "core/text.h"

namespace ors::core {
namespace {

/// The original counted a thing twice if the creature carried it already.
Task<bool> can_carry(Game& game, CreaturePtr receiver, ItemPtr item) {
    if (receiver->items.contains(item)) {
        co_return true;
    }
    const int weight = receiver->weight(item.get()) + item->weight();
    const int bulk = receiver->bulk(item.get()) + item->bulk();
    if (weight <= receiver->weight_max() && bulk <= receiver->bulk_max(game.rules)) {
        co_return true;
    }
    co_await tell(
        game, Message::phrase(weight > receiver->weight_max() ? "item.too_heavy" : "item.too_bulky",
                              {{"item", item->title()}, {"name", receiver->name}}));
    co_return false;
}

/// Whether a thing goes into a container that is open or lies there. The original of 2.6.4 did not
/// look at chests on the ground, but it said of a sword that a spear does not fit in it.
/// Dt_Main.frm:4030
Task<bool> fits_into(Game& game, ItemPtr container, ItemPtr item) {
    const bool is_too_big = game.rules.things_have_limits && item->size() > container->size();
    if (!is_too_big && container->contents() + item->bulk() <= container->capacity) {
        co_return true;
    }
    co_await tell(game,
                  Message::phrase(is_too_big ? "item.too_big" : "item.does_not_fit",
                                  {{"item", item->title()}, {"container", container->title()}}));
    co_return false;
}

/// Whether somebody has to ask about weight and bulk. In 2004 a friend took everything, in
/// 2.6.4 it is the other way round: whoever takes a thing with its own hands has no limits, but it
/// slows the whole party down. Dt_Main.frm:4001
bool has_to_be_carried(const Game& game, const ItemMove& move) {
    if (game.rules.agility_limits_bulk) {
        return move.receiver != move.owner &&
               (move.to == ItemList::Bag || move.to == ItemList::Friend);
    }
    return move.to == ItemList::Bag;
}

bool reacts_to(const Collection<Trigger>& triggers, Event event) {
    return std::any_of(triggers.begin(), triggers.end(),
                       [&](const TriggerPtr& trigger) { return trigger->event() == event; });
}

/// Scripts turn two things into something else. False if they have nothing to say about it.
/// 2004:Dt_Main.frm:3324
Task<bool> combine(Game& game, CreaturePtr creature, ItemPtr item, ItemPtr onto) {
    constexpr std::array events{Event::PreCombine, Event::OnCombine, Event::PostCombine};
    if (std::none_of(events.begin(), events.end(), [&](Event event) {
            return reacts_to(item->triggers, event) || reacts_to(onto->triggers, event);
        })) {
        co_return false;
    }
    const ItemPtr copy = creature->items.add();
    copy->copy_from(*item);
    const auto fire_one = [&](ItemPtr now, ItemPtr target, Event event) -> Task<bool> {
        game.globals.creature_now = creature;
        game.globals.item_now = now;
        game.globals.item_target = target;
        co_return co_await fire(game, now, event);
    };
    const bool item_agrees = co_await fire_one(copy, onto, Event::PreCombine);
    const bool other_agrees = co_await fire_one(onto, copy, Event::PreCombine);
    if (item_agrees && other_agrees) {
        co_await fire_one(copy, onto, Event::OnCombine);
        if (co_await fire_one(onto, copy, Event::OnCombine)) {  // only the second one counts
            co_await fire_one(copy, onto, Event::PostCombine);
            co_await fire_one(onto, copy, Event::PostCombine);
        }
    }
    co_return true;
}

/// The original never told the item about it, and two parts of The Hunt could not be won.
Task<> after_taking(Game& game, const ItemMove& move, ItemPtr new_item, bool joined_pile) {
    const auto remember = [&] {
        game.globals.creature_now = move.receiver;
        game.globals.creature_target = move.receiver;
        game.globals.item_now = new_item;
    };
    if (move.searching) {
        remember();
        co_await fire(game, game.encounter, Event::PostTake);
    }
    remember();
    // A pile does not get the scripts of what joins it.
    co_await fire(game, joined_pile ? move.item : new_item, Event::PostTake);
}

/// The active creature asks for a target unless the script does it. 2004:Dt_Main.frm:2706
Task<> use_on_creature(Game& game, ItemPtr item) {
    for (Cursor cursor(item->triggers); const TriggerPtr trigger = cursor.next();) {
        if (trigger->event() != Event::OnUseOnCreature) {
            continue;
        }
        const bool asks_itself =
            std::any_of(trigger->statements.begin(), trigger->statements.end(),
                        [](const Statement& s) { return s.op() == Op::TargetCreature; });
        if (!asks_itself) {
            constexpr int range = 2;
            const CreaturePtr target =
                co_await target_creature(game, range, TargetKind::Anybody, false);
            if (!target) {
                continue;
            }
            game.globals.creature_target = target;
        }
        if (co_await fire_trigger(game, triggers_of(item), trigger)) {
            co_await fire(game, game.globals.creature_target, Event::PostUseOnCreature);
        }
    }
}

}  // namespace

Task<bool> move_item(Game& game, ItemMove move) {
    const ItemPtr& item = move.item;
    const bool goes_to_somebody = move.to != ItemList::Ground && move.to != ItemList::Container;
    if (game.rules.things_have_limits && goes_to_somebody && !move.receiver->is_alive()) {
        co_await tell(game,
                      Message::phrase("item.dead_cannot_take", {{"name", move.receiver->name}}));
        co_return false;  // Dt_Main.frm:3954
    }
    // Together with an open container that lies in it, a thing would vanish.
    if (item == move.container || (move.container && has_item(item->items, *move.container))) {
        co_return false;
    }
    if (move.from == move.to && move.to != ItemList::Worn && (!move.onto || move.onto == item)) {
        item->inventory_spot = move.spot;
        co_return true;
    }
    item->inventory_spot = 0;

    Globals& globals = game.globals;
    if (move.searching) {
        item->set_ready(false);
        globals.creature_target = move.receiver;
        globals.creature_now = move.receiver;
        globals.item_now = item;  // the original left the weapon here
        if (!co_await fire(game, game.encounter, Event::PreTake) ||
            !co_await fire(game, item, Event::PreTake)) {
            co_return false;
        }
    }
    // The original did not ask the item if it was given to a friend.
    const bool stays = move.to == ItemList::Bag && move.receiver == move.owner;
    if (move.from == ItemList::Worn && !co_await unready_item(game, move.owner, item, stays)) {
        co_return false;
    }
    if (move.to == ItemList::Worn) {
        co_return co_await ready_item(game, move.receiver, item);
    }
    if (has_to_be_carried(game, move) && !co_await can_carry(game, move.receiver, item)) {
        co_return false;
    }
    const bool into_container = move.onto && move.onto->capacity > 0;
    if (into_container && !co_await fits_into(game, move.onto, item)) {
        co_return false;
    }
    if (move.onto && move.onto == move.container) {
        co_return false;
    }
    // In 2004 an open one took everything.
    if (game.rules.things_have_limits && !into_container && move.to == ItemList::Container &&
        move.from != ItemList::Container && !co_await fits_into(game, move.container, item)) {
        co_return false;
    }

    const auto list = [&](ItemList which, const CreaturePtr& creature) -> Collection<Item>& {
        switch (which) {
            case ItemList::Container: return move.container->items;
            case ItemList::Ground: return game.encounter->items;
            default: return creature->items;
        }
    };
    if (!list(move.from, move.owner).remove(item)) {
        co_return false;  // a script has taken it away
    }
    if (move.to == ItemList::Ground) {
        ensure_encounter(game);  // the original lost the thing if there was none
    }
    if (move.onto && !into_container && co_await combine(game, move.receiver, item, move.onto)) {
        co_return true;
    }
    Collection<Item>& items = into_container ? move.onto->items : list(move.to, move.receiver);
    const ItemPtr pile = add_to_pile(items, *item);
    const ItemPtr new_item = pile ? pile : items.add();
    if (!pile) {
        new_item->copy_from(*item);
    }
    if (move.to == ItemList::Ground) {
        place_new_items(game, *game.encounter);
    } else if (move.from == ItemList::Ground || move.from == ItemList::Container) {
        if (!into_container && move.to != ItemList::Container) {
            co_await after_taking(game, move, new_item, pile != nullptr);
        }
    }
    co_return true;
}

ItemPtr add_to_pile(Collection<Item>& items, const Item& item) {
    if (!item.is(Item::CanCombine)) {
        return nullptr;
    }
    constexpr int limit = 32700;
    // Letter case does not matter for coins of 2.6.x, and those of 2004 are always written in the
    // same way. Dt_Main.frm:3873
    const auto is_the_same = [&](const Item& other) {
        return other.name == item.name ||
               (other.is_money() && item.is_money() && to_lower(other.name) == to_lower(item.name));
    };
    for (const ItemPtr& other : items) {
        if (other->is(Item::CanCombine) && is_the_same(*other)) {
            const int count = other->count + item.count;
            const int value = other->value + item.value;
            const int weight = other->weight() + item.weight();
            const int bulk = other->bulk() + item.bulk();
            if (count < limit && value < limit && weight < limit && bulk < limit) {
                other->set_count(count);
                other->value = value;
                other->own_weight = weight;
                other->own_bulk = bulk;
                return other;
            }
        }
        if (other->capacity > 0) {
            if (const ItemPtr pile = add_to_pile(other->items, item)) {
                return pile;
            }
        }
    }
    return nullptr;
}

Task<> use_item(Game& game, ItemPtr item) {
    Globals& globals = game.globals;
    const CreaturePtr user = game.active;
    const auto remember = [&] {
        globals.creature_now = user;
        globals.item_now = item;
    };
    const int action_points = user->action_points();
    bool used = false;

    if (reacts_to(game.encounter->triggers, Event::PreUseInEncounter)) {
        remember();
        co_await fire(game, game.encounter, Event::PreUseInEncounter);
        used = true;
    }
    if (is_eaten(*item, game.rules)) {
        eat(game, item);
        co_return;
    }

    // In 2.6.4 only containers told that somebody lacks experience, although they opened anyway.
    // With other things nothing happened, and nobody knew why. Dt_Main.frm:3252
    const bool can_use = is_experienced_enough(*user, *item, game.rules);
    const bool opens_now = game.rules.things_have_limits && item->capacity > 0;
    remember();
    if (can_use && reacts_to(item->triggers, Event::OnUseOnItem)) {
        if (const ItemPtr target = co_await target_item(game)) {
            globals.item_target = target;
            if (co_await fire(game, target, Event::PreUseOnItem)) {
                co_await fire(game, item, Event::OnUseOnItem);
                co_await fire(game, globals.item_target, Event::PostUseOnItem);
            }
        }
        used = true;
    } else if (can_use && reacts_to(item->triggers, Event::OnUseOnCreature)) {
        co_await use_on_creature(game, item);
        used = true;
    } else if (can_use && reacts_to(item->triggers, Event::OnUseInEncounter)) {
        co_await fire(game, item, Event::OnUseInEncounter);
        used = true;
    } else if (item->is_family(ItemFamily::Key)) {
        co_await open_door(game);
        used = true;
    } else if (item->count > 1 && !game.rules.things_have_limits) {
        co_await split_pile(game, item);
        used = true;
    }

    if (can_use && reacts_to(game.encounter->triggers, Event::PostUseInEncounter)) {
        remember();
        co_await fire(game, game.encounter, Event::PostUseInEncounter);
        used = true;
    } else if (!used && !opens_now) {
        co_await tell(game, can_use
                                ? Message::phrase("item.nothing_happens")
                                : Message::phrase("item.no_experience",
                                                  {{"name", user->name}, {"item", item->title()}}));
    }
    if (used && user->action_points() == action_points) {
        constexpr int cost = 5;
        user->set_action_points(action_points - cost);
    }
}

Task<> split_pile(Game& game, ItemPtr item) {
    co_await tell(game, Message::phrase("item.split", {{"item", item->title()}}));
    const ItemPtr half = game.active->items.add();
    half->copy_from(*item);
    half->set_ready(false);
    half->inventory_spot = 0;
    for (int Item::* const part :
         {&Item::count, &Item::value, &Item::own_weight, &Item::own_bulk}) {
        (*half).*part = (*item).*part / 2;
        (*item).*part -= (*half).*part;
    }
}

}  // namespace ors::core
