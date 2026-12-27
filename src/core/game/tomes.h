// Which tomes can be played.
#pragma once

#include <cstdint>
#include <memory>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

#include "core/files.h"
#include "core/model/model.h"
#include "core/player_files.h"

namespace ors::core {

struct TomeFile {
    std::string folder;  // "Tomes/The Hunt"
    std::string file;    // "The Hunt.tom"
    std::shared_ptr<Tome> tome{};
    std::int64_t created = 0;  // when the game has made it for the player, seconds since 1970
    bool is_own = false;       // it lies in the folder of the player
};

/// Files with tomes: "Tomes/The Hunt/hunt.tom". They are on a shelf, like the folder Tomes or
/// Community/Tomes/Eternia, or one step deeper. 2004:Dt_Main.frm:6752
std::vector<std::string> list_tome_files(const GameFiles& files, const std::string& shelf);

/// Where tomes are: the folder Tomes and those of all worlds of 2.6.x.
std::vector<std::string> list_shelves(const GameFiles& files);

/// Tomes of the player lie in folders of the same names, but in another place. `own` must stay
/// there as long as somebody reads these files.
void add_own_tomes(GameFiles& files, const PlayerFiles& own);

/// The author may have saved the tome in the middle of a game, and it begins anew. Null if the file
/// is damaged. 2004:Dt_Main.frm:6793
std::shared_ptr<Tome> open_new_tome(const std::string& path,
                                    const std::optional<std::string>& bytes);

/// All tomes of the game with those of 2.6.x, sorted. The release of 2004 has The Land Beyond
/// twice, and in the original they shared one saved game. Here the copy with fewer files, without
/// pictures, is left out.
std::vector<TomeFile> list_tomes(const GameFiles& files);

/// So begin the names of all files of tomes that the game has made. 2004:Dt_Main.frm:6019
inline constexpr std::string_view created_tome_prefix = "TomeWizard";

/// False if the world of the tome is not connected any more, or if the tome itself has gone. Games
/// of the tome wait until it comes back. `files` are those of the game and of the player.
bool is_at_hand(const GameFiles& files, const TomeFile& tome);

/// By name. If several have the same one, those of 2.6.x are the last, those of the game come
/// before those of the player, and the oldest is the first.
void sort_tomes(std::vector<TomeFile>& tomes);

bool is_same_tome(const TomeFile& a, const TomeFile& b);

}  // namespace ors::core
