#include "core/game/travel.h"

#include <algorithm>
#include <memory>
#include <utility>

#include "core/game/dialog.h"
#include "core/game/encounter.h"
#include "core/game/map_maker.h"
#include "core/game/path.h"
#include "core/game/place.h"
#include "core/game/rest.h"
#include "core/game/roster.h"
#include "core/game/saves.h"
#include "core/game/sight.h"
#include "core/game/turn.h"

namespace ors::core {
namespace {

/// The place of a member of the party on a cell, one of nine:
///
///         0
///       1   3
///     2   4   6
///       5   7
///         8
///
/// Moves it by a third of a cell, returns true if it comes to the next cell. 2004:Tome.cls:236
bool move_spot(int& spot, Point direction) {
    const auto step = [&](bool stays, int inside, int across) {
        spot += stays ? inside : across;
        return !stays;
    };
    if (direction.x < 0) {
        return step(spot % 3 != 2, 1, -2);
    }
    if (direction.x > 0) {
        return step(spot % 3 != 0, -1, 2);
    }
    if (direction.y < 0) {
        return step(spot >= 3, -3, 6);
    }
    return step(spot < 6, 3, -6);
}

/// Returns the cell where the party is after the step.
Point advance(Game& game) {
    Walk& walk = game.walk;
    if (walk.path.empty()) {
        return game.position();
    }
    const Point next = walk.path.front();
    const Point direction{next.x - game.tome.map_x, next.y - game.tome.map_y};
    bool all_arrived = true;
    for (const CreaturePtr& creature : game.tome.creatures) {
        if (game.options.fast_move || move_spot(creature->tile_spot, direction)) {
            creature->map_x = next.x;
            creature->map_y = next.y;
        }
        all_arrived = all_arrived && creature->map_x == next.x && creature->map_y == next.y;
    }
    walk.between_cells = !all_arrived;
    if (!all_arrived) {
        return game.position();
    }
    walk.path.erase(walk.path.begin());
    return next;
}

/// The party is never led by a creature that the computer controls.
void choose_leader(Game& game) {
    if (!game.active->is(Creature::DmControlled)) {
        return;
    }
    for (const CreaturePtr& creature : game.tome.creatures) {
        if (!creature->is(Creature::DmControlled)) {
            game.active = creature;
            return;
        }
    }
}

/// Whoever carries too much slows the whole party down: how much every step costs more. The
/// original told about it on every step, waited for one or two seconds and also added the cost of
/// the first cell of the map. Here the player learns it once, when the party gets slower.
/// Dt_Main.frm:13753
int feel_load(Game& game) {
    if (!game.rules.agility_limits_bulk) {
        return 0;
    }
    int load = 0;
    CreaturePtr slowest;
    const auto part = [](const Creature& creature) {
        return static_cast<double>(creature.weight()) / std::max(creature.weight_max(), 1);
    };
    for (const CreaturePtr& creature : game.tome.creatures) {
        if (!creature->is_loaded(0.75, game.rules)) {
            continue;
        }
        load = std::max(load, creature->is_loaded(0.9, game.rules) ? 2 : 1);
        if (!slowest || part(*creature) > part(*slowest)) {
            slowest = creature;
        }
    }
    if (load > game.walk.known_load) {
        game.host.show_brief(slowest,
                             Message::phrase(load == 1 ? "party.loaded" : "party.overloaded",
                                             {{"name", slowest->name}}));
    }
    game.walk.known_load = load;
    return load;
}

/// What happens on every step, and once more when the party appears on a map.
/// 2004:Dt_Main.frm:12167
Task<> arrive(Game& game) {
    game.walk.has_moved = true;
    if (game.position() == game.walk.goal) {
        game.walk.goal = {};
        stop_walking(game);
    }

    bool new_encounter = false;
    if (game.walk.moving) {
        const Point cell = advance(game);
        const int number = game.map->at(cell.x, cell.y).encounter;
        if (number != game.encounter->index) {
            const auto next = game.map->encounters.find(number);
            new_encounter = !next || next->is_active();
            game.walk.retreat = game.position();
        }
        game.tome.map_x = cell.x;
        game.tome.map_y = cell.y;

        const int cost = game.map->movement_cost(cell.x, cell.y) + feel_load(game);
        co_await spend_steps(game, game.options.fast_move ? cost * 3 : cost);
        if (game.state != Game::State::Playing) {
            co_return;  // the last hero has died on the way
        }
        if (!new_encounter && !game.in_combat()) {
            // Up to three times in a cell, as often as the party moves.
            co_await fire_on_visit(game, Event::PostStepEncounter);
        }
    }

    look_around(*game.map, game.position());
    if (!game.in_combat()) {
        choose_leader(game);
        if (new_encounter) {
            game.encounter = encounter_here(game);
            if (game.encounter->index != 0) {
                co_await enter_encounter(game);
            }
        }
    }
    if (game.in_combat()) {
        // The original went on with windows above the field of the battle.
        game.walk.exit_waits = game.walk.goal == game.position();
        co_return;
    }
    if (game.walk.next_goal && !game.walk.between_cells) {
        go_to_cell(game, *std::exchange(game.walk.next_goal, std::nullopt));
    }
    if (game.walk.goal == game.position()) {
        stop_walking(game);
        co_await offer_exit(game);
    }
}

/// The party leaves with everything that it has got, the next heroes find the tome as it is now.
Task<> go_home(Game& game) {
    if (game.rules.deeds_are_counted) {
        for (const CreaturePtr& creature : game.tome.creatures) {
            ++creature->record().tomes;
        }
    }
    if (game.player_files != nullptr) {
        Roster roster(*game.player_files, folder_of_world("Roster", game.tome_folder));
        if (!bring_back(roster, game.tome)) {
            co_await tell(game, Message::phrase("roster.not_saved"));
        }
    }
    game.tome.set(Tome::OnAdventure, false);
    if (game.rules.tomes_begin_anew) {
        forget_copy(game);
    } else {
        keep_copy(game);
    }
    game.state = Game::State::LeftTome;
}

/// The scripts of the tome itself. The party goes away if one of them does not let it in.
Task<> greet(Game& game) {
    game.globals.item_now = game.active->item_in_hand();
    if (!co_await fire(game, game.tome, Event::PostEnterTome)) {
        game.state = Game::State::LeftTome;
    }
}

}  // namespace

// 2004:Dt_Main.frm:11727
Task<> start_tome(Game& game) {
    Tome& tome = game.tome;
    if (tome.creatures.empty()) {
        co_await tell(game, Message::phrase("start.nobody"));
        game.state = Game::State::LeftTome;
        co_return;
    }
    if (std::none_of(tome.creatures.begin(), tome.creatures.end(),
                     [](const CreaturePtr& creature) { return creature->is_alive(); })) {
        co_await tell(game, Message::phrase("start.everybody_is_dead"));
        game.state = Game::State::LeftTome;
        co_return;
    }
    if (tome.area_index < 1 || tome.map_index < 1) {
        co_await tell(game, Message::phrase("start.no_entry"));
        game.state = Game::State::LeftTome;
        co_return;
    }
    game.active = tome.creatures[0];
    if (game.rules.tome_greets_first && !tome.is(Tome::OnAdventure)) {
        // There is no map yet, and the characters are still at home.
        game.map->style |= Map::NoRunes;
        co_await greet(game);
        if (game.state != Game::State::Playing) {
            co_return;
        }
    }
    if (game.player_files != nullptr) {
        Roster roster(*game.player_files, folder_of_world("Roster", game.tome_folder));
        send_out(roster, tome);
    }
    if (tome.is(Tome::OnAdventure)) {
        if (!resume(game)) {
            co_await tell(game, Message::phrase("start.no_area", {{"number", tome.area_index}}));
            game.state = Game::State::LeftTome;
        }
        co_return;
    }
    // The roster has just let the characters go. If the program is closed now, this file knows
    // where they are.
    keep_copy(game);
    co_await go_to_map(game, {.area = tome.area_index,
                              .map = tome.map_index,
                              .entry = tome.entry_index,
                              .cell = {tome.map_x, tome.map_y}});
    if (game.state == Game::State::Playing && !game.rules.tome_greets_first) {
        co_await greet(game);
    }
    if (game.state == Game::State::LeftTome) {
        co_await go_home(game);
    }
    if (game.state != Game::State::Playing) {
        co_return;
    }
    tome.set(Tome::OnAdventure, true);
    co_await pass_turn(game);
    stop_walking(game);
}

namespace {

/// Scripts may keep the party in the tome. 2004:Dt_Main.frm:11826
Task<> leave_tome(Game& game) {
    game.globals.item_now = game.active->item_in_hand();
    const bool encounter_agrees = co_await fire(game, game.encounter, Event::PreExitTome);
    const bool tome_agrees = co_await fire(game, game.tome, Event::PreExitTome);
    if (encounter_agrees && tome_agrees) {
        co_await go_home(game);
    }
}

}  // namespace

// 2004:Dt_Main.frm:11821
Task<> go_to_map(Game& game, Destination destination) {
    Tome& tome = game.tome;
    if (destination.area == 0) {
        co_await leave_tome(game);
        co_return;
    }

    const auto area = open_area(game, destination.area);
    if (!area || area->plot->maps.empty()) {
        co_await tell(game, Message::phrase("start.no_area", {{"number", destination.area}}));
        game.state = Game::State::LeftTome;
        co_return;
    }
    game.area = area;

    const auto& maps = area->plot->maps;
    const auto map = std::find_if(maps.begin(), maps.end(), [&](const auto& candidate) {
        return candidate->index == destination.map ||
               (!destination.name.empty() && candidate->name == destination.name);
    });
    if (map == maps.end()) {
        co_await tell(game, Message::phrase("start.no_map", {{"number", destination.map}}));
        co_return;
    }
    game.map = *map;
    if (has_bit(game.map->generate, Map::UponEntry)) {
        make_map(game.random, game.rules, *game.map);
    }
    for (const auto& encounter : game.map->encounters) {
        place_new_items(game, *encounter);
    }

    const auto entry = game.map->entry_points.find(destination.entry);
    const Point cell = entry ? Point{entry->map_x, entry->map_y} : destination.cell;
    tome.map_x = std::clamp(cell.x, 0, game.map->last_x());
    tome.map_y = std::clamp(cell.y, 0, game.map->last_y());
    tome.area_index = destination.area;
    tome.map_index = game.map->index;
    tome.entry_index = destination.entry;

    int spot = 0;
    for (const CreaturePtr& creature : tome.creatures) {
        creature->tile_spot = spot++ % 5;
        creature->map_x = tome.map_x;
        creature->map_y = tome.map_y;
    }

    stop_walking(game);
    game.walk.goal = game.position();
    game.walk.retreat = game.position();  // the original kept a cell of the previous map
    co_await arrive(game);
    if (game.state != Game::State::Playing) {
        co_return;
    }

    game.encounter = encounter_here(game);
    if (game.encounter->index != 0 && game.encounter->is_active()) {
        co_await enter_encounter(game);
    }
}

Task<> finish_arrival(Game& game) {
    const auto here = encounter_here(game);
    if (here->index != game.encounter->index && here->is_active()) {
        game.encounter = here;
        if (here->index != 0) {
            co_await enter_encounter(game);
        }
    }
    if (!game.in_combat() && std::exchange(game.walk.exit_waits, false)) {
        co_await offer_exit(game);
    }
}

Task<> offer_exit(Game& game) {
    std::shared_ptr<EntryPoint> exit;
    for (const auto& entry : game.map->entry_points) {
        if (Point{entry->map_x, entry->map_y} == game.position()) {
            exit = entry;
            break;
        }
    }
    if (!exit) {
        co_return;
    }
    game.walk.last_exit = game.position();
    Dialog question;
    if (!exit->description.empty()) {
        question.text = Message::from_tome(exit->description);
    } else {
        question.text =
            Message::phrase(exit->area_index == 0 ? "exit.leave_tome" : "exit.leave_map");
    }
    question.buttons = {Button::Yes, Button::No};
    if ((co_await game.host.show(std::move(question))).button != Button::Yes) {
        co_return;
    }
    if (exit->area_index == 0) {
        co_await go_to_map(game, {});
        co_return;
    }
    co_await go_to_map(game, {.area = exit->area_index,
                              .map = exit->map_index,
                              .entry = exit->entry_index,
                              .cell = {exit->map_x, exit->map_y}});
    game.walk.goal = game.position();
    co_await pass_time(game);
    co_await meet_wanderers(game);
}

void stop_walking(Game& game) {
    game.walk.moving = false;
    game.walk.between_cells = false;
    game.walk.path.clear();
    game.walk.next_goal.reset();
}

// 2004:Dt_Main.frm:1480
void go_to_cell(Game& game, Point goal) {
    if (game.walk.between_cells) {
        game.walk.next_goal = goal;
        return;
    }
    game.walk.exit_waits = false;
    game.walk.path = find_path(*game.map, game.position(), goal);
    game.walk.goal = game.walk.path.empty() ? game.position() : game.walk.path.back();
    game.walk.moving = !game.walk.path.empty();
    int spot = 0;
    for (const CreaturePtr& creature : game.tome.creatures) {
        creature->tile_spot = spot++ % 9;
    }
}

void go_to_side(Game& game, int side) {
    const Point here = game.walk.between_cells ? game.walk.path.front() : game.position();
    if (!game.map->blocks_way(here.x, here.y, side)) {
        go_to_cell(game, Map::neighbour(here.x, here.y, side));
    }
}

Task<> take_step(Game& game) { co_await arrive(game); }

}  // namespace ors::core
