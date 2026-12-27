#include "core/script/grammar.h"

#include <algorithm>
#include <format>
#include <iterator>
#include <utility>

#include "core/script/objects.h"
#include "core/script/value.h"
#include "core/script/variables.h"
#include "core/text.h"

namespace ors::core::script {
namespace {

// ------------------------------------------------------------------------------ The table

constexpr Piece word(std::string_view text) { return {.kind = Piece::Kind::Word, .word = text}; }
constexpr Piece option(std::string_view text, int at) {
    return {.kind = Piece::Kind::Option, .at = at, .word = text};
}
constexpr Piece variable(int at) { return {.kind = Piece::Kind::Variable, .at = at}; }
constexpr Piece target(int at) { return {.kind = Piece::Kind::Variable, .at = at, .writes = true}; }
constexpr Piece cell() { return {.kind = Piece::Kind::Cell}; }
constexpr Piece operation() { return {.kind = Piece::Kind::Operation, .at = 2}; }
constexpr Piece text(Subject subject = Subject::Words, int part = 0) {
    return {.kind = Piece::Kind::Text, .at = part, .subject = subject};
}
constexpr Piece choice(List list, int at) {
    return {.kind = Piece::Kind::Choice, .at = at, .list = list};
}
constexpr Piece ending(List list, int at) {
    return {.kind = Piece::Kind::Ending, .at = at, .list = list};
}
constexpr Piece runes() { return {.kind = Piece::Kind::Runes, .list = List::Runes}; }
constexpr Piece remark() { return {.kind = Piece::Kind::Remark}; }

// 2004:Dm.Bas:502, Dm.Bas:418. In the order of Op.
constexpr Syntax syntaxes[]{
    {"", {}},
    {"Label", {variable(0)}},
    {"If", {variable(0), operation(), variable(3)}},
    {"Else", {}},
    {"ElseIf", {variable(0), operation(), variable(3)}},
    {"And", {variable(0), operation(), variable(3)}},
    {"Or", {variable(0), operation(), variable(3)}},
    {"EndIf", {}},
    {"While", {variable(0), operation(), variable(3)}},
    {"ForEach", {choice(List::Loops, 0), word("In"), choice(List::Holders, 1)}},
    {"Next", {}},
    {"Branch", {variable(0)}},
    {"Put", {variable(0), operation(), variable(3), word("Into"), target(5)}},
    {"Set", {choice(List::References, 0), word("="), choice(List::SameReferences, 1)}},
    {"Select", {variable(0)}},
    {"Case", {variable(0)}},
    {"EndSelect", {}},
    {"Exit", {choice(List::Exits, 0)}},
    {"CopyCreature",
     {choice(List::OwnCreatures, 0), word("Into"), choice(List::CreaturePlaces, 1)}},
    {"CopyItem", {choice(List::OwnItems, 0), word("Into"), choice(List::ItemPlaces, 1)}},
    {"CopyTrigger", {choice(List::OwnTriggers, 0), word("Into"), choice(List::TriggerPlaces, 1)}},
    {"CopyTile", {text(Subject::Tile), word("Level"), choice(List::Layers, 2), word("At"), cell()}},
    {"CopyText", {text(), word("Into"), target(0)}},
    {"Runes", {runes(), ending(List::Endings, 6)}},
    {"AddFactoid", {text()}},
    {"AddJournalEntry", {text()}},
    {"Destroy", {choice(List::Finds, 0), word("In"), choice(List::Holders, 1)}},
    {"CombatApplyDamage", {variable(3), word("To"), choice(List::Creatures, 0)}},
    {"CombatRollAttack", {choice(List::Damages, 5), word("Bonus"), variable(0)}},
    {"CombatRollDamage",
     {choice(List::Damages, 5), word("Damaged"), variable(0), option("Check", 2)}},
    {"DestroyFactoid", {text()}},
    {"TargetCreature",
     {choice(List::FreeCreatures, 0), word("In"), choice(List::Groups, 1), word("Within"),
      variable(3), option("Dead", 2)}},
    {"TargetItem", {choice(List::FreeItems, 0)}},
    {"PlaySound", {text(Subject::Sound), option("Pause", 0)}},
    {"PlayMusic", {text(Subject::Music), option("Pause", 0)}},
    {"MoveParty", {word("To"), choice(List::Maps, 5), word("At"), cell()}},
    {"DialogShow",
     {text(Subject::Speaker, 1), choice(List::Dialogs, 0), word("Says"), text(Subject::Words, 2)}},
    {"DialogReply", {text()}},
    {"DialogAccept", {target(0)}},
    {"DialogDice",
     {text(Subject::Speaker, 1), choice(List::Dice, 2), word("Says"), text(Subject::Words, 2),
      word("Into"), target(0)}},
    {"DialogHide", {}},
    {"CutScene",
     {text(Subject::Words, 1), word("Picture"), text(Subject::Picture, 2), word("As"),
      choice(List::Scenes, 0)}},
    {"QueRunes", {runes(), option("Check", 6)}},
    {"CombatMove", {choice(List::Directions, 0), choice(List::Motives, 1)}},
    // The words are those of the port, the original only runs it: 2004:Events.bas:625
    {"CombatAttack",
     {text(), word("As"), choice(List::Numbers, 0), word("Damage"), variable(3)},
     true},
    {"CombatTarget", {choice(List::Enemies, 0)}},
    {"PlaySFX",
     {text(Subject::Picture), word("As"), choice(List::Origins, 0), choice(List::Effects, 1),
      choice(List::Speeds, 2), word("Frames"), choice(List::EffectFrames, 3)}},
    {"Sorcery", {variable(0)}},
    {"DialogBuySell", {choice(List::Traders, 2), word("Rate"), variable(0)}},
    {"TargetEncounterInArea",
     {choice(List::OtherAreas, 0), word("Map"), choice(List::OtherMaps, 1), word("Named"),
      choice(List::OtherEncounters, 2)}},
    {"ExecTrigger", {choice(List::OwnTriggers, 0)}},
    {"DialogAcceptText", {target(0)}},
    {"CombatStart", {}},
    {"Let", {target(0), word("="), variable(3)}},
    {"'", {remark()}},
    {"RandomizeEncounter", {text(Subject::Encounter)}},
    {"RandomTheme", {text(Subject::Theme)}},
    {"AwardExperience", {variable(5), word("To"), choice(List::Winners, 0)}},
    {"MoveItem",
     {choice(List::Items, 0), word("From"), choice(List::ItemPlaces, 1), word("To"),
      choice(List::ItemPlaces, 3), option("Copy", 2)}},
    {"AddQuest", {text(Subject::Name, 1), word("As"), text(Subject::Words, 2)}},
    {"RemoveQuest", {text(Subject::Name)}},
    {"RemoveTopic", {text()}},
    {"CombatAttackWithWeapon", {}},
    {"CombatAttackWithSpecial", {text(), word("As"), variable(5)}},
    {"MovePartyMapName",
     {word("To"), text(Subject::Map), choice(List::Areas, 2), word("At"), cell()}},
    {"MoveCreature",
     {choice(List::Creatures, 0), word("From"), choice(List::AllPlaces, 1), word("To"),
      choice(List::AllPlaces, 3), option("Copy", 2)}},
    {"IfText", {variable(0), operation(), text()}},
    {"TargetEncounter", {text(Subject::Encounter)}},
    {"TargetTile", {word("At"), cell()}},
    {"PlayVideo", {text(Subject::Video), option("Pause", 0)}},
    {"Find",
     {choice(List::Loops, 0), word("In"), choice(List::Holders, 1), word("Named"),
      text(Subject::Name)}},
    {"CallTrigger", {choice(List::Triggers, 0), word("In"), choice(List::TriggerPlaces, 1)}},
    {"CombatAnimation",
     {text(Subject::Picture), word("For"), choice(List::Creatures, 0), word("Frames"),
      choice(List::Frames, 1)}},
    {"MapAnimation",
     {text(Subject::Picture), word("Frames"), choice(List::Frames, 2), word("Level"),
      choice(List::Layers, 5), word("At"), cell()}},
    {"MapRefresh", {}},
};
static_assert(std::size(syntaxes) == statement_kinds);

// ------------------------------------------------------------------------------ The lists

using Names = std::span<const std::string_view>;

// 2004:Bd.bas:470
constexpr std::string_view slots[]{"Now", "A", "B", "C", "Target"};
constexpr std::string_view reference_kinds[]{"Creature", "Encounter", "Item", "Tile", "Trigger"};
constexpr std::string_view exits[]{"Trigger", "Loop", "Abort"};
constexpr std::string_view layers[]{"Bottom",     "BottomFlip", "Middle",
                                    "MiddleFlip", "Top",        "TopFlip"};
constexpr std::string_view rune_names[]{"",      "Blood",  "Bile",    "Oil",  "Nectar", "Fire",
                                        "Earth", "Water",  "Air",     "Time", "Moons",  "Suns",
                                        "Space", "Insect", "Man",     "Fish", "Animal", "Twilight",
                                        "Abyss", "Dreams", "Eternium"};
constexpr std::string_view endings[]{"", "Fail", "Save", "FailSave"};
constexpr std::string_view damages[]{"Normal", "Sharp", "Blunt", "Cold", "Fire",
                                     "Evil",   "Holy",  "Magic", "Mind"};
constexpr std::string_view groups[]{"Any", "Party", "EncounterNow"};
constexpr std::string_view dialogs[]{"Normal", "BriefBox", "ReplyPick", "ReplyText", "BriefLine"};
constexpr std::string_view scenes[]{"PicLeftTextRight", "PicRightTextLeft", "PicTopTextBottom",
                                    "PicBottomTextTop", "PicCenter",        "TextCenter"};
constexpr std::string_view directions[]{"Toward", "AwayFrom"};
constexpr std::string_view motives[]{"Closest", "Farthest", "Strongest",
                                     "Weakest", "Random",   "CreatureTarget"};
constexpr std::string_view origins[]{"Head", "Center"};
constexpr std::string_view effects[]{"Fling", "Stream", "BurstHere", "BurstThere", "Down"};
constexpr std::string_view speeds[]{"Fast", "Medium", "Slow"};
constexpr std::string_view traders[]{"CreatureNow", "EncounterNow", "TriggerNow"};
constexpr std::string_view winners[]{"Party",     "CreatureNow", "CreatureA",
                                     "CreatureB", "CreatureC",   "CreatureTarget"};

constexpr int most_codes = 256;  // a byte

std::string slot_name(std::string_view kind, int slot) {
    return std::string(kind).append(slots[slot]);
}

std::string_view owner_name(Owner owner) {
    switch (owner) {
        case Owner::Creature: return "Creature";
        case Owner::Encounter: return "Encounter";
        case Owner::Item: return "Item";
        case Owner::Trigger: return "Trigger";
        case Owner::Tome: break;
    }
    return "Party";
}

std::string element_name(int code) {
    constexpr std::string_view kinds[]{"Creature", "Item", "Trigger"};
    const Element element = element_of(code);
    return slot_name(kinds[static_cast<std::size_t>(element.kind)], element.slot);
}

/// What a loop looks for cannot be everywhere. 2004:Bd.bas:556
bool can_hold(Owner owner, Element::Kind kind) {
    switch (kind) {
        case Element::Kind::Creature:
            return owner == Owner::Encounter || owner == Owner::Trigger || owner == Owner::Tome;
        case Element::Kind::Item: return owner != Owner::Tome;
        case Element::Kind::Trigger: break;
    }
    return true;
}

class Choices {
public:
    void add(int code, std::string name) {
        list_.push_back({.code = code, .name = std::move(name)});
    }

    void add_names(Names names) {
        for (std::size_t i = 0; i < names.size(); ++i) {
            add(static_cast<int>(i), std::string(names[i]));
        }
    }
    void add_numbers(int first, int last, int first_code) {
        for (int number = first; number <= last; ++number) {
            add(first_code + number - first, std::to_string(number));
        }
    }
    void add_slots(std::string_view kind, int first_slot, int count) {
        for (int i = 0; i < count; ++i) {
            add(i, slot_name(kind, first_slot + i));
        }
    }
    void add_elements(int count) {
        for (int code = 0; code < count; ++code) {
            add(code, element_name(code));
        }
    }
    /// All places of an order that satisfy the condition.
    void add_places(Order order, auto condition) {
        for (int code = 0;; ++code) {
            const Place place = place_of(order, code);
            if (place.slot < 0) {
                break;
            }
            if (condition(place.owner)) {
                add(code, place.owner == Owner::Tome
                              ? std::string("Party")
                              : slot_name(owner_name(place.owner), place.slot));
            }
        }
    }
    /// Names that authors gave. The code is the number, or one less.
    template <class T>
    void add_own(const Collection<T>& elements, int difference = 0) {
        for (const auto& element : elements) {
            const int code = element->index - difference;
            if (code >= 0 && code < most_codes) {
                list_.push_back({.code = code, .name = element->name, .is_own = true});
            }
        }
    }
    void add_nobody() { list_.push_back({.code = 0, .name = "None", .is_own = true}); }
    void add_old(int code, std::string name) {
        list_.push_back({.code = code, .name = std::move(name), .is_old = true});
    }

    std::vector<Choice> take() { return std::move(list_); }

private:
    std::vector<Choice> list_;
};

/// Areas, maps and encounters that TargetEncounterInArea names one after another. It finds them by
/// their numbers, counted from 0. Events.bas:732
const Plot* chosen_plot(const Scope& scope, const Statement& statement) {
    const auto area = scope.tome ? scope.tome->areas.find(statement.b[0] + 1) : nullptr;
    return area ? area->plot.get() : nullptr;
}

const Choice* find_code(const std::vector<Choice>& list, int code) {
    const auto found = std::ranges::find(list, code, &Choice::code);
    return found == list.end() ? nullptr : &*found;
}

/// Numbers may begin with zeros, the original writes "08".
std::string_view without_zeros(std::string_view number) {
    const bool is_number =
        !number.empty() && std::ranges::all_of(number, [](char c) { return c >= '0' && c <= '9'; });
    while (is_number && number.size() > 1 && number.front() == '0') {
        number.remove_prefix(1);
    }
    return number;
}

const Choice* find_name(const std::vector<Choice>& list, std::string_view name) {
    const auto found = std::ranges::find_if(
        list, [&](const Choice& choice) { return equal_ignoring_case(choice.name, name); });
    return found == list.end() ? nullptr : &*found;
}

// ----------------------------------------------------------------------------- To words

/// New lines and the sign for them. The rest stays, also "C:\games".
std::string escaped(std::string_view text) {
    std::string result;
    result.reserve(text.size());
    for (std::size_t i = 0; i < text.size(); ++i) {
        const char next = i + 1 < text.size() ? text[i + 1] : '\0';
        if (text[i] == '\r' && next == '\n') {
            continue;
        }
        if (text[i] == '\r' || text[i] == '\n') {
            result += "\\n";
        } else if (text[i] == '\\' && (next == '\\' || next == 'n' || next == '\0')) {
            result += "\\\\";
        } else {
            result += text[i];
        }
    }
    return result;
}

/// The first part, or everything behind the first bar.
std::string_view half_of(std::string_view text, int part) {
    const auto bar = text.find('|');
    if (part == 0) {
        return text;
    }
    if (part == 1) {
        return text.substr(0, bar);
    }
    return bar == std::string_view::npos ? std::string_view() : text.substr(bar + 1);
}

std::string choice_text(const Scope& scope, const Statement& statement, const Piece& piece) {
    const int code = statement.b[static_cast<std::size_t>(piece.at)];
    const std::vector<Choice> list = choices(scope, statement, piece);
    const Choice* found = find_code(list, code);
    return found ? name_in_line(list, *found) : std::format("#{}", code);
}

/// "(Blood, Fire)"
std::string runes_text(const Statement& statement) {
    std::string result;
    std::size_t count = 6;
    while (count > 0 && statement.b[count - 1] == 0) {
        --count;
    }
    for (std::size_t i = 0; i < count; ++i) {
        const auto rune = static_cast<std::size_t>(statement.b[i]);
        result += i == 0 ? "" : ", ";
        result +=
            rune < std::size(rune_names) ? std::string(rune_names[rune]) : std::format("#{}", rune);
    }
    return '(' + result + ')';
}

/// Empty if nothing has to be written here.
std::string piece_text(const Scope& scope, const Statement& statement, const Piece& piece) {
    const auto at = static_cast<std::size_t>(piece.at);
    const auto& b = statement.b;
    switch (piece.kind) {
        case Piece::Kind::Word: return std::string(piece.word);
        case Piece::Kind::Option: return b[at] > 0 ? std::string(piece.word) : std::string();
        case Piece::Kind::Variable: return name_of(Variable{b[at], b[at + 1]});
        case Piece::Kind::Cell:
            return std::format("({}, {})", name_of(Variable{b[0], b[1]}),
                               name_of(Variable{b[3], b[4]}));
        case Piece::Kind::Operation: return std::string(name_of(static_cast<Operation>(b[at])));
        case Piece::Kind::Text: return in_quotes(half_of(statement.text, piece.at));
        case Piece::Kind::Choice: return choice_text(scope, statement, piece);
        case Piece::Kind::Ending:
            return b[at] > 0 ? choice_text(scope, statement, piece) : std::string();
        case Piece::Kind::Runes: return runes_text(statement);
        case Piece::Kind::Remark: return escaped(statement.text);
        case Piece::Kind::None: break;
    }
    return {};
}

// --------------------------------------------------------------------------- From words

constexpr bool is_digit(char c) { return c >= '0' && c <= '9'; }
constexpr bool is_space(char c) { return c == ' ' || c == '\t'; }

/// Letters, digits and what else names consist of. Also all letters that are not English.
constexpr bool is_in_word(char c) {
    return is_digit(c) || (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || c == '.' ||
           c == '%' || c == '#' || c == '_' || c == '\'' || static_cast<unsigned char>(c) >= 0x80;
}

/// Goes over a line from left to right.
class Reader {
public:
    explicit Reader(std::string_view line) : line_(line) { skip_spaces(); }

    std::size_t at() const { return at_; }
    bool at_end() const { return at_ >= line_.size(); }
    /// The line ends right behind the last word, so the word may be unfinished.
    bool ends_with_word() const { return at_end() && (line_.empty() || !is_space(line_.back())); }
    char next() const { return at_end() ? '\0' : line_[at_]; }
    std::string_view rest() const { return line_.substr(at_); }
    std::string_view from(std::size_t at) const { return line_.substr(at); }

    /// What stands here, for a message about a mistake.
    std::string here() const {
        const std::string_view text = rest();
        return std::string(text.substr(0, text.find(' ')));
    }

    bool take(char c) {
        if (next() != c) {
            return false;
        }
        ++at_;
        skip_spaces();
        return true;
    }

    std::string_view take_word() {
        const std::size_t from = at_;
        while (!at_end() && is_in_word(line_[at_])) {
            ++at_;
        }
        return finish(from);
    }

    /// A word, but also "-5" and "2d6+1".
    std::string_view take_variable() {
        const std::size_t from = at_;
        at_ += next() == '-' ? 1 : 0;
        while (!at_end() && is_in_word(line_[at_])) {
            ++at_;
        }
        const std::string_view word = line_.substr(from, at_ - from);
        const std::string_view dice = word.substr(word.find('.') + 1);  // also if there is no dot
        if (next() == '+' && at_ + 1 < line_.size() && is_digit(line_[at_ + 1]) &&
            Dice::from_text(dice)) {
            ++at_;
            while (is_digit(next())) {
                ++at_;
            }
        }
        return finish(from);
    }

    std::string_view take_operation() {
        constexpr std::string_view signs = "=+-*/<>";
        if (signs.find(next()) == std::string_view::npos || at_end()) {
            return take_word();
        }
        const std::size_t from = at_++;
        const std::string_view two = line_.substr(from, 2);
        at_ += two == "<=" || two == ">=" || two == "<>" ? 1 : 0;
        return finish(from);
    }

    /// Nothing if the quotation marks are not closed.
    std::optional<std::string> take_quoted() {
        std::string text;
        for (std::size_t i = at_ + 1; i < line_.size(); ++i) {
            const char c = line_[i];
            const char after = i + 1 < line_.size() ? line_[i + 1] : '\0';
            if (c == '"' && after != '"') {
                at_ = i + 1;
                return text;
            }
            i += c == '"' ? 1 : append(text, c, after);
            text += c == '"' ? "\"" : "";
        }
        return std::nullopt;
    }

    std::string take_remark() {
        std::string text;
        for (std::size_t i = at_; i < line_.size(); ++i) {
            i += append(text, line_[i], i + 1 < line_.size() ? line_[i + 1] : '\0');
        }
        at_ = line_.size();
        return text;
    }

    void skip_spaces() {
        while (!at_end() && is_space(line_[at_])) {
            ++at_;
        }
    }

private:
    /// One character, or two that mean one. Returns how many to skip.
    static std::size_t append(std::string& text, char c, char after) {
        if (c == '\\' && after == 'n') {
            text += "\r\n";
            return 1;
        }
        text += c;
        return c == '\\' && after == '\\' ? 1 : 0;
    }

    std::string_view finish(std::size_t from) {
        const std::string_view word = line_.substr(from, at_ - from);
        skip_spaces();
        return word;
    }

    std::string_view line_;
    std::size_t at_ = 0;
};

using Failure = std::optional<Mistake>;

/// Reads the pieces of one line. The first mistake counts. If there only is no such name, the rest
/// of the line is read all the same.
class Parser {
public:
    Parser(const Scope& scope, std::string_view line) : scope_(scope), reader_(line) {}

    Parsed parse() {
        statement_.kind = static_cast<int>(Op::None);
        if (Failure failure = read_line()) {
            return {statement_, std::move(failure)};
        }
        return {statement_, std::move(warning_)};
    }

    /// Reads as far as the line goes.
    Suggestions suggest() {
        start_ = reader_.at();
        if (reader_.next() == '\'') {
            return {};
        }
        const std::string_view name = reader_.take_word();
        if (reader_.ends_with_word()) {
            Suggestions result{.from = start_};
            for (const Syntax& syntax : syntaxes) {
                if (!syntax.name.empty() && syntax.name != "'" && !syntax.retired) {
                    result.words.push_back({std::string(syntax.name), between(syntax.parts(), 0)});
                }
            }
            return result;
        }
        const Syntax* syntax = find_syntax(name);
        const auto pieces = syntax ? syntax->parts() : std::span<const Piece>();
        statement_.kind = syntax ? static_cast<int>(syntax - syntaxes) : 0;
        for (std::size_t i = 0; i < pieces.size(); ++i) {
            const Piece::Kind kind = pieces[i].kind;
            start_ = reader_.at();
            if (reader_.at_end() && (kind == Piece::Kind::Cell || kind == Piece::Kind::Runes)) {
                return {.from = start_, .words = {{"("}}};
            }
            const Failure failure =
                reader_.at_end() ? mistake(Mistake::Kind::TooShort) : read(pieces[i]);
            const bool is_open = failure && failure->kind == Mistake::Kind::TextNotClosed;
            const bool is_new = failure && reader_.at_end() && start_ == reader_.at();
            if (is_open || is_new || reader_.ends_with_word()) {
                const bool is_finished = !failure && kind == Piece::Kind::Text;
                return is_finished ? Suggestions() : suggest(pieces, i);
            }
            if (failure) {
                break;
            }
        }
        return {};
    }

private:
    int& byte(int at) { return statement_.b[static_cast<std::size_t>(at)]; }

    Mistake mistake(Mistake::Kind kind, std::string found = {}, std::string expected = {}) const {
        return {kind, std::move(found), std::move(expected), reader_.at()};
    }

    Failure read_line() {
        if (reader_.at_end()) {
            return {};
        }
        if (reader_.next() == '\'') {
            return read_remark();
        }
        const std::string found = reader_.here();
        const Syntax* syntax = find_syntax(reader_.take_word());
        if (!syntax) {
            return Mistake{Mistake::Kind::UnknownStatement, found, {}, 0};
        }
        statement_.kind = static_cast<int>(syntax - syntaxes);
        for (const Piece& piece : syntax->parts()) {
            forget(piece);
        }
        for (const Piece& piece : syntax->parts()) {
            if (reader_.at_end() && !is_optional(piece)) {
                return first_ ? first_
                              : mistake(Mistake::Kind::TooShort, {}, std::string(piece.word));
            }
            if (Failure failure = read(piece)) {
                return first_ ? first_ : failure;
            }
        }
        if (!reader_.at_end() && !first_) {
            return mistake(Mistake::Kind::TooLong, std::string(reader_.rest()));
        }
        return first_;
    }

    /// Nobody knows yet what the line says here.
    void forget(const Piece& piece) {
        switch (piece.kind) {
            case Piece::Kind::Variable: byte(piece.at) = byte(piece.at + 1) = unknown_code; break;
            case Piece::Kind::Cell:
                for (const int at : {0, 1, 3, 4}) {
                    byte(at) = unknown_code;
                }
                break;
            case Piece::Kind::Operation:
            case Piece::Kind::Choice: byte(piece.at) = unknown_code; break;
            default: break;
        }
    }

    /// There is a word, only not one that the game knows. What comes after it may be right.
    Failure go_on_after(Mistake mistake) {
        if (!first_) {
            first_ = std::move(mistake);
        }
        return {};
    }

    static const Syntax* find_syntax(std::string_view name) {
        const auto found = std::ranges::find_if(syntaxes, [&](const Syntax& candidate) {
            return !name.empty() && equal_ignoring_case(candidate.name, name);
        });
        return found == std::end(syntaxes) ? nullptr : &*found;
    }

    static bool is_optional(const Piece& piece) {
        return piece.kind == Piece::Kind::Option || piece.kind == Piece::Kind::Ending;
    }

    /// What always stands in front of the next thing that its author has to think about.
    static std::string between(std::span<const Piece> pieces, std::size_t next) {
        std::string result;
        for (; next < pieces.size() && pieces[next].kind == Piece::Kind::Word; ++next) {
            result.append(" ").append(pieces[next].word);
        }
        if (next == pieces.size() || is_optional(pieces[next])) {
            return result;
        }
        const Piece::Kind kind = pieces[next].kind;
        return result + (kind == Piece::Kind::Text                                 ? " \""
                         : kind == Piece::Kind::Cell || kind == Piece::Kind::Runes ? " ("
                                                                                   : " ");
    }

    /// For the piece where the line ends. What comes behind it is the same for all its words.
    Suggestions suggest(std::span<const Piece> pieces, std::size_t i) const {
        const Piece& piece = pieces[i];
        Suggestions result{.from = start_, .statement = statement_};
        std::string after = between(pieces, i + 1);
        const auto add = [&](std::string name) {
            result.words.push_back({std::move(name), after});
        };
        switch (piece.kind) {
            case Piece::Kind::Word:
            case Piece::Kind::Option: add(std::string(piece.word)); break;
            case Piece::Kind::Cell:
                after = is_first_of_cell_ ? ", " : ")" + after;
                suggest_variable(piece, after, result);
                break;
            case Piece::Kind::Variable: suggest_variable(piece, after, result); break;
            case Piece::Kind::Operation:
                for (int code = 0; code <= static_cast<int>(Operation::NotEqual); ++code) {
                    add(std::string(name_of(static_cast<Operation>(code))));
                }
                break;
            case Piece::Kind::Text:
                result.subject = piece.subject;
                result.after = after;
                break;
            case Piece::Kind::Choice:
            case Piece::Kind::Ending: {
                const bool are_numbers = piece.list == List::Numbers ||
                                         piece.list == List::Frames ||
                                         piece.list == List::EffectFrames;
                const std::vector<Choice> list =
                    are_numbers ? std::vector<Choice>() : choices(scope_, statement_, piece);
                for (const Choice& choice : list) {
                    if (!choice.name.empty() && !choice.is_old) {
                        add(name_in_line(list, choice));
                    }
                }
                break;
            }
            case Piece::Kind::Runes:
                after.clear();  // a comma or the end, that is for the author to decide
                for (const std::string_view rune : std::span(rune_names).subspan(1)) {
                    add(std::string(rune));
                }
                break;
            case Piece::Kind::Remark:
            case Piece::Kind::None: break;
        }
        return result;
    }

    /// First an object, then its property. Numbers and dice speak for themselves.
    void suggest_variable(const Piece& piece, const std::string& after, Suggestions& result) const {
        const std::string_view word = reader_.from(start_);
        const auto dot = word.find('.');
        const bool has_object = dot != std::string_view::npos;
        const int object = has_object ? find_context(word.substr(0, dot)) : -1;
        const auto is_number = [](int context) {
            return context >= PositiveContext && context <= DiceContext;
        };
        if (has_object && (object < 0 || object >= PositiveContext)) {
            return;
        }
        for (Choice& choice : has_object ? properties_for(piece, object) : objects_for(piece)) {
            if (has_object || !is_number(choice.code)) {
                result.words.push_back({std::move(choice.name), has_object ? after : "."});
            }
        }
        result.from += has_object ? dot + 1 : 0;
    }

    Failure read_remark() {
        statement_.kind = static_cast<int>(Op::Comment);
        std::string_view rest = reader_.rest().substr(1);
        if (rest.starts_with(' ')) {
            rest.remove_prefix(1);
        }
        Reader reader(rest);
        // The reader skips spaces, but here they belong to the text.
        const std::size_t spaces = reader.at();
        statement_.text = std::string(rest.substr(0, spaces)) + reader.take_remark();
        return {};
    }

    Failure read(const Piece& piece) {
        switch (piece.kind) {
            case Piece::Kind::Word: return read_word(piece);
            case Piece::Kind::Option: return read_option(piece);
            case Piece::Kind::Variable: return read_variable(piece.at, piece.writes);
            case Piece::Kind::Cell: return read_cell();
            case Piece::Kind::Operation: return read_operation(piece.at);
            case Piece::Kind::Text: return read_text(piece.at);
            case Piece::Kind::Choice: return read_choice(piece);
            case Piece::Kind::Ending: return reader_.at_end() ? Failure() : read_choice(piece);
            case Piece::Kind::Runes: return read_runes();
            case Piece::Kind::Remark:
            case Piece::Kind::None: break;
        }
        return {};
    }

    Failure read_word(const Piece& piece) {
        const Mistake wrong =
            mistake(Mistake::Kind::WordExpected, reader_.here(), std::string(piece.word));
        const std::string_view found =
            piece.word == "=" ? reader_.take_operation() : reader_.take_word();
        return equal_ignoring_case(found, piece.word) ? Failure() : wrong;
    }

    Failure read_option(const Piece& piece) {
        if (reader_.at_end()) {
            return {};
        }
        byte(piece.at) = 1;
        return read_word(piece);
    }

    Failure read_variable(int at, bool writes = false) {
        const std::size_t start = reader_.at();
        start_ = start;
        const std::string here = reader_.here();
        const std::string token(reader_.take_variable());
        const auto fail = [&](Mistake::Kind kind, std::string found, std::string expected = {}) {
            return Mistake{kind, std::move(found), std::move(expected), start};
        };
        if (token.empty()) {
            return fail(Mistake::Kind::VariableExpected, here);
        }
        const auto dot = token.find('.');
        const std::string object = token.substr(0, dot);
        const std::string property = dot == std::string::npos ? "" : token.substr(dot + 1);
        Variable& result = last_variable_;
        if (dot == std::string::npos) {
            const bool is_negative = object.front() == '-';
            const std::string_view digits = std::string_view(object).substr(is_negative ? 1 : 0);
            if (!digits.empty() && std::ranges::all_of(digits, is_digit)) {
                result = {is_negative ? NegativeContext : PositiveContext, whole_number(digits)};
                if (result.number >= most_codes) {
                    byte(at) = result.context;
                    byte(at + 1) = most_codes - 1;
                    return go_on_after(fail(Mistake::Kind::TooLarge, token));
                }
            } else if (const auto dice = Dice::from_text(object); dice && dice->code()) {
                result = {DiceContext, *dice->code()};
            } else {
                return fail(Mistake::Kind::VariableExpected, here);
            }
        } else {
            const int context = find_context(object);
            if (context < 0) {
                return go_on_after(fail(Mistake::Kind::UnknownObject, object));
            }
            const auto number = find_variable_number(context, property);
            if (!number) {
                byte(at) = context;
                return go_on_after(fail(Mistake::Kind::UnknownProperty, property, object));
            }
            result = {context, *number};
        }
        byte(at) = result.context;
        byte(at + 1) = result.number;
        if (writes && is_read_only(result) && !warning_) {
            warning_ = fail(Mistake::Kind::ReadOnly, token);
        }
        return {};
    }

    static int whole_number(std::string_view digits) {
        int number = 0;
        for (const char digit : digits) {
            number = std::min(number * 10 + (digit - '0'), most_codes);
        }
        return number;
    }

    /// The original does not need the comma to have a space on any side.
    Failure read_cell() {
        if (!reader_.take('(')) {
            return mistake(Mistake::Kind::ParenthesisExpected, reader_.here(), "(");
        }
        for (const int at : {0, 3}) {
            is_first_of_cell_ = at == 0;
            if (Failure failure = read_variable(at)) {
                return failure;
            }
            const char mark = at == 0 ? ',' : ')';
            if (!reader_.take(mark)) {
                return mistake(
                    at == 0 ? Mistake::Kind::WordExpected : Mistake::Kind::ParenthesisNotClosed,
                    reader_.here(), std::string(1, mark));
            }
        }
        return {};
    }

    Failure read_operation(int at) {
        const Mistake wrong = mistake(Mistake::Kind::UnknownOperation, reader_.here());
        const std::string_view found = reader_.take_operation();
        for (int i = 0; i <= static_cast<int>(Operation::NotEqual); ++i) {
            if (equal_ignoring_case(name_of(static_cast<Operation>(i)), found)) {
                byte(at) = i;
                return {};
            }
        }
        return wrong;
    }

    Failure read_text(int part) {
        if (reader_.next() != '"') {
            return mistake(Mistake::Kind::TextExpected, reader_.here());
        }
        const Mistake not_closed =
            mistake(Mistake::Kind::TextNotClosed, std::string(reader_.rest()));
        const Mistake with_bar = mistake(Mistake::Kind::BarInText);
        const std::optional<std::string> found = reader_.take_quoted();
        if (!found) {
            return not_closed;
        }
        reader_.skip_spaces();
        if (part > 0 && found->find('|') != std::string::npos) {
            return with_bar;
        }
        statement_.text += (part == 2 ? "|" : "") + *found;
        return {};
    }

    Failure read_choice(const Piece& piece) {
        const Mistake wrong = mistake(Mistake::Kind::UnknownChoice, reader_.here());
        const std::vector<Choice> list = choices(scope_, statement_, piece);
        std::string name;
        if (reader_.next() == '"') {
            const Mistake not_closed =
                mistake(Mistake::Kind::TextNotClosed, std::string(reader_.rest()));
            std::optional<std::string> found = reader_.take_quoted();
            if (!found) {
                return not_closed;
            }
            name = std::move(*found);
        }
        const std::string_view word = reader_.next() == ' ' ? "" : reader_.take_word();
        reader_.skip_spaces();
        if (word.starts_with('#')) {
            const std::string_view digits = word.substr(1);
            if (digits.empty() || !std::ranges::all_of(digits, is_digit) ||
                whole_number(digits) >= most_codes) {
                return wrong;
            }
            byte(piece.at) = whole_number(digits);
            return {};
        }
        const Choice* found = find_name(list, word.empty() ? name : without_zeros(word));
        if (!found) {
            Mistake unknown = wrong;
            unknown.found = word.empty() ? name : std::string(word);
            return go_on_after(std::move(unknown));
        }
        byte(piece.at) = found->code;
        return {};
    }

    Failure read_runes() {
        if (!reader_.take('(')) {
            return mistake(Mistake::Kind::ParenthesisExpected, reader_.here(), "(");
        }
        constexpr int most_runes = 6;
        start_ = reader_.at();
        for (int i = 0; !reader_.take(')'); ++i) {
            if (reader_.at_end()) {
                return mistake(Mistake::Kind::ParenthesisNotClosed, {}, ")");
            }
            if (i > 0 && !reader_.take(',')) {
                return mistake(Mistake::Kind::WordExpected, reader_.here(), ",");
            }
            if (i == most_runes) {
                return mistake(Mistake::Kind::TooLong, std::string(reader_.rest()));
            }
            const Mistake wrong = mistake(Mistake::Kind::UnknownChoice, reader_.here());
            start_ = reader_.at();
            const std::string_view name = reader_.take_word();
            const auto found = std::ranges::find_if(
                rune_names, [&](std::string_view rune) { return equal_ignoring_case(rune, name); });
            if (found == std::end(rune_names)) {
                Mistake unknown = wrong;
                unknown.found = name;
                go_on_after(std::move(unknown));
                continue;
            }
            byte(i) = static_cast<int>(found - std::begin(rune_names));
        }
        return {};
    }

    const Scope& scope_;
    Reader reader_;
    Statement statement_;
    Variable last_variable_;
    Failure first_;          // the first name that does not exist
    Failure warning_;        // the statement is complete, but something in it makes no sense
    std::size_t start_ = 0;  // of the last word that has been read
    bool is_first_of_cell_ = true;
};

}  // namespace

std::span<const Piece> Syntax::parts() const {
    const auto end = std::ranges::find(pieces, Piece::Kind::None, &Piece::kind);
    return {pieces.begin(), end};
}

const Syntax* syntax_of(int kind) {
    return kind >= 0 && kind < statement_kinds ? &syntaxes[kind] : nullptr;
}

std::vector<Choice> choices(const Scope& scope, const Statement& statement, const Piece& piece) {
    const auto everywhere = [](Owner) { return true; };
    const auto not_in_party = [](Owner owner) { return owner != Owner::Tome; };
    const auto& b = statement.b;
    constexpr int slot_a = 1;
    constexpr int slot_target = 4;
    Choices list;
    switch (piece.list) {
        case List::Loops: list.add_elements(9); break;
        case List::Finds: list.add_elements(15); break;
        case List::Holders:
            list.add_places(order_of_search, [kind = element_of(b[0]).kind](Owner owner) {
                return can_hold(owner, kind);
            });
            break;
        case List::References:
            for (int code = 0; code < 25; ++code) {
                list.add(code, slot_name(reference_kinds[code / 5], code % 5));
            }
            break;
        case List::SameReferences:
            if (b[0] < 25) {
                list.add_slots(reference_kinds[b[0] / 5], 0, 5);
            }
            break;
        case List::Exits: list.add_names(exits); break;
        case List::OwnCreatures:
        case List::OwnItems:
        case List::OwnTriggers:
            list.add_nobody();
            if (!scope.trigger) {
                break;
            }
            if (piece.list == List::OwnCreatures) {
                list.add_own(scope.trigger->creatures);
            } else if (piece.list == List::OwnItems) {
                list.add_own(scope.trigger->items);
            } else {
                list.add_own(scope.trigger->triggers);
            }
            break;
        case List::CreaturePlaces: list.add_places(order_of_creatures, everywhere); break;
        case List::ItemPlaces: list.add_places(order_of_move, not_in_party); break;
        case List::TriggerPlaces: list.add_places(order_of_triggers, everywhere); break;
        case List::AllPlaces: list.add_places(order_of_move, everywhere); break;
        case List::Creatures: list.add_slots("Creature", 0, 5); break;
        case List::Items: list.add_slots("Item", 0, 5); break;
        case List::Triggers: list.add_slots("Trigger", 0, 5); break;
        case List::FreeCreatures: list.add_slots("Creature", slot_a, slot_target); break;
        case List::FreeItems: list.add_slots("Item", slot_a, slot_target - slot_a); break;
        case List::Layers: list.add_names(layers); break;
        case List::Endings: list.add_names(endings); break;
        case List::Damages: list.add_names(damages); break;
        case List::Groups: list.add_names(groups); break;
        case List::Dialogs:
            list.add_names(dialogs);
            list.add_old(5, "BriefLine");  // Bd.bas:1151
            break;
        case List::Dice:
            for (int code = 0; code < 25; ++code) {
                list.add(code, Dice::from_code(code).text());
            }
            list.add(25, "1d20");
            break;
        case List::Scenes: list.add_names(scenes); break;
        case List::Directions: list.add_names(directions); break;
        case List::Motives: list.add_names(motives); break;
        case List::Enemies: list.add_names(Names(motives).first(5)); break;
        case List::Origins: list.add_names(origins); break;
        case List::Effects: list.add_names(effects); break;
        case List::Speeds: list.add_names(speeds); break;
        case List::EffectFrames: list.add_numbers(0, 64, 0); break;
        case List::Frames: list.add_numbers(2, 32, 0); break;
        case List::Traders: list.add_names(traders); break;
        case List::Winners: list.add_names(winners); break;
        case List::Maps:
            list.add_nobody();
            if (scope.area && scope.area->plot) {
                list.add_own(scope.area->plot->maps);
            }
            break;
        case List::Areas:
            list.add_nobody();
            if (scope.tome) {
                list.add_own(scope.tome->areas);
            }
            break;
        case List::OtherAreas:
            if (scope.tome) {
                list.add_own(scope.tome->areas, 1);
            }
            break;
        case List::OtherMaps:
            if (const Plot* plot = chosen_plot(scope, statement)) {
                list.add_own(plot->maps, 1);
            }
            break;
        case List::OtherEncounters:
            if (const Plot* plot = chosen_plot(scope, statement)) {
                if (const auto map = plot->maps.find(b[1] + 1)) {
                    list.add_own(map->encounters, 1);
                }
            }
            break;
        case List::Runes: list.add_names(rune_names); break;
        case List::Numbers: list.add_numbers(0, most_codes - 1, 0); break;
        case List::None: break;
    }
    return list.take();
}

std::string to_text(const Scope& scope, const Statement& statement) {
    const Syntax* syntax = syntax_of(statement.kind);
    if (!syntax) {
        return std::format("Statement {}", statement.kind);
    }
    std::string result(syntax->name);
    for (const Piece& piece : syntax->parts()) {
        if (const std::string text = piece_text(scope, statement, piece); !text.empty()) {
            result += ' ' + text;
        }
    }
    return result;
}

Parsed parse(const Scope& scope, std::string_view line) { return Parser(scope, line).parse(); }

std::vector<Choice> objects_for(const Piece& piece) {
    constexpr int five_of_a_kind = 5;
    constexpr int kinds[]{CreatureContext, ItemContext, EncounterContext, TriggerContext,
                          TileContext};
    std::vector<int> codes;
    if (!piece.writes) {
        codes = {PositiveContext, NegativeContext, DiceContext, RandomContext};
    }
    codes.insert(codes.end(), {LocalContext, GlobalContext});
    for (const int kind : kinds) {
        for (int slot = 0; slot < five_of_a_kind; ++slot) {
            codes.push_back(kind + slot);
        }
    }
    codes.insert(codes.end(), {MapContext, TomeContext});
    std::vector<Choice> result;
    for (const int code : codes) {
        result.push_back({.code = code, .name = context_name(code)});
    }
    return result;
}

std::vector<Choice> properties_for(const Piece& piece, int object) {
    std::vector<Choice> result;
    if (object < 0) {
        return result;
    }
    for (NamedVariable& variable : variables_of(object)) {
        if (!piece.writes || !is_read_only({object, variable.number})) {
            result.push_back({.code = variable.number, .name = std::move(variable.name)});
        }
    }
    if (object < PositiveContext) {
        std::ranges::sort(result, {}, &Choice::name);
    }
    return result;
}

std::string name_in_line(const std::vector<Choice>& list, const Choice& choice) {
    if (!choice.is_own) {
        return choice.name;
    }
    // The first one of several with the same name does not need its number.
    const Choice* first = find_name(list, choice.name);
    return first && first->code == choice.code
               ? in_quotes(choice.name)
               : std::format("{}#{}", in_quotes(choice.name), choice.code);
}

std::string in_quotes(std::string_view text) {
    std::string result = "\"";
    for (const char c : escaped(text)) {
        result += c;
        if (c == '"') {
            result += c;
        }
    }
    return result + '"';
}

std::string_view text_at(const Statement& statement, const Piece& piece) {
    return piece.kind == Piece::Kind::Text ? half_of(statement.text, piece.at)
                                           : std::string_view(statement.text);
}

void put_text_at(Statement& statement, const Piece& piece, std::string_view text) {
    if (piece.kind != Piece::Kind::Text || piece.at == 0) {
        statement.text = text;
        return;
    }
    std::string part(text);
    std::erase(part, '|');  // it stands between the two parts
    const std::string first(piece.at == 1 ? part : half_of(statement.text, 1));
    const std::string second(piece.at == 1 ? half_of(statement.text, 2) : part);
    statement.text = first + '|' + second;
}

Suggestions suggest(const Scope& scope, std::string_view line) {
    return Parser(scope, line).suggest();
}

}  // namespace ors::core::script
