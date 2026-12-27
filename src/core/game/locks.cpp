#include "core/game/locks.h"

#include <algorithm>

#include "core/script/interpreter.h"

namespace ors::core {

ItemPtr find_key(const Game& game, Lock kind, int bits) {
    const auto& items = game.active->items;
    const bool lock_decides = kind == Lock::Door && game.rules.doors_wear_out;
    const auto key = std::find_if(items.begin(), items.end(), [&](const ItemPtr& item) {
        const int keys = item->keys();
        return keys > 0 && (keys & bits) == (lock_decides ? bits : keys) &&
               (kind == Lock::Door || item->capacity == 0);
    });
    return key == items.end() ? nullptr : *key;
}

Task<> ask_skills(Game& game, int chance) {
    const CreaturePtr creature = game.active;
    game.globals.pick_lock_chance = chance;
    game.globals.creature_now = creature;
    game.globals.item_now = creature->item_in_hand();
    co_await fire(game, creature, Event::PrePickLock);
    for (Cursor cursor(creature->items); const ItemPtr item = cursor.next();) {
        if (item->is_ready()) {
            game.globals.item_now = item;
            co_await fire(game, item, Event::PrePickLock);
        }
    }
    game.globals.creature_now = creature;
}

}  // namespace ors::core
