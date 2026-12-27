#include "core/game/items.h"

#include <algorithm>
#include <array>
#include <cstddef>
#include <optional>
#include <utility>

#include "core/game/dialog.h"
#include "core/game/gear.h"
#include "core/game/place.h"
#include "core/script/interpreter.h"

namespace ors::core {
namespace {

using WornCount = std::array<int, 16>;  // by Item::Wear

/// Whether there is no room for one more item of this type.
bool is_taken(const WornCount& worn, int type) {
    const auto count = [&](int of_type) { return worn[static_cast<std::size_t>(of_type)]; };
    switch (type) {
        case Item::Shield:
        case Item::OneHand: return count(type) > 0 || count(Item::TwoHands) > 0;
        case Item::TwoHands:
            return count(Item::Shield) > 0 || count(Item::OneHand) > 0 || count(Item::TwoHands) > 0;
        case Item::Glove:
        case Item::Bracelet:
        case Item::Backpack: return count(type) > 1;
        case Item::Ring: return count(type) > 7;
        default: return count(type) > 0;
    }
}

/// A one-handed weapon and a two-handed one change places if there is no shield.
bool can_replace(const WornCount& worn, int new_type, int old_type) {
    if (new_type == old_type) {
        return true;
    }
    const bool both_weapons = new_type >= Item::OneHand && old_type >= Item::OneHand;
    return both_weapons && worn[Item::Shield] == 0;
}

/// In a battle there is no time for armour.
bool is_weapon(const Item& item) { return item.wear_type() >= Item::OneHand; }

}  // namespace

Task<bool> fire_with_items(Game& game, CreaturePtr owner, Event event, CreaturePtr creature_now) {
    game.globals.creature_now = creature_now;
    game.globals.item_now = creature_now->item_in_hand();
    bool succeeded = co_await fire(game, owner, event);
    for (Cursor cursor(owner->items); const ItemPtr item = cursor.next();) {
        if (item->is_ready()) {
            game.globals.creature_now = creature_now;
            game.globals.item_now = item;
            succeeded = co_await fire(game, item, event) && succeeded;
        }
    }
    co_return succeeded;
}

Task<bool> ready_item(Game& game, CreaturePtr creature, ItemPtr item) {
    if (std::optional<Message> reason = why_not_wear(*creature, *item, game.rules)) {
        co_await tell(game, std::move(*reason));
        co_return false;
    }
    if (game.in_combat() && !is_weapon(*item)) {
        if (!creature->is(Creature::DmControlled)) {
            co_await tell(game, Message::phrase("equip.only_weapons"));
        }
        co_return false;
    }
    Globals& globals = game.globals;
    globals.creature_now = creature;
    globals.item_now = item;
    if (!co_await fire(game, creature, Event::PreReady) ||
        !co_await fire(game, item, Event::PreReady)) {
        co_return false;
    }

    WornCount worn{};
    for (const ItemPtr& other : creature->items) {
        if (other->is_ready()) {
            worn[static_cast<std::size_t>(other->wear_type())] += other->count;
        }
    }
    const int type = item->wear_type();
    if (is_taken(worn, type)) {
        const auto old =
            std::find_if(creature->items.begin(), creature->items.end(), [&](const ItemPtr& other) {
                return other->is_ready() && can_replace(worn, type, other->wear_type());
            });
        if (old == creature->items.end() || !co_await unready_item(game, creature, *old)) {
            co_return false;
        }
    }

    item->set_ready(true);
    globals.creature_now = creature;
    globals.item_now = item;
    co_await fire(game, creature, Event::PostReady);
    globals.creature_now = creature;
    globals.item_now = item;
    co_await fire(game, item, Event::PostReady);
    co_return true;
}

Task<bool> unready_item(Game& game, CreaturePtr creature, ItemPtr item, bool stays) {
    if (game.in_combat() && !is_weapon(*item)) {
        co_await tell(game, Message::phrase("equip.only_weapons"));
        co_return false;
    }
    if (!item->is_ready()) {
        co_return true;
    }
    // Before the scripts: one that takes a bonus back must not run in vain. Dt_Main.frm:3846
    if (stays && game.rules.agility_limits_bulk &&
        creature->bulk() + item->bulk() > creature->bulk_max(game.rules)) {
        if (!creature->is(Creature::DmControlled)) {
            co_await tell(game, Message::phrase("item.too_bulky", {{"item", item->title()},
                                                                   {"name", creature->name}}));
        }
        co_return false;
    }
    Globals& globals = game.globals;
    const auto fire_both = [&](Event event) -> Task<bool> {
        globals.creature_now = creature;
        globals.item_now = item;
        co_await fire(game, creature, event);
        globals.creature_now = creature;
        globals.item_now = item;
        co_return co_await fire(game, item, event);  // the creature itself cannot forbid it
    };
    if (!co_await fire_both(Event::PreUnReady)) {
        co_return false;
    }
    item->set_ready(false);
    item->inventory_spot = 0;
    co_await fire_both(Event::PostUnReady);
    co_return true;
}

Task<bool> drop_item(Game& game, CreaturePtr creature, ItemPtr item) {
    Globals& globals = game.globals;
    globals.creature_now = creature;
    globals.item_now = item;
    if (!co_await unready_item(game, creature, item, /*stays=*/false)) {
        co_return false;
    }
    globals.creature_now = creature;
    globals.item_now = item;
    if (!co_await fire(game, item, Event::PreDropItem)) {
        co_return false;
    }
    remove_item(creature->items, item);
    ensure_encounter(game);
    const ItemPtr dropped = game.encounter->items.add();
    dropped->copy_from(*item);
    place_item(game, *game.encounter, *dropped);
    co_await fire(game, item, Event::PostDropItem);
    co_return true;
}

void ensure_encounter(Game& game) {
    Cell& cell = game.map->at(game.tome.map_x, game.tome.map_y);
    if (cell.encounter != 0) {
        return;
    }
    if (game.encounter->index != 0) {
        game.encounter = std::make_shared<Encounter>();
    }
    // Whoever is here without a place on the map gets one. The original lost them.
    Encounter& here = *game.encounter;
    game.map->encounters.append(game.encounter);
    here.name = Encounter::default_name + std::to_string(here.index);
    cell.encounter = here.index;
    for (const CreaturePtr& creature : here.creatures) {
        place_creature(game, here, *creature);
    }
    place_new_items(game, here);
}

bool has_item(const Collection<Item>& items, const Item& item) {
    return std::any_of(items.begin(), items.end(), [&](const ItemPtr& other) {
        return other.get() == &item || has_item(other->items, item);
    });
}

bool remove_item(Collection<Item>& items, const ItemPtr& item) {
    return items.remove(item) || std::any_of(items.begin(), items.end(), [&](const ItemPtr& other) {
               return remove_item(other->items, item);
           });
}

}  // namespace ors::core
