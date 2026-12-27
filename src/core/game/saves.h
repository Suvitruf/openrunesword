// Games of the player on the disk.
//
// A tome that is played has a copy of its own. It is renewed when the party comes to another area,
// when the player saves the game and when the party leaves the tome, so the next heroes find
// everything as it was. A tome of 2.6.x loses its copy then and begins anew. A saved game is one
// more copy, with a name, a date and a picture.
//
//     World/The Hunt/The Hunt/The Hunt.tom     the tome and the party
//                             The Hunt1.rsa    an area where the party has been
//                             state.json       see state_file.h
//     Saves/3/       the same files,
//                    save.json, picture.png
//     Interrupted/1/ the same again, but without a picture, see remember_place()
//
// A copy has the names of the folder and of the file, because authors like to make a tome out of
// another one: World/The Hunt 2/The Hunt. Copies of the tomes of 2.6.x are divided by worlds:
// Community/World/Eternia/The Hunt/The Hunt.
//
// Tomes of the player lie beside them, a game never changes them. Some the game has made, others
// come from the editor or from somebody else:
//
//     Tomes/1798200000/TomeWizard1798200000.tom     the time when it was made
//                      TomeWizard17982000001.rsa
//     Tomes/My Tome/My Tome.tom
//                   wolf.bmp
//
// Those for the worlds of 2.6.x are in Community/Tomes/Eternia.
#pragma once

#include <cstdint>
#include <memory>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

#include "core/game/game.h"
#include "core/game/tomes.h"
#include "core/model/model.h"
#include "core/player_files.h"

namespace ors::core {

/// Tomes in the folder of the player that belong to this world, sorted.
std::vector<TomeFile> list_own_tomes(const PlayerFiles& files, std::string_view world_folder);

/// Keeps a new tome for this world together with its areas. Nothing if it cannot be written.
/// 2004:Dt_Main.frm:6016
std::optional<TomeFile> keep_own_tome(PlayerFiles& files, std::string_view world_folder,
                                      const Tome& tome, std::int64_t time);

/// With its pictures and sounds. The characters that are inside are free again.
/// 2004:Dt_Main.frm:11548
void delete_own_tome(PlayerFiles& files, const TomeFile& file);

/// The tome as it was left last time. Null if it is not played. 2004:Dt_Main.frm:6811
std::shared_ptr<Tome> find_copy(const PlayerFiles& files, const TomeFile& file);

/// The tome for a player who has chosen it: the copy, or a new one. If a party is on an adventure
/// there, it is inside. 2004:Dt_Main.frm:11604
std::shared_ptr<Tome> open_tome(PlayerFiles& files, const TomeFile& file);

/// Renews the copy. Call it only while the game waits for the player. 2004:Dt_Main.frm:6610
bool keep_copy(const Game& game);

/// Forgets the copy, so the tome begins anew. The characters that are inside are free again, as
/// they were before the tome.
void reset_tome(PlayerFiles& files, const TomeFile& file);
/// The author has changed the tome. The next heroes find it as it is now, but a party that is
/// inside goes on with what it has.
void renew_tome(PlayerFiles& files, const TomeFile& file);
/// The same as reset_tome() after the party has left the tome. Whoever stays inside is not free,
/// the roster still keeps the character as it was before. Dt_Main.frm:13355
void forget_copy(const Game& game);

/// An area of the tome, from the copy if the party has been there. It stays in memory with
/// everything that changes in it. Null if there is no such area or its file is damaged.
std::shared_ptr<Area> open_area(Game& game, int index);

/// Goes on with a tome from the place where the copy was made. In the original the party came to
/// that place anew: scripts worked once more and a turn passed. False if there is no such
/// place.
bool resume(Game& game);

struct SavedGame {
    int number = 0;             // of its folder
    std::string name{};         // chosen by the player
    std::int64_t time = 0;      // seconds since 1970
    std::string tome{};         // the name, "The Hunt"
    std::string tome_folder{};  // "Tomes/The Hunt"
    std::string tome_file{};    // "The Hunt.tom"
};

/// The newest one is the first.
std::vector<SavedGame> list_saved_games(const PlayerFiles& files);
/// For the next one.
int new_saved_number(const PlayerFiles& files);
/// A PNG file, empty if there is none.
std::string picture_of(const PlayerFiles& files, const SavedGame& saved);

/// Writes a new saved game, and after that removes the old one if the player replaces it. False if
/// it cannot be written, then the old one stays. 2004:Dt_Main.frm:6626
bool save_game(const Game& game, std::string_view name, std::int64_t time, std::string_view picture,
               const SavedGame* old = nullptr);
void delete_saved_game(PlayerFiles& files, const SavedGame& saved);

/// Makes the saved game the copy of its tome and returns the tome to go on with. Nothing if the
/// files are damaged. 2004:Dt_Main.frm:6665
std::optional<TomeFile> load_game(PlayerFiles& files, const SavedGame& saved);

/// The program may be closed at any moment: a phone does it with programs that nobody looks at.
/// So the place where the party is now is written down, and next time the program goes on from
/// there. Call it only while the game waits for the player.
bool remember_place(const Game& game);
/// The tome is over.
void forget_place(PlayerFiles& files);
/// The same as loading a saved game, but only once: if something fails, the player gets the menu.
std::optional<TomeFile> return_to_place(PlayerFiles& files);

}  // namespace ors::core
