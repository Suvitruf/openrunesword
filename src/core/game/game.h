// The state of the game. The rules are functions that take it as the first argument.
#pragma once

#include <algorithm>
#include <array>
#include <cstdint>
#include <memory>
#include <optional>
#include <string>
#include <vector>

#include "core/files.h"
#include "core/game/host.h"
#include "core/model/model.h"
#include "core/player_files.h"
#include "core/ruleset.h"
#include "core/vb.h"

namespace ors::core {

/// Choices of the player that change the rules.
struct GameOptions {
    bool fast_move = false;      // the party goes a whole cell at once instead of a third of it
    bool overswing = true;       // a blow is possible without enough action points, but it is worse
    bool auto_end_turn = false;  // a turn ends if nobody can be reached any more
    bool trace = false;          // the player sees every statement of the scripts
};

/// Where the party is going.
struct Walk {
    bool moving = false;
    Point goal;                        // scripts can read it
    std::vector<Point> path;           // cells still to go
    bool between_cells = false;        // some members are already in the next cell
    std::optional<Point> next_goal;    // chosen on the way, waits until everybody is in one cell
    Point retreat;                     // the party comes back here when it flees
    bool exit_waits = false;           // the party has come to an exit, but a battle has begun
    bool has_moved = false;            // since monsters looked for the party, see meet_wanderers()
    std::optional<Point> last_exit{};  // where the party has stood last, no monsters come there
    int known_load = 0;  // how much the things of the party slow it down, as the player knows it
};

/// How the party sleeps, only in 2.6.4.
struct Rest {
    int turns_awake = 0;        // so long the party cannot sleep again
    bool is_disturbed = false;  // by the battle that goes on, the player reads about it after that
};

/// Variables that the rules and all scripts share. The rules put the four objects here before they
/// fire an event, a script calls them CreatureNow, CreatureTarget, ItemNow and ItemTarget.
struct Globals {
    CreaturePtr creature_now = std::make_shared<Creature>();
    CreaturePtr creature_target = std::make_shared<Creature>();
    ItemPtr item_now = std::make_shared<Item>();
    ItemPtr item_target = std::make_shared<Item>();

    // Cleared when a tome begins. 2004:Dt_Main.frm:11702
    int attack_roll = 0;
    int armor_roll = 0;  // which part of the body is hit, 1-8
    int damage_roll = 0;
    int damage_style = 0;  // the type of damage
    std::string hit_location;
    int die_sides = 0;
    int die_count = 0;
    int offer = 0;  // the price in a shop
    int skill_level = 0;
    int pick_lock_chance = 0;
    int remove_trap_chance = 0;
    int ticks = 0;  // ten in a second
    std::array<int, 3> integers{};
    std::array<std::string, 3> texts;
    std::array<std::string, 4> time_names;  // of the day, the moon, the year and the turn

    // Not cleared
    int spell_fizzle_chance = 0;
    int save_style = 0;  // vices that the target of a skill may resist with, bits of Trigger::Style
};

/// How long the tome is played, without the time when a window is open. See pass_real_time().
struct RealTime {
    int tenths = 0;
    int seconds = 0;
    int minutes = 0;
    int hours = 0;
    int days = 0;
};

/// Somebody who takes part in a battle.
struct Fighter {
    CreaturePtr creature;
    CreaturePtr spell_target{};  // of the spell that it is casting, a long one takes several turns
    std::vector<Message> lines{};  // what has happened in its last turn, the newest is at the end
};

/// The dice of the last blow.
struct BattleDice {
    int attack = 0;  // 0 if nobody has thrown them yet
    int attack_bonus = 0;
    int sides = 0;  // of the dice for damage
    std::vector<int> damage{};
    int damage_bonus = 0;
};

/// A battle that goes on. The map waits until it is over. The active creature is the one that has
/// its turn now, it may be an enemy.
struct Battle {
    std::vector<Fighter> fighters;  // in the order of their turns
    int turn = 0;                   // a position in the list
    CreaturePtr target;             // where a move of the active one leads, null if to nobody
    CreaturePtr opponent;           // whom the active one has attacked in this turn
    BattleDice dice;
    std::string wallpaper;  // the picture behind the field

    Fighter* find(const CreaturePtr& creature) {
        const auto found = std::find_if(fighters.begin(), fighters.end(),
                                        [&](const Fighter& f) { return f.creature == creature; });
        return found == fighters.end() ? nullptr : &*found;
    }
};

struct Game {
    enum class State { Playing, LeftTome, PartyDied };

    Game(const GameFiles& game_files, Host& game_host, std::uint32_t seed)
        : files(game_files), host(game_host), random(seed) {}

    const GameFiles& files;
    PlayerFiles* player_files = nullptr;  // null: nothing is saved
    Host& host;
    Ruleset rules;
    GameOptions options;
    vb::Random random;
    State state = State::Playing;

    Tome tome;
    std::string tome_folder;     // "Tomes/The Hunt"
    std::string tome_file;       // "The Hunt.tom"
    std::shared_ptr<Area> area;  // null until the party enters the first one
    std::shared_ptr<Map> map = std::make_shared<Map>();
    std::shared_ptr<Encounter> encounter = std::make_shared<Encounter>();  // where the party is
    CreaturePtr active = std::make_shared<Creature>();  // the member of the party that acts
    Globals globals;
    RealTime real_time;

    Walk walk;
    Rest rest;
    std::shared_ptr<Battle> battle;  // null while the party is on the map
    int step_points = 0;             // ten of them are a turn
    int script_depth = 0;            // how many triggers run inside each other

    Point position() const { return {tome.map_x, tome.map_y}; }
    bool in_combat() const { return battle != nullptr; }
};

}  // namespace ors::core
