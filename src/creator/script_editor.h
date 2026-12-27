// The text of a script with colours, numbers of lines, mistakes and suggestions.
//
// The field belongs to Dear ImGui: it knows the keyboard, the mouse and the clipboard. Here it
// draws only the cursor and the selection, all the rest is drawn over it.
#pragma once

#include <imgui.h>

#include <cstddef>
#include <functional>
#include <optional>
#include <string>
#include <utility>
#include <vector>

#include "core/script/grammar.h"
#include "creator/gui.h"
#include "creator/script_text.h"

struct ImGuiWindow;

namespace ors::creator {

/// What is wrong in this line. Empty if nothing is.
std::string trouble_of(const Gui& gui, const ScriptLine& line);
/// Red for a mistake, yellow for a flaw.
ImU32 colour_of_trouble(const ScriptLine& line);

class ScriptEditor {
public:
    /// Names for the texts of a script, also those of files.
    using Names = std::function<std::vector<std::string>(core::script::Subject subject,
                                                         const core::Statement& statement)>;

    ScriptEditor(const Gui& gui, ScriptText& script, Names names)
        : gui_(gui), script_(script), names_(std::move(names)) {}

    /// What the author has done in this frame.
    struct Result {
        bool changed = false;   // the script has other statements
        bool finished = false;  // a line is ready
        int history = 0;        // so many steps of the whole tome: -1 is undo, 1 is redo
        int moves = 0;          // the line should go up, -1, or down, 1
    };
    /// Fills the rest of the window.
    Result draw(const ScriptText::Scope& scope);

    /// Where the cursor is, or was the last time.
    std::size_t line() const { return line_; }
    /// The author is writing it just now. Nobody wants to hear that it is not finished yet.
    bool is_unfinished(std::size_t line) const;
    /// The cursor comes to the end of this line, and the keyboard belongs to the text.
    void go_to(std::size_t line);
    /// Another window has changed the script, or undo has. The author will see where.
    void show_change() { seeks_change_ = true; }

private:
    /// A state of the text to come back to.
    struct Moment {
        std::string text;
        int cursor = 0;
    };
    /// A place that stays the same if spaces in front of the lines come and go.
    struct Place {
        std::size_t line = 0;
        int column = 0;
    };
    struct Popup {
        core::script::Suggestions suggestions;
        std::vector<core::script::Suggestions::Word> words;  // that fit
        int now = 0;                                         // which one Tab takes
        int first = 0;                                       // the first one that is visible
        bool is_typed = false;                               // a part of the word is there
        bool is_chosen = false;                              // the author has used the arrows
        ImVec2 corner{};                                     // of the list, on the screen
        ImVec2 size{};
    };
    enum class Wish { None, Accept, Suggest, Leave, Undo, Redo, Join };
    /// Where a line of the script is on the screen. A long one is divided into several rows.
    struct Row {
        std::size_t line = 0;
        float y = 0;                  // of the first row that is visible
        bool begins = false;          // it is the first one of the line too
        std::optional<ImVec2> end{};  // if it is visible
    };

    void follow_script();
    void take_keys();
    void take_mouse();
    bool draw_field();
    static int on_input(ImGuiInputTextCallbackData* data);
    bool drops(ImWchar letter);
    void follow_cursor(ImGuiInputTextCallbackData& data);
    /// What has happened to the text in this frame, the cursor was at `before`.
    void follow_author(int before, bool edited);
    void fulfil(Wish wish);

    void draw_text(const ImGuiWindow& field);
    /// The text moves until the author sees the beginning of the line, or its end. False if it is
    /// there.
    bool scroll_to(const ImGuiWindow& field, std::size_t line, bool to_end) const;
    void draw_numbers(ImVec2 corner, ImVec2 size);
    void draw_popup();
    void help_robot(const ImGuiWindow& field);

    /// The text is `text_` now, and so is the one that ImGui has.
    void show(int cursor, int selection);
    void change(std::string text, int cursor);
    void undo();
    void redo();
    static constexpr std::size_t most_moments = 100;
    /// The last moment of one list becomes the text, and the text a moment of the other list.
    void step(std::vector<Moment>& from, std::vector<Moment>& to);
    void finish_line();
    /// Without `asked` only if the author has begun a word.
    void suggest(bool asked);
    void accept();

    bool is_active() const;
    Place place_of(int at) const;
    int offset_of(const Place& place) const;
    int end_of_line(std::size_t line) const;

    const Gui& gui_;
    ScriptText& script_;
    Names names_;
    ScriptText::Scope scope_{};  // for this frame
    Result result_{};
    ImGuiID id_ = 0;

    std::string text_;  // what the field works with
    int cursor_ = 0;    // in bytes, like everything here
    int selection_ = 0;
    std::size_t line_ = 0;
    std::optional<int> wanted_{};  // the cursor comes here
    std::optional<std::size_t> wanted_line_{};
    bool holds_cursor_ = false;  // this frame the arrows are not for the text
    bool seeks_change_ = false;
    bool seeks_line_ = false;  // the line may be out of sight
    Wish wish_ = Wish::None;

    // Since the author has come to this line. What was before is a matter of the document.
    std::vector<Moment> before_;
    std::vector<Moment> after_;
    std::optional<int> typed_at_{};  // the last letter, the next one belongs to the same word
    std::optional<int> taken_at_{};  // the end of a suggestion, see on_input

    std::optional<Popup> popup_{};
    std::vector<Row> rows_;
    ImVec2 cursor_place_{};  // on the screen, where the word begins that is typed now
};

}  // namespace ors::creator
