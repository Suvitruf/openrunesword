// Phrases that come with the port.
#pragma once

#include <optional>
#include <string>

#include "l10n/language.h"
#include "l10n/string_table.h"

namespace ors::app {

/// The first language of the system that the port knows, otherwise English.
l10n::Language system_language();

/// Reads "ru.json" from this folder of assets. Nothing if it is missing or damaged.
std::optional<l10n::StringTable> load_strings(l10n::Language language,
                                              const std::string& folder = "l10n");

}  // namespace ors::app
