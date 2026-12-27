#include "core/game/state_file.h"

#include <algorithm>
#include <array>
#include <cstddef>
#include <memory>
#include <tuple>
#include <utility>
#include <vector>

#include "core/game/battlefield.h"
#include "core/game/encounter.h"
#include "core/game/travel.h"
#include "core/json.h"

namespace ors::core {
namespace {

constexpr int version = 1;

/// Everybody who is here, the party first. The file refers to them by numbers in this list.
constexpr int nobody = -1;
std::vector<CreaturePtr> everybody(const Game& game) {
    std::vector<CreaturePtr> all = game.tome.creatures.snapshot();
    all.insert(all.end(), game.encounter->creatures.begin(), game.encounter->creatures.end());
    return all;
}

/// Leaves out everything that is zero or empty.
class FieldWriter {
public:
    template <class T>
    void operator()(const char* name, const T& value) {
        if (value != T{}) {
            json_[name] = value;
        }
    }
    Json take() { return std::move(json_); }

private:
    Json json_ = Json::object();
};

class FieldReader {
public:
    explicit FieldReader(const Json& json) : json_(json) {}

    template <class T>
    void operator()(const char* name, T& value) {
        read(json_, name, value);
    }

private:
    const Json& json_;
};

// The same lists of fields serve to write and to read.

void describe(auto& field, auto& creature)
    requires requires { creature.rune_limit; }
{
    field("strength_bonus", creature.strength_bonus);
    field("will_bonus", creature.will_bonus);
    field("agility_bonus", creature.agility_bonus);
    field("attack_bonus", creature.own_attack_bonus);
    field("defense_bonus", creature.own_defense_bonus);
    field("damage_bonus", creature.damage_bonus);
    field("movement_cost_bonus", creature.movement_cost_bonus);
    field("resistance_bonus", creature.resistance_bonus);
    field("action_points", creature.own_action_points);
    field("initiative", creature.initiative);
    field("combat_attitude", creature.combat_attitude);
    field("opportunity_attack", creature.opportunity_attack);
    field("column", creature.column);
    field("row", creature.row);
    field("facing", creature.facing);
    field("runes", creature.runes);
    field("rune_top", creature.rune_top);
    field("rune_limit", creature.rune_limit);
}

void describe(auto& field, auto& globals)
    requires requires { globals.time_names; }
{
    field("attack_roll", globals.attack_roll);
    field("armor_roll", globals.armor_roll);
    field("damage_roll", globals.damage_roll);
    field("damage_style", globals.damage_style);
    field("hit_location", globals.hit_location);
    field("die_sides", globals.die_sides);
    field("die_count", globals.die_count);
    field("offer", globals.offer);
    field("skill_level", globals.skill_level);
    field("pick_lock_chance", globals.pick_lock_chance);
    field("remove_trap_chance", globals.remove_trap_chance);
    field("ticks", globals.ticks);
    field("integers", globals.integers);
    field("texts", globals.texts);
    field("time_names", globals.time_names);
    field("spell_fizzle_chance", globals.spell_fizzle_chance);
    field("save_style", globals.save_style);
}

void describe(auto& field, auto& time)
    requires requires { time.hours; }
{
    field("tenths", time.tenths);
    field("seconds", time.seconds);
    field("minutes", time.minutes);
    field("hours", time.hours);
    field("days", time.days);
}

Json write(const auto& object) {
    FieldWriter field;
    describe(field, object);
    return field.take();
}

void read_object(const Json& json, const char* name, auto& object) {
    if (const auto found = json.find(name); found != json.end()) {
        FieldReader field(*found);
        describe(field, object);
    }
}

using Pair = std::array<int, 2>;
Pair pair(Point cell) { return {cell.x, cell.y}; }
constexpr Pair nowhere{-1, -1};

/// A cell of the map.
void read_cell(const Json& json, const char* name, const Map& map, Point& cell) {
    Pair numbers = pair(cell);
    read(json, name, numbers);
    cell = {std::clamp(numbers[0], 0, map.last_x()), std::clamp(numbers[1], 0, map.last_y())};
}

/// Rules use these numbers as places in lists, so a damaged file must not break them.
void put_in_range(Creature& creature) {
    creature.column = std::clamp(creature.column, 0, Field::columns - 1);
    creature.row = std::clamp(creature.row, 0, Field::rows - 1);
    const auto places = static_cast<int>(creature.runes.size());
    creature.rune_top = std::clamp(creature.rune_top, 0, places);
    creature.rune_limit = std::clamp(creature.rune_limit, 0, places);
    for (int& rune : creature.runes) {
        rune = std::clamp(rune, 0, static_cast<int>(std::tuple_size_v<decltype(Map::runes)>));
    }
}

Json write_battle(const Game& game, const auto& number_of) {
    const Battle& battle = *game.battle;
    std::vector<int> order;
    std::vector<int> spell_targets;
    for (const Fighter& fighter : battle.fighters) {
        order.push_back(number_of(fighter.creature));
        spell_targets.push_back(number_of(fighter.spell_target));
    }
    Json json;
    json["order"] = order;
    json["spell_targets"] = spell_targets;
    json["turn"] = battle.turn;
    json["target"] = number_of(battle.target);
    json["opponent"] = number_of(battle.opponent);
    json["wallpaper"] = battle.wallpaper;
    return json;
}

void read_battle(Game& game, const Json& json, const auto& creature_at) {
    const auto battle = std::make_shared<Battle>();
    std::vector<int> order;
    std::vector<int> spell_targets;
    read(json, "order", order);
    read(json, "spell_targets", spell_targets);
    spell_targets.resize(order.size(), nobody);
    for (std::size_t i = 0; i < order.size(); ++i) {
        if (const CreaturePtr creature = creature_at(order[i])) {
            battle->fighters.push_back(
                {.creature = creature, .spell_target = creature_at(spell_targets[i])});
        }
    }
    read(json, "turn", battle->turn);
    if (battle->turn < 0 || battle->turn >= static_cast<int>(battle->fighters.size())) {
        return;
    }
    int target = nobody;
    int opponent = nobody;
    read(json, "target", target);
    read(json, "opponent", opponent);
    battle->target = creature_at(target);
    battle->opponent = creature_at(opponent);
    read(json, "wallpaper", battle->wallpaper);
    game.battle = battle;
    game.active = battle->fighters[static_cast<std::size_t>(battle->turn)].creature;
}

/// The party that has fled from a battle goes away when the battle is over.
void read_walk(Game& game, const Json& json) {
    Walk& walk = game.walk;
    read_cell(json, "goal", *game.map, walk.goal);
    read_cell(json, "retreat", *game.map, walk.retreat);
    bool moving = false;
    read(json, "moving", moving);
    if (moving) {
        go_to_cell(game, walk.goal);
    }
    read(json, "exit_waits", walk.exit_waits);
    read(json, "has_moved", walk.has_moved);
    Pair last_exit = nowhere;
    read(json, "last_exit", last_exit);
    if (last_exit != nowhere) {
        walk.last_exit = Point{last_exit[0], last_exit[1]};
    }
}

}  // namespace

std::string state_to_json(const Game& game) {
    const std::vector<CreaturePtr> all = everybody(game);
    const auto number_of = [&](const CreaturePtr& creature) {
        const auto found = std::find(all.begin(), all.end(), creature);
        return found == all.end() ? nobody : static_cast<int>(found - all.begin());
    };
    Json json;
    json["version"] = version;
    json["encounter"] = game.encounter->index;
    json["active"] = number_of(game.active);
    json["step_points"] = game.step_points;
    json["goal"] = pair(game.walk.goal);
    json["retreat"] = pair(game.walk.retreat);
    json["moving"] = game.walk.moving;
    json["exit_waits"] = game.walk.exit_waits;
    json["has_moved"] = game.walk.has_moved;
    json["last_exit"] = game.walk.last_exit ? pair(*game.walk.last_exit) : nowhere;
    json["turns_awake"] = game.rest.turns_awake;
    json["sleep_is_disturbed"] = game.rest.is_disturbed;
    json["scripts"] = write(game.globals);
    json["time_played"] = write(game.real_time);
    json["creatures"] = Json::array();
    for (const CreaturePtr& creature : all) {
        json["creatures"].push_back(write(*creature));
    }
    if (game.in_combat()) {
        json["battle"] = write_battle(game, number_of);
    }
    return to_text(json);
}

void state_from_json(Game& game, std::string_view text) {
    const Json json = parse_json(text);
    game.encounter = encounter_here(game);
    int place = game.encounter->index;
    read(json, "encounter", place);
    if (place != game.encounter->index) {
        // The party stands in a place that is not active and has not come into it.
        const auto other = game.map->encounters.find(place);
        game.encounter = other ? other : std::make_shared<Encounter>();
    }

    const std::vector<CreaturePtr> all = everybody(game);
    const auto creature_at = [&](int number) {
        const auto position = static_cast<std::size_t>(number);
        return number >= 0 && position < all.size() ? all[position] : nullptr;
    };
    if (const auto creatures = json.find("creatures");
        creatures != json.end() && creatures->is_array()) {
        for (std::size_t i = 0; i < std::min(all.size(), creatures->size()); ++i) {
            FieldReader field((*creatures)[i]);
            describe(field, *all[i]);
            put_in_range(*all[i]);
        }
    }

    int active = 0;
    read(json, "active", active);
    if (active >= 0 && active < static_cast<int>(game.tome.creatures.size())) {
        game.active = all[static_cast<std::size_t>(active)];
    }
    read(json, "step_points", game.step_points);
    read_walk(game, json);
    read(json, "turns_awake", game.rest.turns_awake);
    read(json, "sleep_is_disturbed", game.rest.is_disturbed);
    read_object(json, "scripts", game.globals);
    read_object(json, "time_played", game.real_time);
    if (const auto battle = json.find("battle"); battle != json.end()) {
        read_battle(game, *battle, creature_at);
    }
}

}  // namespace ors::core
