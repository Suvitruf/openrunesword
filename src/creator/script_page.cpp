#include "creator/script_page.h"

#include <imgui.h>

#include <algorithm>
#include <cfloat>
#include <cstdlib>
#include <utility>

#include "creator/fields.h"
#include "creator/script_names.h"
#include "creator/statement_fields.h"

namespace ors::creator {

ScriptPage::ScriptPage(Desk& desk, Path place)
    : desk_(desk),
      place_(std::move(place)),
      editor_(desk.gui, script_, [this](core::script::Subject subject, const auto& statement) {
          return names(subject, statement);
      }) {}

bool ScriptPage::comes_first(const core::Trigger& trigger) {
    return std::exchange(is_new_, false) && !trigger.statements.empty();
}

void ScriptPage::show(std::size_t line) {
    is_new_ = true;
    editor_.go_to(line);
}

void ScriptPage::draw(core::Trigger& trigger) {
    scope_ = scope_of(desk_.document(), place_, trigger, desk_.area());
    follow(trigger);
    draw_tools(trigger);

    const float line = ImGui::GetFrameHeightWithSpacing();
    const float room = ImGui::GetContentRegionAvail().y;
    ImGui::SetNextWindowSizeConstraints({0, line * 3},
                                        {FLT_MAX, std::max(room - line * 3, line * 3)});
    ScriptEditor::Result done;
    if (ImGui::BeginChild("script", {0, room * 0.6F}, ImGuiChildFlags_ResizeY)) {
        done = editor_.draw(scope_);
    }
    ImGui::EndChild();
    if (done.changed) {
        store(trigger);
    }
    if (done.finished) {
        desk_.document().commit();
    }
    for (int i = 0; i < std::abs(done.history); ++i) {
        desk_.go_through_history(done.history > 0);
    }
    if (done.moves != 0) {
        move(trigger, done.moves);
    }
    if (ImGui::BeginChild("statement")) {
        draw_statement(trigger);
    }
    ImGui::EndChild();
}

/// Other windows change the trigger too, and undo does.
void ScriptPage::follow(const core::Trigger& trigger) {
    std::string names = names_in(scope_);
    const bool is_other = !same_statements(trigger.statements, script_.statements());
    if (is_other) {
        editor_.show_change();
    }
    if (is_other || names != names_) {
        names_ = std::move(names);
        script_.read(scope_, trigger.statements);
    }
}

// ------------------------------------------------------------------------------ Whole lines

void ScriptPage::draw_tools(core::Trigger& trigger) {
    const Gui& gui = desk_.gui;
    if (gui.button("script.new_line")) {
        filter_.clear();
        ImGui::OpenPopup("statements");
    }
    gui.explain("script.new_line");
    if (ImGui::BeginPopup("statements")) {
        if (const auto op = draw_statement_list(gui, filter_)) {
            add(trigger, *op);
            ImGui::CloseCurrentPopup();
        }
        ImGui::EndPopup();
    }
    const std::size_t line = editor_.line();
    const std::size_t count = script_.lines().size();
    const auto draw_button = [&](const char* key, bool enabled) {
        ImGui::SameLine();
        ImGui::BeginDisabled(!enabled);
        const bool pressed = gui.button(key);
        ImGui::EndDisabled();
        gui.explain(key);
        return pressed;
    };
    if (draw_button("script.remove", !script_.statements().empty())) {
        remove(trigger);
    }
    if (draw_button("script.up", line > 0)) {
        move(trigger, -1);
    }
    if (draw_button("script.down", line + 1 < count)) {
        move(trigger, 1);
    }
    if (const std::vector<std::size_t> found = troubles(); !found.empty()) {
        ImGui::SameLine();
        ImGui::PushStyleColor(ImGuiCol_Text, colour_of_trouble(script_.lines()[found.front()]));
        const std::string words =
            gui.text("script.troubles", {{"count", static_cast<int>(found.size())}});
        if (ImGui::Button(Gui::named(words, "script.troubles").c_str())) {
            editor_.go_to(found.front());
        }
        ImGui::PopStyleColor();
        gui.note("script.troubles");
        gui.explain("script.troubles");
    }
}

std::vector<std::size_t> ScriptPage::troubles() const {
    std::vector<std::size_t> found;
    const std::size_t count = script_.lines().size();
    for (std::size_t i = 1; i <= count; ++i) {
        const std::size_t number = (editor_.line() + i) % count;
        const ScriptLine& line = script_.lines()[number];
        if ((line.mistake || line.flaw) && !editor_.is_unfinished(number)) {
            found.push_back(number);
        }
    }
    return found;
}

void ScriptPage::add(core::Trigger& trigger, core::Op op) {
    const ScriptLine& now = script_.lines()[editor_.line()];
    const bool is_empty = now.statement.op() == core::Op::None && !now.is_broken();
    const std::size_t place = editor_.line() + (is_empty ? 0 : 1);
    const core::Statement statement = new_statement(scope_, op);
    if (is_empty) {
        script_.replace(scope_, place, statement);
    } else {
        script_.insert(scope_, place, statement);
    }
    if (const core::Op end = end_of(op); end != core::Op::None) {
        script_.insert(scope_, place + 1, new_statement(scope_, end));
    }
    finish(trigger, place);
}

void ScriptPage::remove(core::Trigger& trigger) {
    script_.remove(editor_.line());
    finish(trigger, std::min(editor_.line(), script_.lines().size() - 1));
}

void ScriptPage::move(core::Trigger& trigger, int step) {
    const std::size_t from = editor_.line();
    if ((step < 0 && from == 0) || (step > 0 && from + 1 == script_.lines().size())) {
        return;
    }
    script_.lift(step < 0 ? from : from + 1);
    finish(trigger, step < 0 ? from - 1 : from + 1);
}

void ScriptPage::store(core::Trigger& trigger) {
    trigger.statements = script_.statements();
    desk_.document().touch(place_);
}

void ScriptPage::finish(core::Trigger& trigger, std::size_t line) {
    store(trigger);
    desk_.document().commit();
    editor_.go_to(line);
}

// ---------------------------------------------------------------------- The line as lists

void ScriptPage::draw_statement(core::Trigger& trigger) {
    const std::size_t number = std::min(editor_.line(), script_.lines().size() - 1);
    const ScriptLine& line = script_.lines()[number];
    if (const std::string trouble = trouble_of(desk_.gui, line); !trouble.empty()) {
        ImGui::PushStyleColor(ImGuiCol_Text, editor_.is_unfinished(number)
                                                 ? ImGui::GetColorU32(ImGuiCol_TextDisabled)
                                                 : colour_of_trouble(line));
        ImGui::TextWrapped("%s", trouble.c_str());
        ImGui::PopStyleColor();
    }
    core::Statement statement = line.statement;
    const Fields fields(desk_, place_);
    ImGui::PushID(static_cast<int>(number));
    const bool changed = draw_statement_fields(
        fields, scope_, statement,
        [&](core::script::Subject subject) { return names(subject, statement); });
    ImGui::PopID();
    if (changed) {
        script_.replace(scope_, number, statement);
        store(trigger);
    }
}

std::vector<std::string> ScriptPage::names(core::script::Subject subject,
                                           const core::Statement& statement) {
    if (const auto kind = files_for(subject, statement)) {
        return desk_.gallery().names(*kind);
    }
    return names_for(subject, desk_.document(), place_, statement);
}

}  // namespace ors::creator
