#include "creator/script_text.h"

#include <algorithm>
#include <iterator>
#include <span>
#include <type_traits>
#include <utility>

#include "core/model/children.h"
#include "core/script/variables.h"
#include "core/text.h"

namespace ors::creator {
namespace {

using core::Op;
using core::Statement;
using core::script::Mistake;
using core::script::Piece;
using Scope = ScriptText::Scope;

constexpr std::string_view broken_mark = "?? ";
constexpr int most_levels = 15;  // the game stops the script behind them

std::string_view name_of(Op op) { return core::script::syntax_of(static_cast<int>(op))->name; }

bool is_loop(Op op) { return op == Op::While || op == Op::ForEach; }

bool is_comparison(Op op) {
    return op == Op::If || op == Op::IfText || op == Op::ElseIf || op == Op::And || op == Op::Or;
}

std::vector<std::string_view> split(std::string_view text) {
    std::vector<std::string_view> lines;
    while (true) {
        const auto end = text.find('\n');
        lines.push_back(text.substr(0, end));
        if (end == std::string_view::npos) {
            return lines;
        }
        text.remove_prefix(end + 1);
    }
}

bool same(const Statement& a, const Statement& b) {
    return a.kind == b.kind && a.b == b.b && a.text == b.text;
}

/// The tome's own scripts run in all areas, a map there may be one of another area.
bool is_in_area(const Scope& scope) {
    if (scope.area == nullptr || scope.tome == nullptr || scope.tome->areas.size() < 2) {
        return scope.area != nullptr;
    }
    bool found = false;
    core::visit_all(*scope.area, [&](const auto& object) {
        if constexpr (std::is_same_v<std::remove_cvref_t<decltype(object)>, core::Trigger>) {
            found = found || &object == scope.trigger;
        }
    });
    return found;
}

/// A number stands for something that has been removed.
bool is_lost(const Scope& scope, const Statement& statement) {
    const core::script::Syntax* syntax = core::script::syntax_of(statement.kind);
    if (syntax == nullptr) {
        return false;
    }
    return std::ranges::any_of(syntax->parts(), [&](const Piece& piece) {
        if (piece.kind != Piece::Kind::Choice) {
            return false;
        }
        const int code = statement.b[static_cast<std::size_t>(piece.at)];
        const auto list = core::script::choices(scope, statement, piece);
        return std::ranges::find(list, code, &core::script::Choice::code) == list.end() &&
               (piece.list != core::script::List::Maps || is_in_area(scope));
    });
}

ScriptLine read_line(const Scope& scope, std::string_view text) {
    core::script::Parsed parsed = core::script::parse(scope, text);
    ScriptLine line{.text = std::string(text),
                    .statement = std::move(parsed.statement),
                    .mistake = std::move(parsed.mistake)};
    line.is_lost = !line.is_broken() && is_lost(scope, line.statement);
    return line;
}

/// A condition or a loop that is still open.
struct Block {
    Op op{};
    std::size_t line = 0;
    int width = 1;  // cases stand one level deeper than their Select
};

int depth_of(std::span<const Block> blocks) {
    int depth = 0;
    for (const Block& block : blocks) {
        depth += block.width;
    }
    return depth;
}

}  // namespace

core::Op end_of(core::Op beginning) {
    switch (beginning) {
        case Op::If:
        case Op::IfText: return Op::EndIf;
        case Op::Select: return Op::EndSelect;
        case Op::While:
        case Op::ForEach: return Op::Next;
        default: return Op::None;
    }
}

bool same_statements(const ScriptText::Statements& a, const ScriptText::Statements& b) {
    return std::ranges::equal(a, b, same);
}

bool mend(const Scope& scope, ScriptText::Statements& statements) {
    bool is_better = false;
    for (Statement& statement : statements) {
        const std::string_view text = statement.text;
        if (statement.op() != Op::Comment || !text.starts_with(broken_mark)) {
            continue;
        }
        const ScriptLine line = read_line(scope, text.substr(broken_mark.size()));
        if (!line.is_broken()) {
            const int index = statement.index;
            statement = line.statement;
            statement.index = index;
            is_better = true;
        }
    }
    return is_better;
}

Statement new_statement(const Scope& scope, Op op) {
    const auto usual = [op]() -> std::string_view {
        switch (op) {
            case Op::Label: return "Label 1";
            case Op::If: return "If Local.ByteA = 0";
            case Op::ElseIf: return "ElseIf Local.ByteA = 0";
            case Op::And: return "And Local.ByteA = 0";
            case Op::Or: return "Or Local.ByteA = 0";
            case Op::While: return "While Local.ByteA > 0";
            case Op::Branch: return "Branch 1";
            case Op::Put: return "Put Local.ByteA + 1 Into Local.ByteA";
            case Op::Set: return "Set CreatureA = CreatureNow";
            case Op::Select: return "Select Local.ByteA";
            case Op::Case: return "Case 1";
            case Op::CopyTile: return "CopyTile \"\" Level Bottom At (1, 1)";
            case Op::CopyText: return "CopyText \"\" Into Local.TextA";
            case Op::CombatApplyDamage: return "CombatApplyDamage 1d4 To CreatureTarget";
            case Op::CombatRollAttack: return "CombatRollAttack Normal Bonus 0";
            case Op::CombatRollDamage: return "CombatRollDamage Normal Damaged 2d6 Check";
            case Op::TargetCreature: return "TargetCreature CreatureA In Any Within 30";
            case Op::MoveParty: return "MoveParty To #0 At (1, 1)";
            case Op::DialogShow: return "DialogShow \"DM\" Normal Says \"\"";
            case Op::DialogAccept: return "DialogAccept Local.ByteA";
            case Op::DialogDice: return "DialogDice \"DM\" 1d20 Says \"\" Into Local.ByteA";
            case Op::PlaySFX: return "PlaySFX \"\" As Center BurstThere Medium Frames 4";
            case Op::Sorcery: return "Sorcery 0";
            case Op::DialogBuySell: return "DialogBuySell CreatureNow Rate 10";
            case Op::DialogAcceptText: return "DialogAcceptText Local.TextA";
            case Op::Let: return "Let Local.ByteA = 0";
            case Op::AwardExperience: return "AwardExperience 10 To Party";
            case Op::MoveItem: return "MoveItem ItemA From CreatureNow To EncounterNow";
            case Op::CombatAttackWithSpecial: return "CombatAttackWithSpecial \"\" As 2d6";
            case Op::MovePartyMapName: return "MovePartyMapName To \"\" #0 At (1, 1)";
            case Op::MoveCreature: return "MoveCreature CreatureA From EncounterNow To Party";
            case Op::IfText: return "IfText ItemA.Name Like \"\"";
            case Op::TargetTile: return "TargetTile At (1, 1)";
            case Op::Find: return "Find ItemA In CreatureNow Named \"\"";
            default: return name_of(op);
        }
    }();
    Statement statement = core::script::parse(scope, usual).statement;
    std::ranges::replace(statement.b, core::script::unknown_code, 0);
    for (const Piece& piece : core::script::syntax_of(statement.kind)->parts()) {
        if (piece.kind == Piece::Kind::Choice) {
            // The first list begins with nothing at all if it holds what authors have named.
            const auto list = core::script::choices(scope, statement, piece);
            const auto first = std::ranges::find_if(
                list, [](const auto& choice) { return choice.is_own && choice.code > 0; });
            int& code = statement.b[static_cast<std::size_t>(piece.at)];
            code = code == 0 && first != list.end() && list.front().code == 0 ? first->code : code;
        }
    }
    return statement;
}

ScriptLine ScriptText::line_of(const Scope& scope, const Statement& statement) const {
    const std::string_view text = statement.text;
    if (statement.op() == Op::Comment && text.starts_with(broken_mark)) {
        // Perhaps it is right by now: the thing that it names has been made.
        return read_line(scope, text.substr(broken_mark.size()));
    }
    ScriptLine line = read_line(scope, core::script::to_text(scope, statement));
    line.statement = statement;
    if (line.is_broken()) {
        line.mistake.reset();  // a damaged file, but nobody has asked to change anything
    }
    return line;
}

void ScriptText::read(const Scope& scope, const Statements& statements) {
    lines_.clear();
    for (const Statement& statement : statements) {
        lines_.push_back(line_of(scope, statement));
    }
    finish();
    tidy(scope);
}

void ScriptText::tidy(const Scope& scope, std::optional<std::size_t> current) {
    for (std::size_t i = 0; i < lines_.size(); ++i) {
        ScriptLine& line = lines_[i];
        if (current == i) {
            const auto words = std::min(line.text.find_first_not_of(' '), line.text.size());
            line.text = indent(line.depth) + line.text.substr(words);
        } else {
            line.text = proper(scope, i);
            line.is_typed = false;
        }
    }
    write_down();
}

void ScriptText::write(const Scope& scope, std::string_view text) {
    const std::vector<std::string_view> texts = split(text);
    const auto is_same = [](const ScriptLine& line, std::string_view now) {
        return line.text == now;
    };
    const auto first = std::ranges::mismatch(lines_, texts, is_same);
    const auto old_begin = first.in1;
    const auto new_begin = first.in2;
    // The lines behind the change, from the last one up.
    const auto last = std::mismatch(lines_.rbegin(), std::make_reverse_iterator(old_begin),
                                    texts.rbegin(), std::make_reverse_iterator(new_begin), is_same);
    std::vector<ScriptLine> changed;
    for (auto now = new_begin; now != last.second.base(); ++now) {
        changed.push_back(read_line(scope, *now));
        changed.back().is_typed = true;
    }
    const auto place = lines_.erase(old_begin, last.first.base());
    lines_.insert(place, std::make_move_iterator(changed.begin()),
                  std::make_move_iterator(changed.end()));
    finish();
    write_down();
}

void ScriptText::insert(const Scope& scope, std::size_t line, const Statement& statement) {
    line = std::min(line, lines_.size());
    lines_.insert(lines_.begin() + static_cast<std::ptrdiff_t>(line), line_of(scope, statement));
    finish();
    indent_all();
}

void ScriptText::replace(const Scope& scope, std::size_t line, const Statement& statement) {
    lines_[line] = line_of(scope, statement);
    finish();
    indent_all();
}

void ScriptText::remove(std::size_t line) {
    lines_.erase(lines_.begin() + static_cast<std::ptrdiff_t>(line));
    finish();
    indent_all();
}

void ScriptText::lift(std::size_t line) {
    std::swap(lines_[line], lines_[line - 1]);
    finish();
    indent_all();
}

void ScriptText::indent_all() {
    for (ScriptLine& line : lines_) {
        const std::string words(core::trim(line.text));
        line.text = words.empty() ? words : indent(line.depth) + words;
    }
    write_down();
}

std::size_t ScriptText::line_at(std::size_t place) const {
    const auto next = std::ranges::upper_bound(begins_, place);
    return static_cast<std::size_t>(next - begins_.begin()) - 1;
}

std::string ScriptText::proper(const Scope& scope, std::size_t line) const {
    const ScriptLine& now = lines_[line];
    const std::string words = now.is_broken() ? std::string(core::trim(now.text))
                                              : core::script::to_text(scope, now.statement);
    return words.empty() ? words : indent(now.depth) + words;
}

std::string ScriptText::indent(int depth) {
    constexpr int spaces = 2;
    return std::string(static_cast<std::size_t>(depth * spaces), ' ');
}

void ScriptText::finish() {
    if (lines_.empty()) {
        lines_.push_back(read_line({}, ""));
    }
    find_flaws();
    statements_.clear();
    int number = 0;
    for (const ScriptLine& line : lines_) {
        Statement statement = line.statement;
        if (line.is_broken()) {
            statement = {};
            statement.text = std::string(broken_mark).append(core::trim(line.text));
        }
        statement.index = ++number;
        statements_.push_back(std::move(statement));
    }
    while (!statements_.empty() && statements_.back().op() == Op::None) {
        statements_.pop_back();
    }
}

void ScriptText::write_down() {
    text_.clear();
    begins_.clear();
    for (const ScriptLine& line : lines_) {
        begins_.push_back(text_.size());
        text_ += line.text;
        text_ += '\n';
    }
    text_.pop_back();
}

/// The game counts conditions and loops apart, and any EndIf or EndSelect closes the last
/// condition. A line that is not right yet belongs to the order too, or one mistake would make
/// others. 2004:Events.bas:82
void ScriptText::find_flaws() {
    std::vector<Block> open;
    std::vector<int> labels;
    bool has_other_labels = false;
    Op before = Op::None;  // the last statement that does something
    const auto constant = [](const Statement& statement) -> std::optional<int> {
        switch (statement.b[0]) {
            case core::script::PositiveContext: return statement.b[1];
            case core::script::NegativeContext: return -statement.b[1];
            default: return std::nullopt;
        }
    };
    for (const ScriptLine& line : lines_) {
        if (line.statement.op() == Op::Label) {
            const std::optional<int> label = constant(line.statement);
            has_other_labels = has_other_labels || !label;
            labels.push_back(label.value_or(0));
        }
    }

    for (std::size_t i = 0; i < lines_.size(); ++i) {
        ScriptLine& line = lines_[i];
        const Op op = line.statement.op();
        line.flaw.reset();
        if (line.is_lost) {
            line.flaw = Flaw{Flaw::Kind::Lost};
        } else if (op == Op::MapAnimation || !core::script::syntax_of(line.statement.kind)) {
            line.flaw = Flaw{Flaw::Kind::Useless};
        }
        const auto flaw = [&line](Flaw::Kind kind, std::string_view word = {}) {
            line.flaw = Flaw{kind, word};
        };
        const auto last = [&open](bool loop) {
            const auto found = std::find_if(open.rbegin(), open.rend(), [&](const Block& block) {
                return is_loop(block.op) == loop;
            });
            return found == open.rend() ? open.end() : std::prev(found.base());
        };
        const auto depth_at = [&open](std::vector<Block>::const_iterator end) {
            return depth_of({open.cbegin(), end});
        };
        const auto condition = last(false);
        const auto loop = last(true);
        const bool is_in_if = loop != open.end() && condition != open.end() && condition > loop;
        line.depth = depth_of(open);

        switch (op) {
            case Op::If:
            case Op::IfText:
            case Op::Select:
            case Op::While:
            case Op::ForEach: {
                const auto inside = std::ranges::count_if(
                    open, [op](const Block& block) { return is_loop(block.op) == is_loop(op); });
                if (inside >= most_levels) {
                    flaw(Flaw::Kind::TooDeep);
                } else if (is_loop(op) && is_in_if) {
                    flaw(Flaw::Kind::LoopInIf);
                }
                open.push_back({op, i});
                break;
            }
            case Op::Else:
            case Op::ElseIf:
            case Op::And:
            case Op::Or:
                if (condition == open.end()) {
                    flaw(Flaw::Kind::NoBeginning, name_of(Op::If));
                } else {
                    line.depth = depth_at(condition) + (condition->op == Op::Select ? 1 : 0);
                    if (op == Op::Or && is_comparison(before)) {
                        flaw(Flaw::Kind::OrIsElse);
                    }
                }
                break;
            case Op::Case:
                if (condition == open.end() || condition->op != Op::Select) {
                    flaw(Flaw::Kind::NoBeginning, name_of(Op::Select));
                } else {
                    condition->width = 2;
                    line.depth = depth_at(condition) + 1;
                }
                break;
            case Op::EndIf:
            case Op::EndSelect:
                if (condition == open.end()) {
                    flaw(Flaw::Kind::NoBeginning, name_of(op == Op::EndIf ? Op::If : Op::Select));
                } else {
                    line.depth = depth_at(condition);
                    open.erase(condition);
                }
                break;
            case Op::Next:
                if (loop == open.end()) {
                    flaw(Flaw::Kind::NoBeginning, name_of(Op::ForEach));
                } else {
                    if (is_in_if) {
                        flaw(Flaw::Kind::NextInIf);
                    }
                    line.depth = depth_at(loop);
                    open.erase(loop);
                }
                break;
            case Op::Branch:
                if (const auto label = constant(line.statement);
                    label && !has_other_labels && !line.is_broken() &&
                    std::ranges::find(labels, *label) == labels.end()) {
                    flaw(Flaw::Kind::NoLabel);
                }
                break;
            default: break;
        }
        before = op == Op::None || op == Op::Comment ? before : op;
    }
    for (const Block& block : open) {
        lines_[block.line].flaw = Flaw{Flaw::Kind::NoEnd, name_of(end_of(block.op))};
    }
}

std::span<const StatementGroup> statement_groups() {
    using enum core::Op;
    static constexpr core::Op flow[]{If,     IfText, ElseIf,      Else,        And,    Or,   EndIf,
                                     Select, Case,   EndSelect,   ForEach,     While,  Next, Exit,
                                     Label,  Branch, ExecTrigger, CallTrigger, Comment};
    static constexpr core::Op values[]{Let, Put, CopyText, Set, Find};
    static constexpr core::Op talk[]{DialogShow, DialogReply,   DialogAccept, DialogAcceptText,
                                     DialogDice, DialogBuySell, RemoveTopic,  DialogHide};
    static constexpr core::Op objects[]{CopyCreature,   CopyItem,   CopyTrigger,
                                        MoveCreature,   MoveItem,   Destroy,
                                        TargetCreature, TargetItem, AwardExperience};
    static constexpr core::Op places[]{
        MoveParty,  MovePartyMapName, TargetEncounter,    TargetEncounterInArea,
        TargetTile, CopyTile,         RandomizeEncounter, RandomTheme,
        MapRefresh, MapAnimation};
    static constexpr core::Op battle[]{CombatStart,
                                       CombatTarget,
                                       CombatMove,
                                       CombatAttackWithWeapon,
                                       CombatAttackWithSpecial,
                                       CombatRollAttack,
                                       CombatRollDamage,
                                       CombatApplyDamage,
                                       Runes,
                                       QueRunes,
                                       Sorcery};
    static constexpr core::Op show[]{CutScene,  PlaySound, PlayMusic,
                                     PlayVideo, PlaySFX,   CombatAnimation};
    static constexpr core::Op journal[]{AddJournalEntry, AddQuest, RemoveQuest, AddFactoid,
                                        DestroyFactoid};
    static constexpr StatementGroup groups[]{
        {"statements.flow", flow},     {"statements.values", values},
        {"statements.talk", talk},     {"statements.objects", objects},
        {"statements.places", places}, {"statements.battle", battle},
        {"statements.show", show},     {"statements.journal", journal}};
    return groups;
}

// --------------------------------------------------------------------- Colours and words

std::vector<Token> tokens_of(std::string_view line) {
    constexpr std::string_view spaces = " \t";
    constexpr std::string_view signs = "=+*/<>(),#";
    // Words of the language itself, all others are names.
    static const std::vector<std::string_view> words = [] {
        std::vector<std::string_view> all;
        for (int kind = 1; kind < core::script::statement_kinds; ++kind) {
            for (const Piece& piece : core::script::syntax_of(kind)->parts()) {
                all.push_back(piece.word);
            }
        }
        return all;
    }();
    std::vector<Token> tokens;
    std::size_t at = line.find_first_not_of(spaces);
    if (at != std::string_view::npos && line[at] == '\'') {
        return {{Token::Kind::Comment, at, line.size()}};
    }
    const auto is_digit = [&](std::size_t place) {
        return place < line.size() && line[place] >= '0' && line[place] <= '9';
    };
    while (at != std::string_view::npos && at < line.size()) {
        std::size_t end = at + 1;
        Token::Kind kind = tokens.empty() ? Token::Kind::Statement : Token::Kind::Word;
        if (line[at] == '"') {
            kind = Token::Kind::Text;
            // Two of them inside of a text are one that belongs to it.
            while (end < line.size() && (line[end] != '"' || line.substr(end, 2) == "\"\"")) {
                end += line[end] == '"' ? 2 : 1;
            }
            end = std::min(end + 1, line.size());
        } else if (signs.find(line[at]) != std::string_view::npos ||
                   (line[at] == '-' && !is_digit(at + 1))) {
            kind = Token::Kind::Sign;
        } else {
            end = std::min(line.find_first_of(" \t\"=*/<>(),", at), line.size());
            if (line[at] == '-' || is_digit(at)) {
                kind = Token::Kind::Number;
            } else if (line.substr(at, end - at).find('.') != std::string_view::npos) {
                kind = Token::Kind::Variable;
            } else if (!tokens.empty() && std::ranges::none_of(words, [&](std::string_view word) {
                           return core::equal_ignoring_case(word, line.substr(at, end - at));
                       })) {
                kind = Token::Kind::Name;
            }
        }
        tokens.push_back({kind, at, end});
        at = line.find_first_not_of(spaces, end);
    }
    return tokens;
}

std::vector<core::script::Suggestions::Word> fitting(
    std::vector<core::script::Suggestions::Word> words, std::string_view typed) {
    using Word = core::script::Suggestions::Word;
    if (std::ranges::any_of(
            words, [&](const Word& word) { return core::equal_ignoring_case(word.name, typed); })) {
        return {};
    }
    // The quotation mark in front of a name says nothing about it.
    const auto bare = [](std::string_view word) {
        return word.starts_with('"') ? word.substr(1) : word;
    };
    typed = bare(typed);
    if (typed.empty()) {
        return words;
    }
    std::erase_if(
        words, [&](const Word& word) { return !core::contains_ignoring_case(word.name, typed); });
    std::ranges::stable_partition(words, [&](const Word& word) {
        return core::equal_ignoring_case(bare(word.name).substr(0, typed.size()), typed);
    });
    return words;
}

}  // namespace ors::creator
