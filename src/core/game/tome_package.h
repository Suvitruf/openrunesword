// A tome in one file, for other computers: a ZIP archive with the folder of the tome. Inside it has
// the same place as in the original game, "Tomes/The Hunt" or "Tomes/Eternia/The Hunt" for 2.6.x,
// so it can also be unpacked there by hand. Packages of 2.6.x were programs for Windows that did
// the same. Am_mdi.Frm:4986
#pragma once

#include <map>
#include <optional>
#include <string>
#include <string_view>

#include "core/files.h"
#include "core/player_files.h"

namespace ors::core {

struct TomePackage {
    std::string folder{};  // "Tomes/The Hunt", "Community/Tomes/Eternia/The Hunt"
    std::string file{};    // "The Hunt.tom"
    /// What is in the folder, the tome and its areas too: "wolf.bmp", "Combat/drums.mid".
    std::map<std::string, std::string> files{};
};

std::string write_package(const TomePackage& package);

/// Authors have sent their tomes in all kinds of archives, so the tome may have any folder, and
/// pictures may lie in a folder Data beside it. The files of the game tell which of those are not
/// needed. Nothing if there is no tome.
std::optional<TomePackage> read_package(std::string_view bytes, const GameFiles& files);

/// False if the tome belongs to a world of 2.6.x that is not connected.
bool has_world(const GameFiles& files, std::string_view folder);

/// Whose tome is in a folder. `files` are those of the game and of the player together.
enum class FolderOwner { Nobody, Game, Player };
FolderOwner owner_of_folder(const GameFiles& files, const PlayerFiles& own,
                            std::string_view folder);

/// "Tomes/The Hunt 2" if a tome of the game is in "Tomes/The Hunt".
std::string folder_beside_game(const GameFiles& files, const PlayerFiles& own,
                               const std::string& folder);

/// A former tome in this folder goes away, but its pictures and sounds stay. False if the files
/// cannot be written.
bool install(const TomePackage& package, PlayerFiles& own);

}  // namespace ors::core
