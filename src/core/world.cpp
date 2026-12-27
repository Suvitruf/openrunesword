#include "core/world.h"

#include <algorithm>
#include <array>
#include <iterator>
#include <utility>

#include "core/ini.h"
#include "core/log.h"
#include "core/model/file_format.h"
#include "core/text.h"

namespace ors::core {
namespace {

std::vector<std::string_view> split(std::string_view text, char separator) {
    std::vector<std::string_view> parts;
    while (!text.empty()) {
        const auto end = text.find(separator);
        parts.push_back(trim(text.substr(0, end)));
        text.remove_prefix(end == std::string_view::npos ? text.size() : end + 1);
    }
    return parts;
}

/// 2004:Dt_Main.frm:6881
Kingdom load_kingdom(const Ini& ini, const Tome& templates, int number) {
    const std::string section = "Kingdom" + std::to_string(number);
    Kingdom kingdom;
    kingdom.name = ini.get(section, "Name", "Untitled");
    kingdom.name_set = ini.get_int(section, "NameSet", 0);

    const std::string location = ini.get(section, "Location");
    const std::array<int*, 4> sides{&kingdom.left, &kingdom.top, &kingdom.width, &kingdom.height};
    const auto numbers = split(location, ',');
    for (std::size_t i = 0; i < sides.size() && i < numbers.size(); ++i) {
        *sides[i] = leading_number(numbers[i]);
    }

    const auto add_pictures = [&](const char* key, std::optional<bool> male) {
        const std::string list = ini.get(section, key);
        for (const std::string_view picture : split(list, ',')) {
            kingdom.pictures.push_back({std::string(part_of(picture, 1)),
                                        leading_number(part_of(picture, 2)),
                                        leading_number(part_of(picture, 3)), male});
        }
    };
    add_pictures("PictureFiles", {});
    add_pictures("PictureFilesFemale", false);  // World.cls:227
    add_pictures("PictureFilesMale", true);

    const std::string character = ini.get(section, "Template");
    for (const CreaturePtr& creature : templates.creatures) {
        if (creature->name == character) {
            kingdom.character = creature;
            break;
        }
    }
    return kingdom;
}

/// "Lord,Baron,Sir". "<none>" is an empty list.
std::vector<std::string> list_of_names(std::string_view text) {
    std::vector<std::string> names;
    for (const std::string_view name : split(text, ',')) {
        if (!name.empty() && name != "<none>") {
            names.emplace_back(name);
        }
    }
    return names;
}

/// Three lines after the name of the set: titles, names, nicknames. Not every line of names has a
/// key, so this is not a file of settings. Random.bas:889
std::map<int, NameSet> read_name_sets(std::string text) {
    std::erase(text, '\r');
    constexpr std::string_view heading = "[nameset";
    std::map<int, NameSet> sets;
    const std::vector<std::string_view> lines = split(text, '\n');
    for (std::size_t i = 0; i + 3 < lines.size(); ++i) {
        if (!to_lower(lines[i]).starts_with(heading)) {
            continue;
        }
        const auto values = [&](std::size_t line) {
            const auto equals = lines[line].find('=');
            return list_of_names(equals == std::string_view::npos ? lines[line]
                                                                  : lines[line].substr(equals + 1));
        };
        sets.emplace(leading_number(lines[i].substr(heading.size())),
                     NameSet{values(i + 1), values(i + 2), values(i + 3)});
    }
    return sets;
}

/// Only the files of 2.6.x have these lines. "Formula" says how much magic a character has, but it
/// is "4 x Will" in all known worlds. World.cls:173
void read_rules(const Ini& ini, Ruleset& rules) {
    rules = community_rules();
    rules.skill_points_per_level =
        ini.get_int("World", "SkillPtsPerLevel", rules.skill_points_per_level);
    rules.hp_per_level = ini.get_int("World", "HPPerLevel", rules.hp_per_level);
    rules.magic_per_level = ini.get_int("World", "MagicPerLevel", rules.magic_per_level);
    const std::string currency = ini.get("World", "Currency");
    if (!part_of(currency, 1).empty()) {
        rules.currency = part_of(currency, 1);
        rules.currency_picture = part_of(currency, 2);
        rules.money_is_gold = equal_ignoring_case(rules.currency, "Gold piece") ||
                              equal_ignoring_case(rules.currency, "Gold coin");
    }
}

std::optional<World> load_world(const GameFiles& files, const std::string& folder,
                                std::string_view file) {
    const Ini ini(decode_text(files.read(files.find(folder, file)).value_or("")));
    const std::string tome_file = ini.get("World", "Tome");
    const auto tome = open_file<Tome>(tome_file, files.read(files.find(folder, tome_file)));
    if (!tome) {
        return std::nullopt;
    }
    World world;
    world.folder = folder;
    world.name = ini.get("World", "Name", "Untitled");
    world.picture = files.find(folder, ini.get("World", "PictureFile"));
    if (is_community(folder)) {
        read_rules(ini, world.rules);
    }
    const int kingdoms = ini.get_int("World", "Kingdoms", 0);
    for (int number = 1; number <= kingdoms; ++number) {
        Kingdom kingdom = load_kingdom(ini, *tome, number);
        // "archer6.bmp" for the dwarves of Glorantha is nowhere.
        std::erase_if(kingdom.pictures, [&](const Kingdom::Picture& picture) {
            return find_asset(files, Asset::Creature, folder_of_world("Tomes", folder),
                              picture.file)
                .empty();
        });
        if (kingdom.character) {
            world.kingdoms.push_back(std::move(kingdom));
        } else {
            log_debug("World {}: kingdom {} has no character", world.name, kingdom.name);
        }
    }
    if (world.kingdoms.empty()) {
        return std::nullopt;  // MiddleEarth of 2.6.1 is not finished
    }
    return world;
}

}  // namespace

std::vector<Kingdom::Picture> Kingdom::pictures_for(bool male) const {
    std::vector<Picture> result;
    std::copy_if(pictures.begin(), pictures.end(), std::back_inserter(result),
                 [&](const Picture& picture) { return picture.male.value_or(male) == male; });
    return result;
}

std::vector<World> load_worlds(const GameFiles& files) {
    std::vector<World> worlds;
    const std::string roster = folder_of_world("Roster", {});
    for (const std::string& file : files.files_in(roster)) {
        if (to_lower(file).ends_with(".ini")) {
            if (auto world = load_world(files, roster, file)) {
                worlds.push_back(std::move(*world));
            }
        }
    }
    // modCreateCharacter.bas:4
    const std::string community = std::string(community_folder) + "/" + roster;
    for (const std::string& name : files.folders_in(community)) {
        const std::string folder = community + "/" + name;
        if (auto world = load_world(files, folder, name + ".ini")) {
            world->name_sets =
                read_name_sets(decode_text(files.read(folder + "/" + name + ".txt").value_or("")));
            worlds.push_back(std::move(*world));
        }
    }
    return worlds;
}

const World* find_world(const std::vector<World>& worlds, std::string_view tome_folder) {
    const std::string folder = folder_of_world("Roster", tome_folder);
    const auto found = std::find_if(worlds.begin(), worlds.end(), [&](const World& world) {
        return equal_ignoring_case(world.folder, folder);
    });
    return found == worlds.end() ? nullptr : &*found;
}

Ruleset rules_for(const std::vector<World>& worlds, std::string_view tome_folder) {
    if (const World* const world = find_world(worlds, tome_folder)) {
        return world->rules;
    }
    return is_community(tome_folder) ? community_rules() : Ruleset();
}

}  // namespace ors::core
