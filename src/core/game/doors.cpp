#include "core/game/doors.h"

#include <algorithm>
#include <array>
#include <optional>
#include <utility>

#include "core/game/dialog.h"
#include "core/game/locks.h"
#include "core/game/sight.h"
#include "core/game/travel.h"
#include "core/script/interpreter.h"

namespace ors::core {
namespace {

struct Door {
    std::shared_ptr<Tile> tile;
    int* place;  // the layer of the cell where it stands
};

std::optional<Door> find_door(Game& game) {
    Map& map = *game.map;
    const Point here = game.position();
    const std::array cells{here, Point{std::max(here.x - 1, 0), here.y},
                           Point{here.x, std::min(here.y + 1, map.last_y())}};
    for (const Point point : cells) {
        Cell& cell = map.at(point.x, point.y);
        for (int* place : {&cell.bottom, &cell.middle, &cell.top}) {
            auto tile = map.tiles.find(*place);
            if (tile && tile->is_door()) {
                return Door{std::move(tile), place};
            }
        }
    }
    return std::nullopt;
}

/// The active creature says it itself, not the Game Master.
Task<> say(Game& game, Message text) {
    Dialog dialog;
    dialog.speaker = game.active;
    dialog.text = std::move(text);
    co_await game.host.show(std::move(dialog));
}

/// The lock does not work any more, and only force opens the door. In 2.6.4 there was no chance for
/// that either in most of the doors: they became walls for ever. Dt_Main.frm:10429
void spoil_lock(Tile& door) {
    door.key = 0;
    door.chance = std::max(door.chance, 1);
}

/// 2004:Dt_Main.frm:8827, Dt_Main.frm:10383
Task<bool> unlock(Game& game, Tile& door) {
    const std::string& name = game.active->name;
    if (const ItemPtr key = find_key(game, Lock::Door, door.keys())) {
        co_await game.host.play_sound("DoorUnlock", false);
        co_await say(game, Message::phrase("door.key", {{"name", name}, {"key", key->name}}));
        co_return true;
    }
    co_await ask_skills(game, 0);
    game.globals.item_now = game.active->item_in_hand();
    co_await fire(game, game.encounter, Event::PreUnlock);
    const int chance = game.globals.pick_lock_chance;
    if (game.random.below(100) < chance) {
        co_await game.host.play_sound("DoorUnlock", false);
        co_await say(game, Message::phrase("door.picked", {{"name", name}}));
        co_return true;
    }
    // All doors of this kind are the same tile.
    if (chance <= 0) {
        co_await tell(game, Message::phrase("door.locked"));
    } else if (game.random.below(100) > chance) {
        if (game.rules.doors_wear_out) {
            spoil_lock(door);
        } else {
            door.chance = 0;  // it can be picked again anyway
        }
        co_await tell(game, Message::phrase("door.jammed", {{"name", name}}));
    } else {
        if (game.rules.doors_wear_out && (door.chance -= 5) <= 0) {
            door.chance = game.random.below(100);
            spoil_lock(door);
        }
        co_await tell(game, Message::phrase("door.not_picked", {{"name", name}}));
    }
    co_return false;
}

/// 2004:Dt_Main.frm:8873
Task<bool> force(Game& game, const Tile& door) {
    if (door.chance < 1 || door.chance > 99) {
        co_await game.host.play_sound("Door", false);
        co_return true;
    }
    if (game.random.below(100) - game.active->strength_now() < door.chance) {
        co_await game.host.play_sound("Door", false);
        co_await say(game, Message::phrase("door.bashed", {{"name", game.active->name}}));
        co_return true;
    }
    co_await tell(game, Message::phrase("door.stuck"));
    co_return false;
}

}  // namespace

Task<> open_door(Game& game) {
    const auto door = find_door(game);
    if (!door) {
        co_await offer_exit(game);
        co_return;
    }
    const bool opened = door->tile->keys() > 0 ? co_await unlock(game, *door->tile)
                                               : co_await force(game, *door->tile);
    if (opened && co_await fire(game, game.encounter, Event::PreOpen)) {
        *door->place = door->tile->swap_tile;
        look_around(*game.map, game.position());
    }
}

Task<> listen(Game& game) {
    const auto hears = [&](const Collection<Trigger>& triggers) {
        return std::any_of(triggers.begin(), triggers.end(), [](const TriggerPtr& trigger) {
            return trigger->event() == Event::OnListen;
        });
    };
    game.globals.creature_now = game.active;
    game.globals.item_now = game.active->item_in_hand();
    if (hears(game.encounter->triggers)) {
        co_await fire(game, game.encounter, Event::OnListen);
    } else if (hears(game.tome.triggers)) {
        co_await fire(game, game.tome, Event::OnListen);
    } else {
        co_await tell(game, Message::phrase("listen.nothing", {{"name", game.active->name}}));
    }
}

}  // namespace ors::core
