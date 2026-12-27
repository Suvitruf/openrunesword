#include "creator/statement_fields.h"

#include <imgui.h>
#include <misc/cpp/imgui_stdlib.h>

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdlib>
#include <format>
#include <string_view>
#include <utility>

#include "core/script/value.h"
#include "core/script/variables.h"
#include "core/text.h"
#include "creator/script_names.h"
#include "creator/script_text.h"

namespace ors::creator {
namespace {

using core::Op;
using core::Statement;
using core::script::List;
using core::script::Piece;
using core::script::Scope;
using core::script::Subject;

std::string_view name_of(Op op) { return core::script::syntax_of(static_cast<int>(op))->name; }

std::string explanation_of(const Gui& gui, Op op) {
    return gui.text(std::format("statement.{}", static_cast<int>(op)));
}

/// How a name looks in a list: without quotation marks, and a rune or an ending that is not there
/// has a name too.
std::string shown_name(const Gui& gui, const core::script::Choice& choice, std::string in_line) {
    if (choice.is_own) {
        const std::string number = in_line.substr(in_line.rfind('"') + 1);  // of the second Wolf
        return choice.name + (number.empty() ? "" : " " + number);
    }
    return in_line.empty() ? gui.text("choice.nothing") : in_line;
}

std::string_view key_of(Subject subject) {
    constexpr std::array<std::string_view, 11> keys{
        "text.words", "text.speaker",   "text.picture", "text.sound", "text.music", "text.video",
        "text.tile",  "text.encounter", "text.theme",   "text.map",   "text.name"};
    return keys.at(static_cast<std::size_t>(subject));
}

/// Hints for lists whose names do not say what they are for.
std::string_view key_of(List list) {
    switch (list) {
        case List::Exits: return "list.exits";
        case List::Layers: return "list.layers";
        case List::Endings: return "list.endings";
        case List::Damages: return "list.damages";
        case List::Groups: return "list.groups";
        case List::Dialogs: return "list.dialogs";
        case List::Scenes: return "list.scenes";
        case List::Motives: return "list.motives";
        case List::Enemies: return "list.motives";
        case List::Origins: return "list.origins";
        case List::Effects: return "list.effects";
        case List::EffectFrames: return "list.frames";
        case List::Frames: return "list.frames";
        case List::Traders: return "list.traders";
        default: return {};
    }
}

/// The widgets of one statement, side by side as far as they fit.
class StatementFields {
public:
    StatementFields(const Fields& fields, const Scope& scope, Statement& statement,
                    const NamesForText& names)
        : fields_(fields), scope_(scope), statement_(statement), names_(names) {}

    bool draw() {
        draw_kind();
        const core::script::Syntax* const syntax = core::script::syntax_of(statement_.kind);
        if (syntax == nullptr) {
            return changed_;
        }
        for (const Piece& piece : syntax->parts()) {
            ++number_;
            ImGui::PushID(number_);
            draw_piece(piece);
            ImGui::PopID();
        }
        if (changed_) {
            for (const Piece& piece : core::script::syntax_of(statement_.kind)->parts()) {
                complete(piece);
            }
        }
        return changed_;
    }

private:
    int& byte(int at) { return statement_.b[static_cast<std::size_t>(at)]; }
    std::string robot_name(std::string_view part = {}) const {
        return std::format("part {}{}{}", number_, part.empty() ? "" : " ", part);
    }

    /// The next widget is so wide.
    void place(float width) {
        if (!std::exchange(begins_row_, false)) {
            ImGui::SameLine();
            if (ImGui::GetContentRegionAvail().x < width) {
                ImGui::NewLine();
            }
        }
    }
    static float width_of_list(const std::string& shown) {
        const ImGuiStyle& style = ImGui::GetStyle();
        return ImGui::CalcTextSize(shown.c_str()).x + style.FramePadding.x * 2 +
               ImGui::GetFrameHeight();
    }
    static float width_of_number() { return ImGui::GetFontSize() * 7; }

    bool choose(const std::string& name, int& value, const Choices& choices) {
        const bool chosen = fields_.choose(name, value, choices, ImGuiComboFlags_WidthFitPreview);
        changed_ = changed_ || chosen;
        return chosen;
    }

    void draw_kind();
    void change_kind(Op op);
    /// One part of an unfinished line has been chosen, the others get their usual values.
    void complete(const Piece& piece);
    void complete_variable(const Piece& piece, int at);
    void draw_piece(const Piece& piece);
    void draw_word(std::string_view word) {
        place(ImGui::CalcTextSize(word.data(), word.data() + word.size()).x);
        ImGui::AlignTextToFramePadding();
        ImGui::TextUnformatted(word.data(), word.data() + word.size());
    }
    void draw_variable(const Piece& piece, int at, std::string_view side = {});
    void draw_choice(const Piece& piece);
    void draw_runes();
    void draw_text(const Piece& piece);

    const Fields& fields_;
    const Scope& scope_;
    Statement& statement_;
    const NamesForText& names_;
    int number_ = 0;  // of the piece
    bool begins_row_ = true;
    bool changed_ = false;
};

void StatementFields::draw_kind() {
    const Gui& gui = fields_.gui;
    const auto op = static_cast<Op>(statement_.kind);
    const bool is_known = core::script::syntax_of(statement_.kind) != nullptr;
    const std::string shown = op == Op::None ? gui.text("statement.none")
                              : is_known     ? std::string(name_of(op))
                                             : std::to_string(statement_.kind);
    if (ImGui::BeginCombo("##kind", shown.c_str(),
                          ImGuiComboFlags_WidthFitPreview | ImGuiComboFlags_HeightLargest)) {
        if (ImGui::IsWindowAppearing()) {
            fields_.desk.filter.clear();
        }
        if (const auto chosen = draw_statement_list(gui, fields_.desk.filter)) {
            if (*chosen != op) {
                change_kind(*chosen);
            }
            ImGui::CloseCurrentPopup();
        }
        ImGui::EndCombo();
    } else {
        gui.note("statement kind");
    }
    if (is_known && op != Op::None) {
        ImGui::SameLine();
        ImGui::PushStyleColor(ImGuiCol_Text, ImGui::GetColorU32(ImGuiCol_TextDisabled));
        ImGui::AlignTextToFramePadding();
        ImGui::TextWrapped("%s", explanation_of(gui, op).c_str());
        ImGui::PopStyleColor();
    }
}

/// If the parts are the same, "If" becomes "While" with everything that is in it.
void StatementFields::change_kind(Op op) {
    const core::script::Syntax* const before = core::script::syntax_of(statement_.kind);
    const core::script::Syntax& now = *core::script::syntax_of(static_cast<int>(op));
    if (before != nullptr && !now.parts().empty() &&
        std::ranges::equal(before->parts(), now.parts())) {
        statement_.kind = static_cast<int>(op);
    } else {
        const int index = statement_.index;
        statement_ = new_statement(scope_, op);
        statement_.index = index;
    }
    fields_.changed();
    changed_ = true;
}

void StatementFields::complete(const Piece& piece) {
    switch (piece.kind) {
        case Piece::Kind::Variable: complete_variable(piece, piece.at); break;
        case Piece::Kind::Cell:
            complete_variable(piece, 0);
            complete_variable(piece, 3);
            break;
        case Piece::Kind::Operation:
        case Piece::Kind::Choice:
            if (byte(piece.at) < 0) {
                byte(piece.at) = new_statement(scope_, static_cast<Op>(statement_.kind))
                                     .b[static_cast<std::size_t>(piece.at)];
            }
            break;
        default: break;
    }
}

void StatementFields::complete_variable(const Piece& piece, int at) {
    if (byte(at) < 0) {
        const Statement usual = new_statement(scope_, static_cast<Op>(statement_.kind));
        byte(at) = usual.b[static_cast<std::size_t>(at)];
        byte(at + 1) = usual.b[static_cast<std::size_t>(at) + 1];
    } else if (byte(at + 1) < 0) {
        const auto properties = core::script::properties_for(piece, byte(at));
        byte(at + 1) = properties.empty() ? 0 : properties.front().code;
    }
}

void StatementFields::draw_piece(const Piece& piece) {
    const Gui& gui = fields_.gui;
    switch (piece.kind) {
        case Piece::Kind::Word: draw_word(piece.word); break;
        case Piece::Kind::Option: {
            const std::string word(piece.word);
            place(ImGui::CalcTextSize(word.c_str()).x + ImGui::GetFrameHeight() * 1.5F);
            bool on = byte(piece.at) > 0;
            if (ImGui::Checkbox(word.c_str(), &on)) {
                byte(piece.at) = on ? 1 : 0;
                fields_.changed();
                changed_ = true;
            }
            gui.note(robot_name());
            break;
        }
        case Piece::Kind::Variable: draw_variable(piece, piece.at); break;
        case Piece::Kind::Cell:
            draw_word("(");
            draw_variable(piece, 0, "x");
            draw_word(",");
            draw_variable(piece, 3, "y");
            draw_word(")");
            break;
        case Piece::Kind::Operation: {
            Choices operations;
            for (int i = 0; i <= static_cast<int>(core::script::Operation::NotEqual); ++i) {
                operations.push_back(
                    {i, std::string(name_of(static_cast<core::script::Operation>(i)))});
            }
            place(width_of_list("Like"));
            choose(robot_name(), byte(piece.at), operations);
            break;
        }
        case Piece::Kind::Choice:
        case Piece::Kind::Ending: draw_choice(piece); break;
        case Piece::Kind::Runes: draw_runes(); break;
        case Piece::Kind::Text:
        case Piece::Kind::Remark: draw_text(piece); break;
        case Piece::Kind::None: break;
    }
}

/// An object and its property. Numbers and dice are in the list of objects too.
void StatementFields::draw_variable(const Piece& piece, int at, std::string_view side) {
    using namespace core::script;
    const Gui& gui = fields_.gui;
    const auto called = [&](std::string_view part) {
        return robot_name(side.empty() ? std::string(part) : std::format("{} {}", side, part));
    };
    int& object = byte(at);
    int& number = byte(at + 1);
    // Scripts have different objects for numbers below and above zero, authors need only one.
    int shown = object == NegativeContext ? PositiveContext : object;
    Choices objects;
    for (const auto& choice : objects_for(piece)) {
        if (choice.code != NegativeContext) {
            objects.push_back(
                {choice.code, choice.code == PositiveContext ? gui.text("object.number")
                              : choice.code == DiceContext   ? gui.text("object.dice")
                              : choice.code == RandomContext ? gui.text("object.random")
                                                             : choice.name});
        }
    }
    Choices properties;
    for (const auto& choice : properties_for(piece, object)) {
        properties.push_back({choice.code, choice.name});
    }
    const bool is_number = shown == PositiveContext || shown == RandomContext;
    const auto name_in = [](const Choices& list, int value) {
        const auto found = std::ranges::find(list, value, &Choice::value);
        return found == list.end() ? std::string("?") : found->name;
    };
    const std::string property = name_in(properties, number);
    const float space = ImGui::GetStyle().ItemInnerSpacing.x;
    place(width_of_list(name_in(objects, shown)) + space +
          (is_number ? width_of_number() : width_of_list(property)));

    ImGui::PushID(at);
    if (choose(called("object"), shown, objects)) {
        // The other object may have the same property.
        const auto list = properties_for(piece, shown);
        const auto same = std::ranges::find(list, property, &core::script::Choice::name);
        const bool was_object = object >= 0 && object < PositiveContext;
        object = shown;
        number = was_object && same != list.end() ? same->code
                 : list.empty()                   ? 0
                                                  : list.front().code;
    } else if (is_number) {
        ImGui::SameLine(0, space);
        ImGui::SetNextItemWidth(width_of_number());
        const bool is_random = object == RandomContext;
        constexpr int most = byte_range.to;
        int value = is_random ? number + 1 : object == NegativeContext ? -number : number;
        if (fields_.type_number(called("property"), value,
                                is_random ? Range{1, most + 1} : Range{-most, most})) {
            changed_ = true;
            number = is_random ? value - 1 : std::abs(value);
            object = is_random ? object : value < 0 ? NegativeContext : PositiveContext;
        }
        if (is_random) {
            gui.hint(gui.text("object.random.hint"));
        }
    } else {
        ImGui::SameLine(0, space);
        choose(called("property"), number, properties);
    }
    ImGui::PopID();
}

void StatementFields::draw_choice(const Piece& piece) {
    int& code = byte(piece.at);
    if (piece.list == List::EffectFrames || piece.list == List::Numbers) {
        place(width_of_number());
        ImGui::SetNextItemWidth(width_of_number());
        const Range range = piece.list == List::Numbers ? byte_range : Range{0, 64};
        changed_ = fields_.type_number(robot_name(), code, range) || changed_;
    } else {
        const auto list = core::script::choices(scope_, statement_, piece);
        Choices choices;
        std::string shown;
        for (const core::script::Choice& choice : list) {
            if (!choice.is_old || choice.code == code) {
                choices.push_back(
                    {choice.code,
                     shown_name(fields_.gui, choice, core::script::name_in_line(list, choice))});
                shown = choice.code == code ? choices.back().name : shown;
            }
        }
        place(width_of_list(shown));
        choose(robot_name(), code, choices);
    }
    if (const std::string_view key = key_of(piece.list); !key.empty()) {
        fields_.gui.hint(fields_.gui.text(key));
    }
}

void StatementFields::draw_runes() {
    constexpr int most_runes = 6;
    int count = most_runes;
    while (count > 0 && byte(count - 1) == 0) {
        --count;
    }
    const auto names = core::script::choices({}, {}, {.list = List::Runes});
    Choices runes;
    for (const core::script::Choice& rune : names) {
        runes.push_back({rune.code, shown_name(fields_.gui, rune, rune.name)});
    }
    for (int i = 0; i < std::min(count + 1, most_runes); ++i) {
        const auto now = std::ranges::find(runes, byte(i), &Choice::value);
        place(width_of_list(now == runes.end() ? "" : now->name));
        choose(robot_name(std::format("rune {}", i + 1)), byte(i), runes);
    }
}

void StatementFields::draw_text(const Piece& piece) {
    std::string text(core::script::text_at(statement_, piece));
    const bool is_remark = piece.kind == Piece::Kind::Remark;
    const std::string_view key = is_remark ? "text.remark" : key_of(piece.subject);
    bool edited = false;
    if (is_remark || piece.subject == Subject::Words) {
        edited = fields_.paragraph(key, text, 4);
    } else if (const auto kind = files_for(piece.subject, statement_)) {
        edited = fields_.file(key, text, *kind);
    } else {
        edited = fields_.name(key, text, [&] { return names_(piece.subject); });
    }
    if (edited) {
        core::script::put_text_at(statement_, piece, text);
        changed_ = true;
    }
    begins_row_ = true;
}

}  // namespace

std::optional<core::Op> draw_statement_list(const Gui& gui, std::string& filter) {
    const float letter = ImGui::GetFontSize();
    if (ImGui::IsWindowAppearing()) {
        ImGui::SetKeyboardFocusHere();
    }
    ImGui::SetNextItemWidth(letter * 16);
    const bool entered =
        ImGui::InputTextWithHint("##statement filter", gui.text("statement.find").c_str(), &filter,
                                 ImGuiInputTextFlags_EnterReturnsTrue);
    gui.note("statement filter");

    std::optional<Op> first;
    std::optional<Op> chosen;
    std::optional<Op> looked_at;
    if (ImGui::BeginChild("statements", {letter * 16, letter * 18})) {
        for (const StatementGroup& group : statement_groups()) {
            const auto fits = [&](Op op) {
                return core::contains_ignoring_case(name_of(op), filter) ||
                       core::contains_ignoring_case(explanation_of(gui, op), filter);
            };
            if (std::ranges::none_of(group.statements, fits)) {
                continue;
            }
            ImGui::SeparatorText(gui.text(group.key).c_str());
            for (const Op op : group.statements) {
                if (!fits(op)) {
                    continue;
                }
                first = first.value_or(op);
                const std::string name(name_of(op));
                if (ImGui::Selectable(name.c_str())) {
                    chosen = op;
                }
                gui.note("statement " + name);
                if (ImGui::IsItemHovered() || ImGui::IsItemFocused()) {
                    looked_at = op;
                }
            }
        }
    }
    ImGui::EndChild();
    ImGui::SameLine();
    if (ImGui::BeginChild("explanation", {letter * 16, letter * 18}, ImGuiChildFlags_Borders)) {
        if (const auto shown = looked_at ? looked_at : first) {
            ImGui::TextUnformatted(std::string(name_of(*shown)).c_str());
            ImGui::Separator();
            ImGui::TextWrapped("%s", explanation_of(gui, *shown).c_str());
        }
    }
    ImGui::EndChild();
    return entered ? first : chosen;
}

bool draw_statement_fields(const Fields& fields, const Scope& scope, Statement& statement,
                           const NamesForText& names) {
    return StatementFields(fields, scope, statement, names).draw();
}

}  // namespace ors::creator
