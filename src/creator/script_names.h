// Names for the texts of a script: a map to go to, a creature that speaks, a thing to look for.
#pragma once

#include <optional>
#include <string>
#include <vector>

#include "core/files.h"
#include "core/model/model.h"
#include "core/script/grammar.h"
#include "creator/document.h"

namespace ors::creator {

/// What the names in the script of this trigger mean. The tome's own scripts run in any area, there
/// the maps are those of the area that the author looks at.
core::script::Scope scope_of(const Document& document, const Path& place,
                             const core::Trigger& trigger, int area_shown);

/// Everything in the tome that this text could name, in the order of the alphabet. Nothing for
/// words and for files. The statement tells what the script looks for.
std::vector<std::string> names_for(core::script::Subject subject, const Document& document,
                                   const Path& trigger, const core::Statement& statement);

/// The kind of files that such a text names, nothing for all other texts.
std::optional<core::Asset> files_for(core::script::Subject subject,
                                     const core::Statement& statement);

/// All names that a scope gives to numbers. If they are different, the script has another text.
std::string names_in(const core::script::Scope& scope);

}  // namespace ors::creator
