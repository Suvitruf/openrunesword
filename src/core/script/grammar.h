// The language of scripts. Files hold statements as numbers, authors of tomes read and write
// "If CreatureNow.Health > 0". Both directions go through one table, so they always fit.
//
// It is the language of the original editor, its manuals stay valid. 2004:Dm.Bas:502
// New here: "" is a quotation mark inside of a text, \n is a new line in it, "Wolf"#2 is the second
// Wolf, and #7 is a number that has no name.
#pragma once

#include <array>
#include <cstddef>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <vector>

#include "core/model/model.h"

namespace ors::core::script {

/// Where a script stands. This gives the names to the numbers, any part may be missing.
struct Scope {
    const Trigger* trigger = nullptr;
    const Area* area = nullptr;
    const Tome* tome = nullptr;
};

/// A list to choose from. What it offers may depend on what was chosen before.
enum class List {
    None,
    Loops,           // what a loop finds: CreatureA, ItemB
    Finds,           // the same and CreatureNow, CreatureTarget and so on
    Holders,         // where a loop looks for it
    References,      // all that Set can change
    SameReferences,  // what it can be set to
    Exits,
    OwnCreatures,  // of the trigger, by name
    OwnItems,
    OwnTriggers,
    CreaturePlaces,  // where a copy of a creature comes to
    ItemPlaces,
    TriggerPlaces,
    AllPlaces,
    Creatures,  // CreatureNow and the others
    Items,
    Triggers,
    FreeCreatures,  // all but CreatureNow
    FreeItems,
    Layers,
    Endings,  // of a spell
    Damages,
    Groups,
    Dialogs,
    Dice,
    Scenes,
    Directions,
    Motives,
    Enemies,  // the same without the target
    Origins,
    Effects,
    Speeds,
    EffectFrames,
    Frames,
    Traders,
    Winners,
    Maps,
    Areas,
    OtherAreas,  // for the only statement that counts from 0
    OtherMaps,
    OtherEncounters,
    Runes,
    Numbers,
};

/// What a text is about.
enum class Subject {
    Words,
    Speaker,
    Picture,
    Sound,
    Music,
    Video,
    Tile,
    Encounter,
    Theme,
    Map,
    Name,
};

/// One part of a statement.
struct Piece {
    enum class Kind {
        None,
        Word,    // always the same: Into, At
        Option,  // may be missing: Pause, Dead
        Variable,
        Cell,  // two variables: (Tome.MapX, 5)
        Operation,
        Text,
        Choice,
        Ending,  // a choice that may be missing
        Runes,   // up to six: (Fire, Air)
        Remark,  // all the rest
    };
    Kind kind = Kind::None;
    int at = 0;  // the first byte, or which part of the text, 0 is all of it
    std::string_view word{};
    List list = List::None;
    Subject subject = Subject::Words;
    bool writes = false;  // the statement changes this variable

    friend bool operator==(const Piece&, const Piece&) = default;
};

struct Syntax {
    std::string_view name;
    std::array<Piece, 7> pieces{};
    bool retired = false;  // the original editor does not know it any more

    std::span<const Piece> parts() const;
};

/// How many kinds of statements there are.
constexpr int statement_kinds = static_cast<int>(Op::MapRefresh) + 1;

/// Null for a number without a meaning.
const Syntax* syntax_of(int kind);

struct Choice {
    int code = 0;
    std::string name;
    bool is_own = false;  // an author gave this name, it stands in quotation marks
    bool is_old = false;  // still valid, but not worth offering
};
/// What can stand in this place. 2004:Bd.bas:404
std::vector<Choice> choices(const Scope& scope, const Statement& statement, const Piece& piece);

/// "Put CreatureNow.Health + 5 Into Local.IntegerA". 2004:Bd.bas:1045
std::string to_text(const Scope& scope, const Statement& statement);

/// Why a line is not a statement.
struct Mistake {
    enum class Kind {
        UnknownStatement,
        UnknownObject,    // what stands before the dot
        UnknownProperty,  // and after it
        ReadOnly,         // the statement writes there, but scripts can only read it
        UnknownOperation,
        UnknownChoice,
        TooLarge,  // numbers are from 0 to 255
        VariableExpected,
        WordExpected,
        TextExpected,
        TextNotClosed,
        ParenthesisExpected,
        ParenthesisNotClosed,
        BarInText,  // it divides the two texts of a statement
        TooLong,
        TooShort,
    };
    Kind kind;
    std::string found{};
    std::string expected{};
    std::size_t at = 0;  // where in the line, in bytes
};

/// Stands in a statement for each part that its line does not have, or has wrong.
constexpr int unknown_code = -1;

struct Parsed {
    Statement statement;  // with a mistake it is only good to look at
    std::optional<Mistake> mistake{};
};
/// Letter case does not matter. An empty line is a statement that does nothing.
Parsed parse(const Scope& scope, std::string_view line);

// ------------------------------------------------------------ For those who write scripts

/// Objects whose properties can stand in this place, first those that scripts need most. Numbers
/// and dice belong to them too, see Context, but no statement can write there.
std::vector<Choice> objects_for(const Piece& piece);
/// The properties of such an object, in the order of the alphabet.
std::vector<Choice> properties_for(const Piece& piece, int object);

/// What a line says for this choice: "Wolf"#2. The list is the one of choices().
std::string name_in_line(const std::vector<Choice>& list, const Choice& choice);
std::string in_quotes(std::string_view text);

/// The text of a statement may have two parts, this is the one that belongs to the piece.
std::string_view text_at(const Statement& statement, const Piece& piece);
void put_text_at(Statement& statement, const Piece& piece, std::string_view text);

/// What could stand at the end of a line that is not finished yet.
struct Suggestions {
    struct Word {
        std::string name;
        std::string after{};  // what always comes next: "." or " Into "
    };
    std::size_t from = 0;  // the word begins here, a part of it may be there already
    std::vector<Word> words{};
    std::optional<Subject> subject{};  // a text of the tome or the name of a file, in_quotes()
    std::string after{};               // for that text
    Statement statement{};             // as far as the line goes
};
/// The line ends where its author writes.
Suggestions suggest(const Scope& scope, std::string_view line);

}  // namespace ors::core::script
