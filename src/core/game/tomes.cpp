#include "core/game/tomes.h"

#include <algorithm>
#include <iterator>
#include <string>
#include <tuple>
#include <utility>

#include "core/game/corrections.h"
#include "core/game/tome_package.h"
#include "core/log.h"
#include "core/model/file_format.h"
#include "core/text.h"

namespace ors::core {

namespace {

void add_tomes(const GameFiles& files, const std::string& shelf, std::vector<TomeFile>& tomes) {
    const auto first = std::ssize(tomes);  // twins in another world are other tomes
    for (const std::string& path : list_tome_files(files, shelf)) {
        const std::string folder(folder_of(path));
        const std::string name(name_of(path));
        const auto twin = std::find_if(
            tomes.begin() + first, tomes.end(),
            [&](const TomeFile& other) { return to_lower(other.file) == to_lower(name); });
        if (twin != tomes.end() &&
            files.files_in(twin->folder).size() >= files.files_in(folder).size()) {
            continue;
        }
        auto tome = open_new_tome(path, files.read(path));
        if (!tome) {
            continue;
        }
        if (has_corrections(folder)) {
            correct_mistakes(*tome);
        }
        TomeFile file{folder, name, std::move(tome)};
        if (twin != tomes.end()) {
            *twin = std::move(file);
        } else {
            tomes.push_back(std::move(file));
        }
    }
}

}  // namespace

std::vector<std::string> list_tome_files(const GameFiles& files, const std::string& shelf) {
    std::vector<std::string> folders{shelf};
    for (const std::string& folder : files.folders_in(shelf)) {
        folders.push_back(shelf + "/" + folder);
    }
    std::vector<std::string> tomes;
    for (const std::string& folder : folders) {
        for (const std::string& name : files.files_in(folder)) {
            if (to_lower(name).ends_with(".tom")) {
                tomes.push_back(folder + "/" + name);
            }
        }
    }
    return tomes;
}

std::vector<std::string> list_shelves(const GameFiles& files) {
    std::vector<std::string> shelves{"Tomes"};
    const std::string community = std::string(community_folder) + "/Tomes";
    for (const std::string& world : files.folders_in(community)) {
        shelves.push_back(community + "/" + world);
    }
    return shelves;
}

void add_own_tomes(GameFiles& files, const PlayerFiles& own) {
    std::vector<std::string> names;
    for (const std::string& folder :
         {std::string("Tomes"), std::string(community_folder) + "/Tomes"}) {
        for (const std::string& name : own.list(folder)) {
            names.push_back(folder + "/" + name);
        }
    }
    files.add(names, [&own](const std::string& name) { return own.read(name); });
}

std::shared_ptr<Tome> open_new_tome(const std::string& path,
                                    const std::optional<std::string>& bytes) {
    auto tome = open_file<Tome>(path, bytes);
    if (tome) {
        tome->set(Tome::OnAdventure, false);
        if (is_community(path) && tome->party_size == 0) {
            tome->party_size = 1;  // in 2004 this meant five. Dt_Main.frm:6921
        }
    }
    return tome;
}

std::vector<TomeFile> list_tomes(const GameFiles& files) {
    std::vector<TomeFile> tomes;
    for (const std::string& shelf : list_shelves(files)) {
        add_tomes(files, shelf, tomes);
    }
    sort_tomes(tomes);
    return tomes;
}

bool is_at_hand(const GameFiles& files, const TomeFile& tome) {
    // A tome that the game has made needs only the pictures of its world: the party has been in its
    // only area, so a saved game has everything even if the player deletes the tome.
    return has_world(files, tome.folder) && (tome.file.starts_with(created_tome_prefix) ||
                                             !files.find(tome.folder, tome.file).empty());
}

void sort_tomes(std::vector<TomeFile>& tomes) {
    std::sort(tomes.begin(), tomes.end(), [](const TomeFile& a, const TomeFile& b) {
        const auto key = [](const TomeFile& file) {
            return std::tuple(to_lower(file.tome->name), is_community(file.folder), file.is_own,
                              file.created, std::string_view(file.folder));
        };
        return key(a) < key(b);
    });
}

bool is_same_tome(const TomeFile& a, const TomeFile& b) {
    return equal_ignoring_case(a.folder, b.folder) && equal_ignoring_case(a.file, b.file);
}

}  // namespace ors::core
