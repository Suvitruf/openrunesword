// A statement of a script as lists to choose from. frmTriggerProp.frm
#pragma once

#include <functional>
#include <optional>
#include <string>
#include <vector>

#include "core/model/model.h"
#include "core/script/grammar.h"
#include "creator/fields.h"

namespace ors::creator {

/// All statements with a field to look for them, their names and what they do. Returns the one that
/// the author has chosen.
std::optional<core::Op> draw_statement_list(const Gui& gui, std::string& filter);

using NamesForText = std::function<std::vector<std::string>(core::script::Subject)>;

/// The parts of the statement stand in the order of its line. Returns true if the author has
/// changed one of them, or has chosen another statement.
bool draw_statement_fields(const Fields& fields, const core::script::Scope& scope,
                           core::Statement& statement, const NamesForText& names);

}  // namespace ors::creator
