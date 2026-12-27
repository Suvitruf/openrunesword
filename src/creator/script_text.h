// The script of a trigger as a text with a statement in each line.
//
// The trigger itself keeps statements. A line that is not one yet waits there as a comment that
// begins with "?? ": the game skips it, and the author can save the tome in the middle of a
// thought. The original did not take a script before every line was right.
#pragma once

#include <cstddef>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <vector>

#include "core/model/model.h"
#include "core/script/grammar.h"

namespace ors::creator {

/// The game understands the line, but it will not do what the author thinks.
struct Flaw {
    enum class Kind {
        NoBeginning,  // an EndIf without an If, the word is "If"
        NoEnd,        // an If without an EndIf, the word is "EndIf"
        OrIsElse,     // if the condition above is true, Or skips what follows
        NextInIf,     // Next goes back to the loop even if the condition around it is false
        LoopInIf,     // and if the loop itself is skipped, its Next belongs to the loop outside
        TooDeep,
        NoLabel,
        Lost,     // see ScriptLine::is_lost
        Useless,  // the game does nothing here
    };
    Kind kind{};
    std::string_view word{};
};

struct ScriptLine {
    std::string text;
    core::Statement statement{};  // as much of it as the text says
    std::optional<core::script::Mistake> mistake{};
    bool is_lost = false;   // a number in it stands for something that has been removed
    bool is_typed = false;  // the author has just written it, so it may look different
    std::optional<Flaw> flaw{};
    int depth = 0;  // how many conditions and loops are around it

    /// It is not a statement. Everything else runs, even if a script should not write there.
    bool is_broken() const {
        return mistake && mistake->kind != core::script::Mistake::Kind::ReadOnly;
    }
};

/// The lines count from 0, there is always one of them. Whoever changes them tells what the names
/// in the script mean.
class ScriptText {
public:
    using Scope = core::script::Scope;
    using Statements = std::vector<core::Statement>;

    ScriptText() { read({}, {}); }

    /// Writes all statements down, each line as it should look.
    void read(const Scope& scope, const Statements& statements);
    /// The author has changed the text. Lines that are the same as before keep their statements
    /// with everything that has no words.
    void write(const Scope& scope, std::string_view text);

    // Whole lines. The others get the spaces that they need now.
    void insert(const Scope& scope, std::size_t line, const core::Statement& statement);
    void replace(const Scope& scope, std::size_t line, const core::Statement& statement);
    void remove(std::size_t line);
    /// Changes places with the line above.
    void lift(std::size_t line);
    /// All lines get the look that they should have. The statements stay the same. The line where
    /// the author writes now only moves to its depth.
    void tidy(const Scope& scope, std::optional<std::size_t> current = std::nullopt);

    const std::string& text() const { return text_; }
    const std::vector<ScriptLine>& lines() const { return lines_; }
    /// Where the line begins in the text.
    std::size_t begin_of(std::size_t line) const { return begins_[line]; }
    std::size_t line_at(std::size_t place) const;

    /// How the line should look: the names in their letter case, spaces for the depth.
    std::string proper(const Scope& scope, std::size_t line) const;
    static std::string indent(int depth);

    /// For the trigger. Empty lines at the end are not worth saving.
    const Statements& statements() const { return statements_; }

private:
    ScriptLine line_of(const Scope& scope, const core::Statement& statement) const;
    void finish();
    void find_flaws();
    void indent_all();
    void write_down();

    std::vector<ScriptLine> lines_;
    std::string text_;
    std::vector<std::size_t> begins_;  // of the lines
    Statements statements_;
};

bool same_statements(const ScriptText::Statements& a, const ScriptText::Statements& b);

/// Lines that wait in a script become statements if they are right by now: what they name has been
/// made in the meantime. False if there are none.
bool mend(const ScriptText::Scope& scope, ScriptText::Statements& statements);

/// A statement with its most usual values.
core::Statement new_statement(const ScriptText::Scope& scope, core::Op op);

/// What closes a condition or a loop, Op::None for all other statements.
core::Op end_of(core::Op beginning);

/// Statements that belong together, so that an author can find them.
struct StatementGroup {
    std::string_view key;  // of its phrase
    std::span<const core::Op> statements;
};
/// Everything that the editor offers.
std::span<const StatementGroup> statement_groups();

/// What a part of a line is, for its colour.
struct Token {
    enum class Kind { Statement, Word, Name, Variable, Number, Text, Comment, Sign };
    Kind kind{};
    std::size_t from = 0;
    std::size_t to = 0;
};
/// Without the spaces between them.
std::vector<Token> tokens_of(std::string_view line);

/// Suggestions for a word that is typed as far as this: first those that begin with it, then those
/// that have it inside. None if one of them is there already.
std::vector<core::script::Suggestions::Word> fitting(
    std::vector<core::script::Suggestions::Word> words, std::string_view typed);

}  // namespace ors::creator
