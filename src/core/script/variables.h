// Variables of scripts: CreatureNow.Name, Local.IntegerA, Global.AttackRoll and 400 more.
#pragma once

#include <optional>
#include <string>
#include <string_view>
#include <vector>

#include "core/game/game.h"
#include "core/script/frame.h"
#include "core/script/value.h"

namespace ors::core::script {

/// Two bytes in a statement.
struct Variable {
    int context = 0;
    int number = 0;
    friend bool operator==(const Variable&, const Variable&) = default;
};

/// A context for each kind of objects, five numbers for Now, A, B, C and Target.
enum Context : int {
    TomeContext = 0,
    MapContext = 1,
    TileContext = 2,
    EncounterContext = 7,
    CreatureContext = 12,
    ItemContext = 17,
    TriggerContext = 22,
    LocalContext = 27,
    GlobalContext = 28,
    PositiveContext = 29,  // the number itself
    NegativeContext = 30,
    DiceContext = 31,  // a throw of dice, see Dice
    RandomContext = 32,
};

/// Encounter.IsActive. Whoever changes it has to look whether the party stands there.
constexpr int is_active_variable = 20;

/// Reading a variable without a meaning gives nothing, writing does nothing. 2004:Events.bas:1151
Value get(Game& game, Frame& frame, Variable variable);

/// Numbers do not overflow, they stop at the limits: a byte holds 0 to 255, others -32000 to
/// 32000. A text that is not a number is zero there. 2004:Events.bas:1912
void put(Game& game, Frame& frame, Variable variable, const Value& value);

/// How much of Creature.Strength and Creature.Agility is a bonus that spells and curses give for a
/// time. Reading adds it, writing does not take it away. Zero for other variables.
int passing_bonus(Frame& frame, Variable variable);

/// "CreatureNow.Name", "Local.ByteA", "2d6+1", "-5".
std::string name_of(Variable variable);

/// "CreatureNow", "Pos". Empty if there is no such context.
std::string context_name(int context);

/// Variables that have a name, in the order of their numbers. 256 of them if they are numbers.
struct NamedVariable {
    int number;
    std::string name;
};
std::vector<NamedVariable> variables_of(int context);

/// Scripts can only read it, an editor should not let them write there. frmTriggerProp.frm:2324
bool is_read_only(Variable variable);

/// The context with this name, -1 if there is none. Letter case does not matter here.
int find_context(std::string_view name);
/// The number of a variable. Those without a name can be called by the number itself.
std::optional<int> find_variable_number(int context, std::string_view name);

/// The variable that a text mentions, for example "CreatureNow" and "Name". Letter case matters.
std::optional<Variable> find_variable(std::string_view context, std::string_view name);

}  // namespace ors::core::script
