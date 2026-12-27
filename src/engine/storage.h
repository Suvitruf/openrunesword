// Files on disk. In the browser the folder of the player lives in the memory of the browser,
// see web/storage.js.
#pragma once

#include <memory>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace ors::engine {

/// Everything inside the folder: names like "Data/Sounds/Hit.wav", folders are among them.
std::vector<std::string> list_files(const std::string& folder);

/// Only what lies in the folder itself, so this is quick even for a whole disk.
std::vector<std::string> list_folder(const std::string& folder);

/// On failure returns nothing, SDL_GetError() has the reason.
std::optional<std::string> read_file(const std::string& path);

/// Creates missing folders. The old file stays untouched if the new one cannot be written.
bool write_file(const std::string& path, std::string_view bytes);
bool remove_file(const std::string& path);

/// Creates an empty file that nobody else can hold as long as the object lives. The system lets it
/// go when the program ends, even if it falls. Null if another program has it, or this one.
std::shared_ptr<void> hold_file(const std::string& path);

/// The folder for settings and saved games, with "/" at the end. Empty if there is none.
std::string player_folder();

/// A file that comes with the port itself, for example "l10n/en.json".
std::optional<std::string> read_asset(std::string_view name);

/// Names of the files in a folder of assets, for example "music/map".
std::vector<std::string> list_assets(std::string_view folder);

/// The folder with the program, with "/" at the end.
std::string program_folder();

/// "file:///C:/My%20Tomes" for the file manager of the system.
std::string file_address(std::string_view path);

}  // namespace ors::engine
