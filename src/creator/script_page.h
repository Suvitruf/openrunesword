// The tab of a trigger with its script: the text, and under it the line where the cursor is, as
// lists to choose from. frmTriggerProp.frm
#pragma once

#include <cstddef>
#include <string>
#include <vector>

#include "core/model/model.h"
#include "creator/desk.h"
#include "creator/objects.h"
#include "creator/script_editor.h"
#include "creator/script_text.h"

namespace ors::creator {

class ScriptPage {
public:
    ScriptPage(Desk& desk, Path place);
    ScriptPage(const ScriptPage&) = delete;
    ScriptPage& operator=(const ScriptPage&) = delete;

    void draw(core::Trigger& trigger);

    /// A window that has just been opened begins with the script, if there is one.
    bool comes_first(const core::Trigger& trigger);
    /// The tab comes to the front, and the cursor to this line.
    void show(std::size_t line);

private:
    void follow(const core::Trigger& trigger);
    void draw_tools(core::Trigger& trigger);
    void draw_statement(core::Trigger& trigger);

    // Whole lines.
    void add(core::Trigger& trigger, core::Op op);
    void remove(core::Trigger& trigger);
    /// One line up, -1, or down, 1.
    void move(core::Trigger& trigger, int step);
    /// Lines where something is wrong, the first one that comes after the cursor is in front.
    std::vector<std::size_t> troubles() const;

    /// The trigger gets the statements of the text.
    void store(core::Trigger& trigger);
    void finish(core::Trigger& trigger, std::size_t line);

    std::vector<std::string> names(core::script::Subject subject, const core::Statement& statement);

    Desk& desk_;
    Path place_;
    ScriptText script_;
    ScriptEditor editor_;
    ScriptText::Scope scope_{};  // for this frame
    std::string names_;          // that the text shows now
    std::string filter_;         // of the list of statements
    bool is_new_ = true;
};

}  // namespace ors::creator
