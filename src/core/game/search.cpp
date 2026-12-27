#include "core/game/search.h"

#include <algorithm>

#include "core/game/battle.h"
#include "core/game/bodies.h"
#include "core/game/dialog.h"
#include "core/game/place.h"
#include "core/game/treasure.h"
#include "core/script/interpreter.h"

namespace ors::core {

Task<> remove_traps(Game& game, bool only_place) {
    const CreaturePtr creature = game.active;
    Globals& globals = game.globals;
    const auto ask = [&](TriggerList triggers, ItemPtr item, Event event) -> Task<bool> {
        globals.creature_now = creature;
        globals.item_now = item;
        co_return co_await fire(game, triggers, event);
    };
    const auto is_removed = [&](const TriggerPtr& trigger) {
        return trigger->is(Trigger::Trap) && game.random.below(100) < globals.remove_trap_chance;
    };

    globals.remove_trap_chance = creature->agility_now() + creature->will_now();
    const ItemPtr hand = creature->item_in_hand();
    const auto here = game.encounter;
    co_await ask(triggers_of(here), hand, Event::PreSearchTraps);
    if (!co_await ask(triggers_of(creature), hand, Event::PreSearchTraps)) {
        co_return;
    }
    for (const TriggerPtr& trigger : here->triggers.snapshot()) {
        if (is_removed(trigger)) {
            here->triggers.remove(trigger);
            co_await tell(game, Message::phrase("search.trap_here", {{"trap", trigger->name}}));
        }
    }
    if (only_place) {
        co_return;
    }
    for (Cursor cursor(here->items); const ItemPtr item = cursor.next();) {
        if (!co_await ask(triggers_of(item), item, Event::PreSearchTraps)) {
            continue;
        }
        for (const TriggerPtr& trigger : item->triggers.snapshot()) {
            if (is_removed(trigger)) {
                item->triggers.remove(trigger);
                co_await tell(game, Message::phrase("search.trap_on_item", {{"trap", trigger->name},
                                                                            {"item", item->name}}));
            }
        }
        co_await ask(triggers_of(item), item, Event::PostSearchTraps);
    }
    co_await ask(triggers_of(creature), hand, Event::PostSearchTraps);
    co_await ask(triggers_of(here), hand, Event::PostSearchTraps);
}

namespace {

void take_from_the_dead(Encounter& encounter) {
    for (const CreaturePtr& creature : encounter.creatures) {
        if (creature->can_act()) {
            continue;
        }
        for (const ItemPtr& item : creature->items.snapshot()) {
            item->set_ready(false);
            encounter.items.add()->copy_from(*item);
            creature->items.remove(item);
        }
    }
}

}  // namespace

Task<bool> search(Game& game) {
    for (const CreaturePtr& creature : game.encounter->creatures.snapshot()) {
        // Dt_Main.frm:2958
        if (game.rules.enemies_do_not_wait && creature->is(Creature::Aggressive) &&
            creature->is_alive() && !creature->is(Creature::Friendly) &&
            !creature->is(Creature::Inanimate) && game.encounter->is(Encounter::CanFight)) {
            co_await tell(game, Message::phrase("search.in_battle"));
            co_await start_battle(game);
            co_return false;
        }
        if (creature->is(Creature::Guard) && creature->can_act()) {
            co_await tell(game, Message::phrase("search.guarded", {{"name", creature->name}}));
            co_return false;
        }
    }
    game.globals.creature_now = game.active;
    game.globals.item_now = game.active->item_in_hand();
    if (!co_await fire(game, game.encounter, Event::PreSearch)) {
        co_return false;
    }

    if (game.rules.dead_become_bodies) {
        clear_the_dead(game);  // their things stay in them
    } else {
        take_from_the_dead(*game.encounter);
    }
    for (const ItemPtr& item : game.encounter->items) {
        make_random_item(game.random, game.rules, *item);
    }
    place_new_items(game, *game.encounter);
    co_await remove_traps(game);
    if (game.encounter->items.empty()) {
        co_await tell(game, Message::phrase("search.nothing", {{"name", game.active->name}}));
        co_return false;
    }
    co_return true;
}

Task<> finish_search(Game& game) {
    game.globals.creature_now = game.active;
    game.globals.item_now = game.active->item_in_hand();
    co_await fire(game, game.encounter, Event::PostSearch);
}

Task<> search_here(Game& game) {
    if (co_await search(game)) {
        co_await game.host.show_ground();
        co_await finish_search(game);
    }
}

}  // namespace ors::core
