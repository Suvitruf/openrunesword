#include "creator/script_editor.h"

#include <imgui_internal.h>
#include <misc/cpp/imgui_stdlib.h>

#include <algorithm>
#include <array>
#include <cfloat>
#include <charconv>
#include <format>
#include <string_view>
#include <utility>

#include "core/text.h"

namespace ors::creator {
namespace {

using core::script::Mistake;
using core::script::Suggestions;

constexpr const char* field_name = "##script text";
constexpr int most_rows = 10;  // of suggestions

constexpr ImU32 ground = IM_COL32(24, 25, 30, 255);
constexpr ImU32 pale = IM_COL32(110, 115, 125, 255);
constexpr ImU32 bright = IM_COL32(215, 220, 230, 255);
constexpr ImU32 red = IM_COL32(240, 110, 100, 255);
constexpr ImU32 yellow = IM_COL32(244, 206, 70, 255);

ImU32 colour_of(Token::Kind kind) {
    switch (kind) {
        case Token::Kind::Statement: return IM_COL32(110, 175, 245, 255);
        case Token::Kind::Word: return IM_COL32(140, 150, 175, 255);
        case Token::Kind::Name: return IM_COL32(130, 210, 190, 255);
        case Token::Kind::Variable: return IM_COL32(205, 225, 240, 255);
        case Token::Kind::Number: return IM_COL32(190, 220, 150, 255);
        case Token::Kind::Text: return IM_COL32(230, 170, 125, 255);
        case Token::Kind::Comment: return IM_COL32(115, 160, 105, 255);
        case Token::Kind::Sign: break;
    }
    return IM_COL32(165, 170, 180, 255);
}

std::string_view name_of(Mistake::Kind kind) {
    constexpr std::array<std::string_view, 16> names{
        "unknown_statement", "unknown_object", "unknown_property", "read_only",
        "unknown_operation", "unknown_choice", "too_large",        "variable_expected",
        "word_expected",     "text_expected",  "text_not_closed",  "parenthesis_expected",
        "not_closed",        "bar_in_text",    "too_long",         "too_short"};
    return names.at(static_cast<std::size_t>(kind));
}

std::string_view name_of(Flaw::Kind kind) {
    constexpr std::array<std::string_view, 9> names{"no_beginning", "no_end",     "or_is_else",
                                                    "next_in_if",   "loop_in_if", "too_deep",
                                                    "no_label",     "lost",       "useless"};
    return names.at(static_cast<std::size_t>(kind));
}

/// "swo" of "sword" is still a word that the author writes.
bool is_word_end(char sign) { return std::string_view(" .,()\"=").find(sign) != std::string::npos; }

int spaces_before(std::string_view line) {
    return static_cast<int>(std::min(line.find_first_not_of(' '), line.size()));
}

/// Exactly as wide as ImGui draws it.
float width_of(std::string_view text) {
    return ImGui::GetFont()
        ->CalcTextSizeA(ImGui::GetFontSize(), FLT_MAX, 0, text.data(), text.data() + text.size())
        .x;
}

/// The key of the phrase that explains a statement, empty for all other words.
std::string explanation_of(std::string_view word) {
    for (int kind = 1; kind < core::script::statement_kinds; ++kind) {
        if (core::script::syntax_of(kind)->name == word) {
            return std::format("statement.{}", kind);
        }
    }
    return {};
}

}  // namespace

std::string trouble_of(const Gui& gui, const ScriptLine& line) {
    if (line.mistake) {
        const Mistake& mistake = *line.mistake;
        return gui.text(std::format("mistake.{}", name_of(mistake.kind)),
                        {{"found", mistake.found}, {"expected", mistake.expected}});
    }
    if (line.flaw) {
        return gui.text(std::format("flaw.{}", name_of(line.flaw->kind)),
                        {{"word", std::string(line.flaw->word)}});
    }
    return {};
}

ImU32 colour_of_trouble(const ScriptLine& line) { return line.mistake ? red : yellow; }

// ------------------------------------------------------------------------------ Frames

ScriptEditor::Result ScriptEditor::draw(const ScriptText::Scope& scope) {
    scope_ = scope;
    result_ = {};
    ImGui::PushFont(code_font(), 0);
    id_ = ImGui::GetID(field_name);
    follow_script();
    take_keys();
    take_mouse();

    const ImVec2 corner = ImGui::GetCursorScreenPos();
    const std::size_t digits =
        std::max(std::to_string(script_.lines().size()).size(), std::size_t{3});
    const float margin = width_of("0") * (static_cast<float>(digits) + 1);
    ImGui::SetCursorScreenPos({corner.x + margin, corner.y});
    const int before = cursor_;
    const bool edited = draw_field();
    const bool is_visible = ImGui::IsItemVisible();
    const float height = ImGui::GetItemRectSize().y;
    follow_author(before, edited);
    if (is_visible) {
        for (const ImGuiWindow* child : ImGui::GetCurrentWindow()->DC.ChildWindows) {
            if (child->ChildId == id_) {
                draw_text(*child);
                seeks_line_ = seeks_line_ && scroll_to(*child, line_, false);
                help_robot(*child);
            }
        }
        draw_numbers(corner, {margin, height});
    }
    draw_popup();
    ImGui::PopFont();

    fulfil(std::exchange(wish_, Wish::None));
    const std::size_t line =
        is_active() ? script_.line_at(static_cast<std::size_t>(cursor_)) : line_;
    const bool has_left = line != line_ || !is_active();
    line_ = line;
    if (has_left && !before_.empty()) {
        finish_line();
    }
    return result_;
}

void ScriptEditor::go_to(std::size_t line) { wanted_line_ = line; }

bool ScriptEditor::is_unfinished(std::size_t line) const {
    return line == line_ && is_active() && script_.lines()[line].is_typed;
}

bool ScriptEditor::is_active() const { return id_ != 0 && ImGui::GetActiveID() == id_; }

/// Somebody else may have changed the script: undo, the lists under the text or another name.
void ScriptEditor::follow_script() {
    if (text_ != script_.text()) {
        const std::string& now = script_.text();
        std::size_t same = 0;  // so many letters at the end
        while (same < std::min(text_.size(), now.size()) &&
               text_[text_.size() - 1 - same] == now[now.size() - 1 - same]) {
            ++same;
        }
        before_.clear();
        after_.clear();
        typed_at_.reset();
        popup_.reset();
        const std::size_t line = script_.line_at(now.size() - same);
        const int end = end_of_line(line);
        if (seeks_change_ && !text_.empty()) {
            line_ = line;
            seeks_line_ = true;
        }
        show(end, end);
    }
    seeks_change_ = false;
    line_ = std::min(line_, script_.lines().size() - 1);
    if (wanted_line_) {
        line_ = std::min(*std::exchange(wanted_line_, std::nullopt), script_.lines().size() - 1);
        wanted_ = end_of_line(line_);
        if (!is_active()) {
            ImGui::SetKeyboardFocusHere();
        }
    }
}

// --------------------------------------------------------------- The keyboard and the mouse

void ScriptEditor::take_keys() {
    holds_cursor_ = false;
    if (!is_active()) {
        popup_.reset();
        return;
    }
    const ImGuiIO& io = ImGui::GetIO();
    const ImGuiID own = ImGui::GetID("script keys");
    constexpr ImGuiInputFlags again = ImGuiInputFlags_Repeat;
    // The field and the navigation do not get these keys at all. Escape would take back everything
    // that has been typed.
    const auto take = [&](ImGuiKey key) {
        ImGui::SetKeyOwner(key, own, ImGuiInputFlags_LockThisFrame);
        return ImGui::IsKeyPressed(key, again, own);
    };
    const auto is_pressed = [&](ImGuiKeyChord keys) {
        return ImGui::IsKeyChordPressed(keys, again, ImGuiKeyOwner_Any);
    };
    const bool escape = take(ImGuiKey_Escape);
    const bool tab = !io.KeyCtrl && take(ImGuiKey_Tab);
    bool enter = false;
    if (popup_ && (popup_->is_typed || popup_->is_chosen) && !io.KeyCtrl && !io.KeyShift) {
        const bool usual = take(ImGuiKey_Enter);
        enter = take(ImGuiKey_KeypadEnter) || usual;
    }
    const int step = (ImGui::IsKeyPressed(ImGuiKey_DownArrow) ? 1 : 0) -
                     (ImGui::IsKeyPressed(ImGuiKey_UpArrow) ? 1 : 0);

    if (io.KeyAlt) {
        ImGui::SetKeyOwner(ImGuiMod_Alt, own);  // or the menu would take the keyboard after it
        result_.moves = step;
        holds_cursor_ = step != 0;
    } else if (popup_ && step != 0) {
        const int count = static_cast<int>(popup_->words.size());
        popup_->now = (popup_->now + step + count) % count;
        popup_->first =
            std::clamp(popup_->first, std::max(popup_->now - most_rows + 1, 0), popup_->now);
        popup_->is_chosen = true;
        holds_cursor_ = true;
    }
    if (popup_ && (enter || tab)) {
        wish_ = Wish::Accept;
    } else if (tab || is_pressed(ImGuiMod_Ctrl | ImGuiKey_Space)) {
        wish_ = Wish::Suggest;
    } else if (popup_ && escape) {
        popup_.reset();
    } else if (escape) {
        wish_ = Wish::Leave;
    } else if (is_pressed(ImGuiMod_Ctrl | ImGuiKey_Z)) {
        wish_ = Wish::Undo;
    } else if (is_pressed(ImGuiMod_Ctrl | ImGuiKey_Y) ||
               is_pressed(ImGuiMod_Ctrl | ImGuiMod_Shift | ImGuiKey_Z)) {
        wish_ = Wish::Redo;
    } else if (is_pressed(ImGuiKey_Backspace) && cursor_ == selection_) {
        const Place place = place_of(cursor_);
        const std::size_t line = script_.begin_of(place.line);
        if (place.line > 0 && place.column == 0 && static_cast<std::size_t>(cursor_) > line) {
            wish_ = Wish::Join;
        }
    }
}

void ScriptEditor::take_mouse() {
    if (!popup_) {
        return;
    }
    ImGuiIO& io = ImGui::GetIO();
    const ImRect area(popup_->corner,
                      {popup_->corner.x + popup_->size.x, popup_->corner.y + popup_->size.y});
    if (!area.Contains(io.MousePos)) {
        return;
    }
    const int count = static_cast<int>(popup_->words.size());
    const int first = popup_->first - static_cast<int>(io.MouseWheel * 3);
    popup_->first = std::clamp(first, 0, std::max(count - most_rows, 0));
    if (!io.MouseClicked[ImGuiMouseButton_Left]) {
        return;
    }
    // The field would lose the keyboard if it saw this click.
    io.MouseClicked[ImGuiMouseButton_Left] = false;
    if (ImGuiInputTextState* const state = ImGui::GetInputTextState(id_)) {
        state->SelectedAllMouseLock = true;  // until the button is up
    }
    const float y = io.MousePos.y - popup_->corner.y - ImGui::GetStyle().WindowPadding.y;
    const int row = static_cast<int>(y / ImGui::GetTextLineHeightWithSpacing());
    if (y >= 0 && row < most_rows && popup_->first + row < count) {
        popup_->now = popup_->first + row;
        wish_ = Wish::Accept;
    }
}

bool ScriptEditor::draw_field() {
    constexpr ImGuiInputTextFlags flags =
        ImGuiInputTextFlags_WordWrap | ImGuiInputTextFlags_NoHorizontalScroll |
        ImGuiInputTextFlags_NoUndoRedo | ImGuiInputTextFlags_CallbackAlways |
        ImGuiInputTextFlags_CallbackCharFilter;
    ImGui::PushStyleColor(ImGuiCol_Text, IM_COL32(0, 0, 0, 0));  // then it draws no text
    ImGui::PushStyleColor(ImGuiCol_FrameBg, ground);
    const bool edited =
        ImGui::InputTextMultiline(field_name, &text_, {-FLT_MIN, -FLT_MIN}, flags, on_input, this);
    ImGui::PopStyleColor(2);
    gui_.note("script text");
    return edited;
}

int ScriptEditor::on_input(ImGuiInputTextCallbackData* data) {
    ScriptEditor& self = *static_cast<ScriptEditor*>(data->UserData);
    if (data->EventFlag == ImGuiInputTextFlags_CallbackCharFilter) {
        return self.drops(data->EventChar) ? 1 : 0;
    }
    self.follow_cursor(*data);
    return 0;
}

/// A suggestion ends with the dot or the space that comes next, and the hand of the author may
/// still write it.
bool ScriptEditor::drops(ImWchar letter) {
    const std::optional<int> end = std::exchange(taken_at_, std::nullopt);
    return end && *end == cursor_ && cursor_ > 0 &&
           letter == static_cast<ImWchar>(text_[static_cast<std::size_t>(cursor_) - 1]);
}

void ScriptEditor::follow_cursor(ImGuiInputTextCallbackData& data) {
    if (wanted_ || holds_cursor_) {
        data.CursorPos =
            std::min(std::exchange(wanted_, std::nullopt).value_or(cursor_), data.BufTextLen);
        data.SelectionStart = data.SelectionEnd = data.CursorPos;
    }
    cursor_ = data.CursorPos;
    // Without a selection both ends may be anywhere.
    selection_ = !data.HasSelection()           ? cursor_
                 : cursor_ == data.SelectionEnd ? data.SelectionStart
                                                : data.SelectionEnd;
}

void ScriptEditor::follow_author(int before, bool edited) {
    if (!edited) {
        if (cursor_ != before) {
            popup_.reset();
            typed_at_.reset();
        }
        return;
    }
    const std::string& old = script_.text();
    constexpr std::size_t longest_letter = 4;
    const bool is_longer = text_.size() > old.size() && cursor_ > 0;
    const char last = is_longer ? text_[static_cast<std::size_t>(cursor_) - 1] : '\n';
    const bool is_letter = last != '\n' && text_.size() - old.size() <= longest_letter;
    // One step back takes a word away and not a letter. The space in front of it belongs to it.
    if (!is_letter || last == ' ' || typed_at_ != before) {
        before_.push_back({old, before});
        if (before_.size() > most_moments) {
            before_.erase(before_.begin());
        }
    }
    typed_at_ = is_letter ? std::optional(cursor_) : std::nullopt;
    after_.clear();
    script_.write(scope_, text_);
    result_.changed = true;
    if (last != '\n' || popup_) {
        suggest(false);
    }
}

void ScriptEditor::fulfil(Wish wish) {
    switch (wish) {
        case Wish::Accept: accept(); break;
        case Wish::Suggest:
            suggest(true);
            if (popup_ && popup_->words.size() == 1) {
                accept();
            }
            break;
        case Wish::Leave: ImGui::ClearActiveID(); break;
        case Wish::Undo: undo(); break;
        case Wish::Redo: redo(); break;
        case Wish::Join: {
            // One of the spaces is gone, now the others and the end of the line above.
            const std::size_t line = script_.line_at(static_cast<std::size_t>(cursor_));
            const std::size_t begin = script_.begin_of(line);
            if (line > 0) {
                std::string text = text_;
                text.erase(begin - 1, static_cast<std::size_t>(cursor_) - begin + 1);
                change(std::move(text), static_cast<int>(begin) - 1);
            }
            break;
        }
        case Wish::None: break;
    }
}

// ------------------------------------------------------------------------------ The text

void ScriptEditor::show(int cursor, int selection) {
    text_ = script_.text();
    cursor_ = cursor;
    selection_ = selection;
    ImGuiInputTextState* const state = ImGui::GetInputTextState(id_);
    if (state != nullptr && is_active()) {
        state->ReloadUserBufAndKeepSelection();
        state->ReloadSelectionStart = selection;
        state->ReloadSelectionEnd = cursor;
        state->CursorFollow = true;
    }
}

void ScriptEditor::change(std::string text, int cursor) {
    script_.write(scope_, text);
    result_.changed = true;
    show(cursor, cursor);
}

void ScriptEditor::undo() {
    if (!before_.empty()) {
        step(before_, after_);
    } else if (!after_.empty()) {
        // What has been taken back in this line becomes a step of the tome, so that redo finds it.
        while (!after_.empty()) {
            step(after_, before_);
        }
        finish_line();
        result_.history = -2;
    } else {
        result_.history = -1;
    }
}

void ScriptEditor::redo() {
    if (after_.empty()) {
        result_.history = 1;
    } else {
        step(after_, before_);
    }
}

void ScriptEditor::step(std::vector<Moment>& from, std::vector<Moment>& to) {
    to.push_back({text_, cursor_});
    Moment moment = std::move(from.back());
    from.pop_back();
    typed_at_.reset();
    popup_.reset();
    change(std::move(moment.text), moment.cursor);
}

void ScriptEditor::finish_line() {
    const Place cursor = place_of(cursor_);
    const Place selection = place_of(selection_);
    script_.tidy(scope_, is_active() ? std::optional(line_) : std::nullopt);
    before_.clear();
    after_.clear();
    typed_at_.reset();
    show(offset_of(cursor), offset_of(selection));
    result_.finished = true;
}

ScriptEditor::Place ScriptEditor::place_of(int at) const {
    const std::size_t line = script_.line_at(static_cast<std::size_t>(at));
    const int column = at - static_cast<int>(script_.begin_of(line));
    return {line, std::max(column - spaces_before(script_.lines()[line].text), 0)};
}

int ScriptEditor::offset_of(const Place& place) const {
    const std::string& text = script_.lines()[place.line].text;
    const int column = std::min(spaces_before(text) + place.column, static_cast<int>(text.size()));
    return static_cast<int>(script_.begin_of(place.line)) + column;
}

int ScriptEditor::end_of_line(std::size_t line) const {
    return static_cast<int>(script_.begin_of(line) + script_.lines()[line].text.size());
}

// --------------------------------------------------------------------------- Suggestions

void ScriptEditor::suggest(bool asked) {
    popup_.reset();
    if (!is_active() || cursor_ != selection_) {
        return;
    }
    const std::size_t begin = script_.begin_of(script_.line_at(static_cast<std::size_t>(cursor_)));
    const std::string_view line =
        std::string_view(text_).substr(begin, static_cast<std::size_t>(cursor_) - begin);
    if (!asked && core::trim(line).empty()) {
        return;
    }
    Popup popup{.suggestions = core::script::suggest(scope_, line), .words = {}};
    Suggestions& found = popup.suggestions;
    if (found.subject) {
        for (const std::string& name : names_(*found.subject, found.statement)) {
            found.words.push_back({core::script::in_quotes(name), found.after});
        }
    }
    const std::string_view typed = line.substr(std::min(found.from, line.size()));
    popup.is_typed = typed.size() > (typed.starts_with('"') ? 1 : 0);
    const auto ready = std::ranges::find_if(found.words, [&](const Suggestions::Word& word) {
        return core::equal_ignoring_case(word.name, typed);
    });
    if (asked && ready != found.words.end()) {
        popup.words = {*ready};  // the word is there, what comes after it may not be
    } else {
        popup.words = fitting(std::move(found.words), typed);
    }
    if (!popup.words.empty()) {
        popup_ = std::move(popup);
    }
}

void ScriptEditor::accept() {
    if (!popup_) {
        return;
    }
    const Suggestions::Word word = popup_->words[static_cast<std::size_t>(popup_->now)];
    const std::size_t line = script_.line_at(static_cast<std::size_t>(cursor_));
    const std::size_t from = script_.begin_of(line) + popup_->suggestions.from;
    const auto end = static_cast<std::size_t>(end_of_line(line));
    popup_.reset();
    // The rest of the word that stands there goes too.
    auto to = static_cast<std::size_t>(cursor_);
    if (word.name.starts_with('"')) {
        const std::size_t mark = text_.find('"', to);
        to = mark < end ? mark + 1 : to;
    } else {
        while (to < end && !is_word_end(text_[to])) {
            ++to;
        }
    }
    const bool is_last = core::trim(std::string_view(text_).substr(to, end - to)).empty();
    const std::string words = word.name + (is_last ? word.after : "");
    std::string text = text_;
    text.replace(from, (is_last ? end : to) - from, words);
    before_.push_back({text_, cursor_});
    after_.clear();
    typed_at_.reset();
    change(std::move(text), static_cast<int>(from + words.size()));
    taken_at_ = cursor_;
    if (is_last && !word.after.empty()) {
        suggest(false);
    }
}

void ScriptEditor::draw_popup() {
    if (!popup_) {
        return;
    }
    const ImGuiStyle& style = ImGui::GetStyle();
    const float height = ImGui::GetTextLineHeightWithSpacing();
    const int count = static_cast<int>(popup_->words.size());
    const int rows = std::min(count, most_rows);
    const int last = std::min(popup_->first + rows, count);
    const std::string key =
        explanation_of(popup_->words[static_cast<std::size_t>(popup_->now)].name);
    float width = width_of("0") * (key.empty() ? 16.0F : 40.0F);
    for (int i = popup_->first; i < last; ++i) {
        width = std::max(width, width_of(popup_->words[static_cast<std::size_t>(i)].name));
    }
    const std::string explanation = key.empty() ? std::string() : gui_.text(key);
    ImGui::PushFont(usual_font(), 0);
    const float below =
        explanation.empty()
            ? 0
            : ImGui::CalcTextSize(explanation.c_str(), nullptr, false, width).y + height / 2;
    ImGui::PopFont();

    popup_->size = {width + style.WindowPadding.x * 2 + style.ScrollbarSize,
                    height * static_cast<float>(rows) + below + style.WindowPadding.y * 2};
    const ImGuiViewport& screen = *ImGui::GetMainViewport();
    const float line = ImGui::GetFontSize();
    popup_->corner = {cursor_place_.x - style.WindowPadding.x, cursor_place_.y + line + 2};
    if (popup_->corner.y + popup_->size.y > screen.Pos.y + screen.Size.y) {
        popup_->corner.y = cursor_place_.y - popup_->size.y - 2;  // above the line then
    }
    popup_->corner.x = std::clamp(popup_->corner.x, screen.Pos.x,
                                  std::max(screen.Pos.x + screen.Size.x - popup_->size.x, 0.0F));
    ImGui::SetNextWindowPos(popup_->corner);
    ImGui::SetNextWindowSize(popup_->size);
    ImGui::PushStyleColor(ImGuiCol_WindowBg, ImGui::GetColorU32(ImGuiCol_PopupBg));
    constexpr ImGuiWindowFlags flags =
        ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoSavedSettings |
        ImGuiWindowFlags_NoFocusOnAppearing | ImGuiWindowFlags_NoNav | ImGuiWindowFlags_NoDocking;
    ImGui::Begin("##suggestions", nullptr, flags);
    ImGui::BringWindowToDisplayFront(ImGui::GetCurrentWindow());
    ImDrawList& list = *ImGui::GetWindowDrawList();
    const ImVec2 corner = ImGui::GetCursorScreenPos();
    const float right = corner.x + width + style.ScrollbarSize;
    for (int i = popup_->first; i < last; ++i) {
        const std::string& name = popup_->words[static_cast<std::size_t>(i)].name;
        const ImVec2 place{corner.x, corner.y + height * static_cast<float>(i - popup_->first)};
        if (i == popup_->now) {
            list.AddRectFilled({place.x - 4, place.y - 1}, {right, place.y + height - 2},
                               ImGui::GetColorU32(ImGuiCol_Header), style.FrameRounding);
        }
        list.AddText(place, ImGui::GetColorU32(ImGuiCol_Text), name.c_str());
        if (gui_.robot() != nullptr && gui_.robot()->wanted() == "suggestion " + name) {
            gui_.robot()->found({place.x + 5, place.y + height / 2});
        }
    }
    if (count > rows) {  // how much more there is
        const float all = height * static_cast<float>(rows);
        const float part = all * static_cast<float>(rows) / static_cast<float>(count);
        const float top = all * static_cast<float>(popup_->first) / static_cast<float>(count);
        list.AddRectFilled({right - 4, corner.y + top},
                           {right, corner.y + top + std::max(part, 8.0F)},
                           ImGui::GetColorU32(ImGuiCol_ScrollbarGrab), 2);
    }
    if (!explanation.empty()) {
        const float y = corner.y + height * static_cast<float>(rows) + height / 4;
        list.AddLine({corner.x, y}, {right, y}, ImGui::GetColorU32(ImGuiCol_Separator));
        list.AddText(usual_font(), line, {corner.x, y + height / 8},
                     ImGui::GetColorU32(ImGuiCol_Text), explanation.c_str(), nullptr, width);
    }
    ImGui::End();
    ImGui::PopStyleColor();
}

// ------------------------------------------------------------------------------- Drawing

void ScriptEditor::draw_text(const ImGuiWindow& field) {
    // ImGui has just divided the text into rows. It knows them as far as they are visible.
    const ImVector<int>& begins = ImGui::GetCurrentContext()->InputTextLineIndex.Offsets;
    const int end_of_text = static_cast<int>(text_.size());
    const float height = ImGui::GetFontSize();
    const float letter = width_of("0");
    const ImVec2 padding = ImGui::GetStyle().FramePadding;
    const ImVec2 origin{field.Pos.x + padding.x, field.Pos.y + padding.y - field.Scroll.y};
    ImRect visible = field.InnerRect;
    visible.ClipWith(ImGui::GetCurrentWindow()->ClipRect);
    ImDrawList& list = *field.DrawList;
    list.PushClipRect(visible.Min, visible.Max);
    rows_.clear();

    const std::string_view text = text_;
    const auto place_in_row = [&](int from, int at) {
        return origin.x + width_of(text.substr(static_cast<std::size_t>(from),
                                               static_cast<std::size_t>(std::max(at - from, 0))));
    };
    std::vector<Token> tokens;
    std::optional<std::size_t> line_of_tokens;
    int row = std::max(static_cast<int>((visible.Min.y - origin.y) / height), 0);
    for (; row < begins.Size; ++row) {
        const float y = origin.y + height * static_cast<float>(row);
        if (y >= visible.Max.y) {
            break;
        }
        const int from = std::min(begins[row], end_of_text);
        int to = row + 1 < begins.Size ? std::min(begins[row + 1], end_of_text) : end_of_text;
        const std::size_t number = script_.line_at(static_cast<std::size_t>(from));
        const int begin = static_cast<int>(script_.begin_of(number));
        const int end = end_of_line(number);
        to = std::min(to, end);
        const ScriptLine& line = script_.lines()[number];
        if (from == begin || rows_.empty()) {
            rows_.push_back({number, y, from == begin});
        }
        if (to == end) {
            rows_.back().end = ImVec2(place_in_row(from, end), y);
        }
        if (number == line_) {
            list.AddRectFilled({field.Pos.x, y}, {visible.Max.x, y + height},
                               IM_COL32(255, 255, 255, 14));
        }
        if (line_of_tokens != number) {
            tokens = tokens_of(line.text);
            line_of_tokens = number;
        }
        for (const Token& token : tokens) {
            const int first = std::max(begin + static_cast<int>(token.from), from);
            const int last = std::min(begin + static_cast<int>(token.to), to);
            if (first < last) {
                list.AddText({place_in_row(from, first), y}, colour_of(token.kind),
                             text.data() + first, text.data() + last);
            }
        }
        if (popup_) {
            const int word = static_cast<int>(popup_->suggestions.from) +
                             static_cast<int>(script_.begin_of(
                                 script_.line_at(static_cast<std::size_t>(cursor_))));
            if (word >= from && word <= to) {
                cursor_place_ = {place_in_row(from, word), y};
            }
        }

        const std::string trouble = is_unfinished(number) ? std::string() : trouble_of(gui_, line);
        if (trouble.empty()) {
            continue;
        }
        const ImU32 colour = colour_of_trouble(line);
        // The line under the word where the mistake is, or under the statement.
        const int at = begin + static_cast<int>(line.mistake     ? line.mistake->at
                                                : tokens.empty() ? 0
                                                                 : tokens.front().from);
        const auto word = std::ranges::find_if(
            tokens, [&](const Token& token) { return begin + static_cast<int>(token.to) > at; });
        const int last = word == tokens.end() ? at : begin + static_cast<int>(word->to);
        const int first_here = std::max(at, from);
        const int last_here = std::min(last, to);
        if (first_here < last_here || (at >= end && to == end)) {
            const float left = place_in_row(from, first_here);
            const float right = std::max(place_in_row(from, last_here), left + letter);
            list.AddLine({left, y + height - 1}, {right, y + height - 1}, colour, 1.5F);
        }
        if (to == end) {
            const float x = place_in_row(from, end) + letter * (at >= end ? 3.0F : 2.0F);
            list.AddText(usual_font(), height * 0.9F, {x, y}, colour, trouble.c_str());
        }
    }
    list.PopClipRect();

    if (text_.empty() && !is_active()) {
        list.AddText(usual_font(), height, origin, pale, gui_.text("script.empty").c_str());
    }
}

void ScriptEditor::draw_numbers(ImVec2 corner, ImVec2 size) {
    const float height = ImGui::GetFontSize();
    ImGui::SetCursorScreenPos(corner);
    const bool clicked = ImGui::InvisibleButton("##numbers", size);
    const float mouse = ImGui::GetIO().MousePos.y;
    ImDrawList& list = *ImGui::GetWindowDrawList();
    list.PushClipRect(corner, {corner.x + size.x, corner.y + size.y}, true);
    for (std::size_t i = 0; i < rows_.size(); ++i) {
        const Row& row = rows_[i];
        const ScriptLine& line = script_.lines()[row.line];
        const std::string number = std::to_string(row.line + 1);
        const float x = corner.x + size.x - width_of("0") / 2 - width_of(number);
        const std::string trouble =
            is_unfinished(row.line) ? std::string() : trouble_of(gui_, line);
        list.AddText({x, row.y},
                     !trouble.empty()    ? colour_of_trouble(line)
                     : row.line == line_ ? bright
                                         : pale,
                     number.c_str());
        const float end = i + 1 < rows_.size() ? rows_[i + 1].y : row.y + height;
        if (ImGui::IsItemHovered() && mouse >= row.y && mouse < end) {
            ImGui::PushFont(usual_font(), 0);
            if (!trouble.empty()) {
                gui_.hint(trouble);
            }
            ImGui::PopFont();
            if (clicked) {
                go_to(row.line);
            }
        }
    }
    list.PopClipRect();
}

bool ScriptEditor::scroll_to(const ImGuiWindow& field, std::size_t line, bool to_end) const {
    if (rows_.empty()) {
        return false;
    }
    // Each line has at least one row, so this never goes too far.
    const float height = ImGui::GetFontSize();
    constexpr float least = 3;
    const auto row = std::ranges::find(rows_, line, &Row::line);
    const bool is_there = row != rows_.end() && (!to_end || row->end);
    const float y = !is_there ? 0 : to_end ? row->end->y : row->y;
    float rows = 0;
    if (line < rows_.front().line ||
        (is_there && (y < field.InnerRect.Min.y || !(to_end || row->begins)))) {
        rows = -std::max(static_cast<float>(rows_.front().line - line), least);
    } else if (!is_there || y + height > field.InnerRect.Max.y) {
        rows = std::max(static_cast<float>(line - rows_.back().line), least);
    }
    if (rows != 0) {
        ImGui::SetScrollY(ImGui::FindWindowByID(field.ID), field.Scroll.y + rows * height);
    }
    return rows != 0;
}

/// "script 5" is the end of the fifth line.
void ScriptEditor::help_robot(const ImGuiWindow& field) {
    Robot* const robot = gui_.robot();
    constexpr std::string_view name = "script ";
    if (robot == nullptr || !robot->wanted().starts_with(name)) {
        return;
    }
    const std::string_view wanted = robot->wanted().substr(name.size());
    std::size_t number = 0;
    const auto [end, error] = std::from_chars(wanted.data(), wanted.data() + wanted.size(), number);
    if (error != std::errc() || number == 0 || number > script_.lines().size()) {
        return;
    }
    if (!scroll_to(field, number - 1, true)) {
        const auto row = std::ranges::find(rows_, number - 1, &Row::line);
        robot->found({row->end->x, row->end->y + ImGui::GetFontSize() / 2});
    }
}

}  // namespace ors::creator
