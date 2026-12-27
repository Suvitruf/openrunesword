#include "core/game/saves.h"

#include <algorithm>
#include <charconv>
#include <cstddef>
#include <system_error>
#include <utility>

#include "core/game/corrections.h"
#include "core/game/encounter.h"
#include "core/game/roster.h"
#include "core/game/state_file.h"
#include "core/json.h"
#include "core/log.h"
#include "core/model/file_format.h"
#include "core/text.h"

namespace ors::core {
namespace {

constexpr std::string_view saves_folder = "Saves";
constexpr std::string_view interrupted_folder = "Interrupted";
constexpr std::string_view own_tomes_folder = "Tomes";
constexpr std::string_view state_file = "state.json";
constexpr std::string_view label_file = "save.json";
constexpr std::string_view picture_file = "picture.png";

std::string path(std::string_view folder, std::string_view name) {
    return std::string(folder).append("/").append(name);
}

/// The original kept the copies of all tomes in one folder and told them apart by the names of
/// their files. In 2.6.4 every world has such a folder.
std::string folder_of_copy(std::string_view tome_folder, std::string_view tome_file) {
    return path(path(folder_of_world("World", tome_folder), file_name_for(name_of(tome_folder))),
                file_name_for(tome_file.substr(0, tome_file.rfind('.'))));
}

std::string folder_of_copy(const TomeFile& tome) { return folder_of_copy(tome.folder, tome.file); }

std::string folder_of_copy(const Game& game) {
    return folder_of_copy(game.tome_folder, game.tome_file);
}

/// The folder from a label, which somebody may have changed: names like ".." do not lead out.
std::string safe_folder(std::string_view folder) {
    std::string result;
    while (!folder.empty()) {
        const auto slash = folder.find('/');
        const std::string name = file_name_for(folder.substr(0, slash));
        result = result.empty() ? name : path(result, name);
        folder.remove_prefix(slash == std::string_view::npos ? folder.size() : slash + 1);
    }
    return result;
}

bool is_tome(std::string_view file) { return to_lower(file).ends_with(".tom"); }

void remove_all(PlayerFiles& files, const std::string& folder) {
    for (const std::string& name : files.list(folder)) {
        files.remove(path(folder, name));
    }
}

/// A tome that somebody has made may name its files as it likes, but it writes only here.
std::string area_file(std::string_view folder, const Area& area) {
    return path(folder, file_name_for(area.file_name));
}

/// Only the files that belong to the tome.
bool copy_tome(PlayerFiles& files, const std::string& from, const std::string& to) {
    for (const std::string& name : files.list(from)) {
        if (name == label_file || name == picture_file) {
            continue;
        }
        const auto bytes = files.read(path(from, name));
        if (!bytes || !files.write(path(to, name), *bytes)) {
            return false;
        }
    }
    return true;
}

/// The areas that are in the memory: the party has been there.
bool write_tome(const Game& game, const std::string& folder) {
    PlayerFiles& files = *game.player_files;
    bool done = files.write(path(folder, game.tome_file), to_bytes(game.tome));
    for (const auto& area : game.tome.areas) {
        if (area->plot) {
            done = files.write(area_file(folder, *area), to_bytes(*area->plot)) && done;
        }
    }
    return files.write(path(folder, state_file), state_to_json(game)) && done;
}

/// The characters of the player are free again, as they were before the tome.
void let_party_go(PlayerFiles& files, std::string_view tome_folder, Tome& tome) {
    Roster roster(files, folder_of_world("Roster", tome_folder));
    for (const CreaturePtr& creature : tome.creatures.snapshot()) {
        if (!creature->is(Creature::RequiredInTome)) {
            release(roster, creature->name);
            tome.creatures.remove(creature);
        }
    }
}

std::string folder_of_saved(int number) { return path(saves_folder, std::to_string(number)); }

/// The label is the last file that is written, so a folder with it is complete.
bool write_label(const Game& game, std::string_view folder, Json label = {}) {
    label["tome"] = game.tome.name;
    label["tome_folder"] = game.tome_folder;
    label["tome_file"] = game.tome_file;
    return game.player_files->write(path(folder, label_file), to_text(label));
}

/// Nothing if it is damaged.
std::optional<SavedGame> read_label(const PlayerFiles& files, std::string_view folder) {
    const std::string name = path(folder, label_file);
    const Json json = parse_json(files.read(name).value_or(""));
    if (!json.is_object()) {
        log_error("Cannot open {}", name);
        return std::nullopt;
    }
    SavedGame saved;
    read(json, "name", saved.name);
    read(json, "time", saved.time);
    read(json, "tome", saved.tome);
    read(json, "tome_folder", saved.tome_folder);
    read(json, "tome_file", saved.tome_file);
    saved.tome_folder = safe_folder(saved.tome_folder);
    saved.tome_file = file_name_for(saved.tome_file);
    return saved;
}

/// "3/save.json" -> 3. 0 if the folder is not a number.
template <class Number = int>
Number number_of(std::string_view name) {
    Number number = 0;
    const char* const end = name.data() + std::min(name.find('/'), name.size());
    const auto result = std::from_chars(name.data(), end, number);
    return result.ec == std::errc() && result.ptr == end ? number : 0;
}

/// For one more folder inside this one.
int next_number(const PlayerFiles& files, std::string_view folder) {
    int number = 1;
    for (const std::string& name : files.list(folder)) {
        number = std::max(number, number_of(name) + 1);
    }
    return number;
}

}  // namespace

std::vector<TomeFile> list_own_tomes(const PlayerFiles& files, std::string_view world_folder) {
    const std::string shelf = folder_of_world(own_tomes_folder, world_folder);
    std::vector<TomeFile> tomes;
    for (const std::string& file : files.list(shelf)) {
        // On the shelf or one step deeper, like the tomes of the game
        if (!is_tome(file) || std::ranges::count(file, '/') > 1) {
            continue;
        }
        const std::string name = path(shelf, file);
        if (auto tome = open_new_tome(name, files.read(name))) {
            const bool is_created = name_of(file).starts_with(created_tome_prefix);
            tomes.push_back({.folder = std::string(folder_of(name)),
                             .file = std::string(name_of(name)),
                             .tome = std::move(tome),
                             .created = is_created ? number_of<std::int64_t>(file) : 0,
                             .is_own = true});
        }
    }
    sort_tomes(tomes);
    return tomes;
}

std::optional<TomeFile> keep_own_tome(PlayerFiles& files, std::string_view world_folder,
                                      const Tome& tome, std::int64_t time) {
    const std::string shelf = folder_of_world(own_tomes_folder, world_folder);
    const auto folder = [&] { return path(shelf, std::to_string(time)); };
    while (!files.list(folder()).empty()) {
        ++time;
    }
    const std::string name = std::string(created_tome_prefix) + std::to_string(time);
    TomeFile file{folder(), name + ".tom", std::make_shared<Tome>(tome), time, /*is_own=*/true};
    bool done = true;
    for (const auto& area : file.tome->areas) {
        area->file_name = name + std::to_string(area->index) + ".rsa";
        done = files.write(path(file.folder, area->file_name), to_bytes(*area->plot)) && done;
        area->plot = nullptr;  // like in a tome that has just been read
    }
    if (done && files.write(path(file.folder, file.file), to_bytes(*file.tome))) {
        return file;
    }
    remove_all(files, file.folder);
    return std::nullopt;
}

void delete_own_tome(PlayerFiles& files, const TomeFile& file) {
    reset_tome(files, file);
    if (std::ranges::count_if(files.list(file.folder), is_tome) <= 1) {
        remove_all(files, file.folder);
        return;
    }
    // Another tome lies there too, nobody knows whose pictures these are.
    for (const auto& area : file.tome->areas) {
        files.remove(area_file(file.folder, *area));
    }
    files.remove(path(file.folder, file.file));
}

std::shared_ptr<Tome> find_copy(const PlayerFiles& files, const TomeFile& file) {
    const std::string name = path(folder_of_copy(file), file.file);
    const auto bytes = files.read(name);
    return bytes ? open_file<Tome>(name, bytes) : nullptr;
}

std::shared_ptr<Tome> open_tome(PlayerFiles& files, const TomeFile& file) {
    if (auto copy = find_copy(files, file)) {
        if (!copy->is(Tome::OnAdventure)) {
            // Somebody is still here only if the program was closed in the very beginning.
            let_party_go(files, file.folder, *copy);
        }
        return copy;
    }
    reset_tome(files, file);  // a damaged copy
    return std::make_shared<Tome>(*file.tome);
}

bool keep_copy(const Game& game) {
    return game.player_files != nullptr && !game.tome_file.empty() &&
           write_tome(game, folder_of_copy(game));
}

void reset_tome(PlayerFiles& files, const TomeFile& file) {
    if (const auto tome = find_copy(files, file)) {
        let_party_go(files, file.folder, *tome);
    }
    remove_all(files, folder_of_copy(file));
}

void renew_tome(PlayerFiles& files, const TomeFile& file) {
    const auto copy = find_copy(files, file);
    if (!copy || !copy->is(Tome::OnAdventure)) {
        reset_tome(files, file);
    }
}

void forget_copy(const Game& game) {
    if (game.player_files != nullptr && !game.tome_file.empty()) {
        remove_all(*game.player_files, folder_of_copy(game));
    }
}

std::shared_ptr<Area> open_area(Game& game, int index) {
    auto area = game.tome.areas.find(index);
    if (!area || area->plot) {
        return area;
    }
    std::string name = game.files.find(game.tome_folder, area->file_name);
    if (name.empty()) {
        name = path(game.tome_folder, area->file_name);
    }
    const auto read = [&](const std::string& file) {
        return game.player_files != nullptr ? game.player_files->read(file) : std::nullopt;
    };
    auto bytes = read(area_file(folder_of_copy(game), *area));
    if (!bytes) {
        bytes = read(name);  // the tome belongs to the player
    }
    const bool is_of_game = !bytes;
    if (is_of_game) {
        bytes = game.files.read(name);
    }
    const auto plot = open_file<Plot>(name, bytes);
    if (!plot) {
        return nullptr;
    }
    if (is_of_game && has_corrections(game.tome_folder)) {
        correct_mistakes(*plot, game.tome.name);
    }
    area->plot = plot;
    return area;
}

bool resume(Game& game) {
    Tome& tome = game.tome;
    const auto area = open_area(game, tome.area_index);
    const auto map = area ? area->plot->maps.find(tome.map_index) : nullptr;
    if (!map) {
        return false;
    }
    game.area = area;
    game.map = map;
    tome.map_x = std::clamp(tome.map_x, 0, map->last_x());
    tome.map_y = std::clamp(tome.map_y, 0, map->last_y());
    game.walk.goal = game.position();
    game.walk.retreat = game.position();
    std::optional<std::string> state;
    if (game.player_files != nullptr) {
        state = game.player_files->read(path(folder_of_copy(game), state_file));
    }
    state_from_json(game, state.value_or("{}"));
    return true;
}

std::vector<SavedGame> list_saved_games(const PlayerFiles& files) {
    std::vector<SavedGame> games;
    for (const std::string& name : files.list(saves_folder)) {
        const int number = number_of(name);
        const std::string folder = folder_of_saved(number);
        if (path(saves_folder, name) != path(folder, label_file)) {
            continue;
        }
        if (auto saved = read_label(files, folder)) {
            saved->number = number;
            games.push_back(std::move(*saved));
        }
    }
    // The clock may have been turned back meanwhile, but the numbers always grow.
    std::sort(games.begin(), games.end(),
              [](const SavedGame& a, const SavedGame& b) { return a.number > b.number; });
    return games;
}

int new_saved_number(const PlayerFiles& files) { return next_number(files, saves_folder); }

std::string picture_of(const PlayerFiles& files, const SavedGame& saved) {
    return files.read(path(folder_of_saved(saved.number), picture_file)).value_or("");
}

bool save_game(const Game& game, std::string_view name, std::int64_t time, std::string_view picture,
               const SavedGame* old) {
    if (!keep_copy(game)) {
        return false;
    }
    PlayerFiles& files = *game.player_files;
    const std::string folder = folder_of_saved(new_saved_number(files));

    Json label;
    label["name"] = name;
    label["time"] = time;
    if (!copy_tome(files, folder_of_copy(game), folder) ||
        !files.write(path(folder, picture_file), picture) ||
        !write_label(game, folder, std::move(label))) {
        remove_all(files, folder);
        return false;
    }
    if (old != nullptr) {
        delete_saved_game(files, *old);
    }
    return true;
}

void delete_saved_game(PlayerFiles& files, const SavedGame& saved) {
    // Without the label it is no longer a saved game, even if something interrupts the rest.
    const std::string folder = folder_of_saved(saved.number);
    files.remove(path(folder, label_file));
    remove_all(files, folder);
}

std::optional<TomeFile> load_game(PlayerFiles& files, const SavedGame& saved) {
    const std::string folder = folder_of_saved(saved.number);
    const std::string name = path(folder, saved.tome_file);
    const auto tome = open_file<Tome>(name, files.read(name));
    if (!tome) {
        return std::nullopt;
    }
    TomeFile file{saved.tome_folder, saved.tome_file, tome};
    reset_tome(files, file);  // another party may be there now
    if (!copy_tome(files, folder, folder_of_copy(file))) {
        return std::nullopt;
    }
    return file;
}

bool remember_place(const Game& game) {
    if (game.player_files == nullptr) {
        return false;
    }
    PlayerFiles& files = *game.player_files;
    const std::vector<std::string> before = files.list(interrupted_folder);
    const std::string folder =
        path(interrupted_folder, std::to_string(next_number(files, interrupted_folder)));
    if (!write_tome(game, folder) || !write_label(game, folder)) {
        remove_all(files, folder);
        return false;
    }
    for (const std::string& name : before) {
        files.remove(path(interrupted_folder, name));
    }
    return true;
}

void forget_place(PlayerFiles& files) { remove_all(files, std::string(interrupted_folder)); }

std::optional<TomeFile> return_to_place(PlayerFiles& files) {
    int last = 0;
    for (const std::string& name : files.list(interrupted_folder)) {
        if (name_of(name) == label_file) {
            last = std::max(last, number_of(name));
        }
    }
    const std::string folder = path(interrupted_folder, std::to_string(last));
    const auto place = last > 0 ? read_label(files, folder) : std::nullopt;
    std::optional<TomeFile> file;
    if (place) {
        const std::string name = path(folder, place->tome_file);
        const auto tome = open_file<Tome>(name, files.read(name));
        TomeFile found{place->tome_folder, place->tome_file, tome};
        // Areas where the party has not been since the tome was opened are only in the copy, and
        // it stays under these files.
        if (tome && copy_tome(files, folder, folder_of_copy(found))) {
            file = std::move(found);
        }
    }
    forget_place(files);
    return file;
}

}  // namespace ors::core
