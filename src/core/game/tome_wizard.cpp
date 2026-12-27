#include "core/game/tome_wizard.h"

#include <algorithm>
#include <array>
#include <cstddef>
#include <iterator>
#include <string>
#include <string_view>
#include <utility>

#include "core/game/corrections.h"
#include "core/game/map_maker.h"
#include "core/game/map_walls.h"
#include "core/game/themes.h"
#include "core/model/file_format.h"
#include "core/text.h"

namespace ors::core {
namespace {

using Exit = std::shared_ptr<EntryPoint>;
using Themes = std::vector<std::shared_ptr<const Theme>>;

constexpr int nowhere = -1;  // the area of an exit that may lead to any map

/// A map that may become a part of the tome.
struct Part {
    Map map;
    const MapWish* wish = nullptr;
    bool is_used = false;
    int distance = 0;  // from the first map, in exits
    int party = 0;     // for whom it is, the numbers are those of TomeWish
    int level = 0;
};

using Names = std::vector<std::string>;

/// 2004:Random.bas:27
void add_files(Names& found, const GameFiles& files, std::string_view extension,
               const std::string& folder, bool also_deeper = true) {
    for (const std::string& name : files.files_in(folder)) {
        if (to_lower(name).ends_with(extension)) {
            found.push_back(files.find(folder, name));
        }
    }
    if (also_deeper) {
        for (const std::string& inner : files.folders_in(folder)) {
            add_files(found, files, extension, folder + "/" + inner);
        }
    }
}

/// Files of the library with this extension. In 2.6.x they are those of the world and those that
/// lie directly in the common folder. Random.bas:591
Names find_files(const GameFiles& files, const World& world, std::string_view extension,
                 std::string_view common, std::string_view own_library) {
    Names found;
    if (is_community(world.folder)) {
        const std::string library = std::string(community_folder) + "/Library/";
        add_files(found, files, extension,
                  library + "Worlds/" + std::string(name_of(world.folder)));
        add_files(found, files, extension, library + std::string(common), /*also_deeper=*/false);
    } else {
        add_files(found, files, extension, "Library");
    }
    if (!own_library.empty()) {
        add_files(found, files, extension, std::string(own_library));
    }
    return found;
}

/// The exit out of the tome that is not under the ground: the party begins there. Null if the map
/// has none. 2004:Random.bas:707
Exit find_start(const Map& map) {
    const auto& exits = map.entry_points;
    const auto found = std::find_if(exits.begin(), exits.end(), [](const Exit& exit) {
        const auto there = static_cast<Map::Kind>(exit->map_style());
        return exit->area_index == 0 && exit->style() < 2 &&
               (there == Map::Kind::Town || there == Map::Kind::Wilderness);
    });
    return found == exits.end() ? nullptr : *found;
}

/// For how many heroes the tome has places. 2.6.4 chose one of the numbers that the mark stands for
/// and wrote it where the mark itself should be, so the monsters were made for others.
/// Dt_Main.frm:7034
int size_of_party(int mark) {
    constexpr std::array most{1, 3, 6, 9};
    return most.at(static_cast<std::size_t>(mark));
}

/// How many cells all maps of the tome have together. 2004:Dt_Main.frm:5932
int choose_space(vb::Random& random, int size) {
    switch (size) {
        case 0: return 10'000 - random.below(4'000);
        case 1: return 25'000 - random.below(10'000);
        case 2: return 45'000 - random.below(10'000);
        default: return 70'000 - random.below(20'000);
    }
}

/// How large the map becomes and how many rooms it gets. 2004:Random.bas:371
void choose_size(vb::Random& random, Map& map, int space, const MapWish& wish) {
    struct Chance {
        int points;                // the throw gives less than that
        std::array<int, 2> rooms;  // one of them
    };
    constexpr std::array<Chance, sides_of_maps.size()> chances{
        {{15, {0, 0}}, {46, {1, 2}}, {86, {2, 3}}, {1000, {4, 4}}}};
    const auto within = [&](const Limits& limits) {
        return limits.least + random.below(limits.most - limits.least + 1);
    };
    std::size_t size = 0;
    if (wish.size) {
        size = static_cast<std::size_t>(*wish.size);
    } else {
        const int points = random.below(75) + space / 10'000 * 5;
        while (points >= chances.at(size).points) {
            ++size;
        }
    }
    map.default_width = within(sides_of_maps.at(size));
    map.default_height = within(sides_of_maps.at(size));
    const int rooms = wish.rooms ? *wish.rooms : random.one_of(chances.at(size).rooms);
    map.default_encounters = within(rooms_of_maps.at(static_cast<std::size_t>(rooms)));
}

/// All maps of the story. Exits from one to another get the new numbers of the maps. The wandering
/// monsters stay, 2.6.4 forgot them (Random.bas:654).
std::vector<Part> take_story(const Tome& story) {
    std::vector<Part> parts;
    std::vector<std::pair<int, int>> places;  // where the map was: the area and the number
    for (const auto& area : story.areas) {
        for (const auto& map : area->plot->maps) {
            parts.push_back({.map = *map, .is_used = true});
            places.push_back({area->index, map->index});
        }
    }
    for (const Part& part : parts) {
        for (const Exit& exit : part.map.entry_points) {
            if (exit->area_index > 0) {
                const auto place = std::find(places.begin(), places.end(),
                                             std::pair(exit->area_index, exit->map_index));
                exit->area_index = place != places.end() ? 1 : nowhere;
                exit->map_index = static_cast<int>(place - places.begin()) + 1;
            }
        }
    }
    return parts;
}

/// The map has not been connected with any other one yet.
Part draft_of(const Map& map) {
    Part draft{.map = map};
    for (const Exit& exit : draft.map.entry_points) {
        exit->area_index = nowhere;
    }
    return draft;
}

/// Drafts of the library that may be used. Each of them may come several times.
/// 2004:Random.bas:664, 2004:Random.bas:330
std::vector<Part> choose_drafts(const std::vector<FromLibrary<Map>>& maps, vb::Random& random,
                                int space) {
    std::vector<Part> drafts;
    for (const auto& map : maps) {
        drafts.insert(drafts.end(), static_cast<std::size_t>(random.die(6)), draft_of(*map.object));
    }
    random.shuffle(drafts);
    drafts.resize(std::min(drafts.size(), static_cast<std::size_t>(space / 7'000 * 5 + 1)));
    return drafts;
}

/// Those that the author has chosen.
std::vector<Part> take_drafts(const std::vector<WantedMap>& maps) {
    std::vector<Part> drafts;
    for (const WantedMap& wanted : maps) {
        drafts.push_back(draft_of(*wanted.map));
        drafts.back().wish = &wanted.wish;
    }
    return drafts;
}

/// Puts drafts behind the exits that lead nowhere.
class Connection {
public:
    Connection(vb::Random& random, std::vector<Part>& parts, int space)
        : random_(random), parts_(parts), space_(space) {}

    /// Sometimes goes on from the new maps, too. 2004:Random.bas:101
    void go_on(const Part& from) {
        if (space_ < 1) {
            return;
        }
        std::vector<Exit> exits;
        std::copy_if(from.map.entry_points.begin(), from.map.entry_points.end(),
                     std::back_inserter(exits), leads_nowhere);
        random_.shuffle(exits);
        open_ += static_cast<int>(exits.size()) + 1;
        for (const Exit& exit : exits) {
            const std::vector<Way> ways = ways_from(*exit);
            if (ways.empty()) {
                continue;
            }
            const Way& way = random_.one_of(ways);
            const Part& there = *way.part;
            join(from, exit, way);
            --open_;
            space_ -= there.map.default_width * there.map.default_height;
            if (random_.below(100) > open_ * 20) {
                go_on(there);
            }
        }
    }

    /// The author wants to have all the maps. Those with many exits come first: the others need
    /// them. The original took the maps in any order, and some of them were left out.
    void join_all() {
        struct Join {
            const Part* from;
            Exit exit;
            Way way;
        };
        while (true) {
            std::vector<Join> joins;
            for (const Part& part : parts_) {
                for (const Exit& exit : part.map.entry_points) {
                    if (part.is_used && leads_nowhere(exit)) {
                        for (Way& way : ways_from(*exit)) {
                            joins.push_back({&part, exit, std::move(way)});
                        }
                    }
                }
            }
            if (joins.empty()) {
                return;
            }
            random_.shuffle(joins);
            const auto exits = [](const Join& join) {
                const auto& all = join.way.part->map.entry_points;
                return std::count_if(all.begin(), all.end(), leads_nowhere);
            };
            const Join best = *std::ranges::max_element(joins, {}, exits);
            join(*best.from, best.exit, best.way);
        }
    }

private:
    struct Way {
        Part* part;
        Exit back;
    };

    void join(const Part& from, const Exit& exit, const Way& way) {
        Part& there = *way.part;
        connect(*exit, there.map, *way.back);
        connect(*way.back, from.map, *exit);
        there.is_used = true;
        there.distance = from.distance + 1;
        there.party = from.party;
        there.level = from.level;
        if (from.distance % 4 > random_.below(4)) {
            make_harder(there);
        }
    }

    static bool leads_nowhere(const Exit& exit) { return exit->area_index == nowhere; }

    /// Stairs that lead up end where other stairs lead down.
    static int opposite(int style) {
        constexpr int up = 1;
        constexpr int down = 2;
        return style == up ? down : style == down ? up : 0;
    }

    static void connect(EntryPoint& exit, const Map& map, const EntryPoint& entry) {
        exit.area_index = 1;
        exit.map_index = map.index;
        exit.entry_index = entry.index;
    }

    /// 2004:MapSketch.cls:248
    static void make_harder(Part& part) {
        constexpr int most = 3;
        if (part.level < most) {
            ++part.level;
        } else if (part.party < most) {
            ++part.party;
            part.level = 0;
        }
    }

    std::vector<Way> ways_from(const EntryPoint& exit) {
        std::vector<Way> ways;
        for (Part& part : parts_) {
            if (part.is_used || exit.map_style() != static_cast<int>(part.map.kind())) {
                continue;
            }
            const auto& entries = part.map.entry_points;
            const auto back = std::find_if(entries.begin(), entries.end(), [&](const Exit& entry) {
                return leads_nowhere(entry) && entry->style() == opposite(exit.style());
            });
            if (back != entries.end()) {
                ways.push_back({&part, *back});
            }
        }
        return ways;
    }

    vb::Random& random_;
    std::vector<Part>& parts_;
    int space_;
    int open_ = 0;  // exits without a map, as the original counted them
};

/// Decides who lives in the dungeons and what can be found there: one common theme for each map
/// and quests that are scattered all over the tome. 2004:Random.bas:393
/// Returns the themes that the author wanted if there is no room for them.
Themes add_themes(const Materials& materials, vb::Random& random, std::vector<Part>& parts,
                  int space, const std::optional<Themes>& wanted) {
    Themes common;
    Themes great;
    Themes quests;
    for (const auto& theme : materials.themes) {
        Themes& list = has_bit(theme.object->flags, Theme::Major)   ? great
                       : has_bit(theme.object->flags, Theme::Quest) ? quests
                                                                    : common;
        list.push_back(theme.object);
    }
    std::vector<Map*> maps;
    for (Part& part : parts) {
        if (part.is_used && is_made_up(part.map)) {
            maps.push_back(&part.map);
        }
        // The original wanted to add themes until all rooms have one, but it compared the number
        // of rooms with a mark from 1 to 5, so the first theme was always enough.
        if (part.is_used && needs_theme(part.map)) {
            Themes themes = part.wish != nullptr ? part.wish->themes : Themes();
            if (themes.empty() && !common.empty()) {
                themes.push_back(random.one_of(common));
            }
            for (const auto& chosen : themes) {
                const auto theme = std::make_shared<Theme>(*chosen);
                theme->style = (theme->style & ~0xF) | part.party | part.level * 4;
                part.map.themes.append(theme);
            }
        }
    }
    if (maps.empty()) {
        return wanted.value_or(Themes());
    }

    // 2004:Random.bas:419
    Themes chosen = wanted.value_or(Themes());
    if (!wanted) {
        if (!great.empty()) {
            chosen.push_back(random.one_of(great));
        }
        const int throws = quests.empty() ? 0 : vb::floor(random.next() * space / 2'500) + 1;
        for (int i = 0; i < throws; ++i) {
            const auto& quest = random.one_of(quests);
            if (std::find(chosen.begin(), chosen.end(), quest) == chosen.end()) {
                chosen.push_back(quest);
            }
        }
    }
    // The original scattered them over maps that were not in the tome, too.
    // 2004:Random.bas:196
    for (const auto& quest : chosen) {
        for (const auto& encounter : quest->encounters) {
            const auto place = random.one_of(maps)->themes.add();
            place->name = quest->name;
            place->encounters.add()->copy_from(*encounter);
        }
    }
    return {};
}

/// 2004:Random.bas:468
void finish(vb::Random& random, const Ruleset& rules, Map& map) {
    for (const Exit& exit : map.entry_points.snapshot()) {
        if (exit->area_index == nowhere) {
            remove_exit(map, exit);
        }
    }
    if (is_made_up(map)) {
        map.default_encounters =
            std::max(map.default_encounters, static_cast<int>(map.themes.size()));
        make_map(random, rules, map);
    } else {
        spread_themes(random, rules, map);
    }
}

}  // namespace

bool is_made_up(const Map& map) { return has_bit(map.generate, Map::UponEntry); }

bool needs_theme(const Map& map) {
    return is_made_up(map) ||
           std::any_of(map.encounters.begin(), map.encounters.end(),
                       [](const auto& encounter) { return waits_for_theme(*encounter); });
}

bool is_story_theme(const Theme& theme) {
    return has_bit(theme.flags, Theme::Major) || has_bit(theme.flags, Theme::Quest);
}

std::vector<TomeFile> list_stories(const GameFiles& files, const World& world,
                                   std::string_view own_library) {
    std::vector<TomeFile> stories;
    for (const std::string& name : find_files(files, world, ".tom", "Maps", own_library)) {
        auto tome = is_outdated(name) ? nullptr : open_file<Tome>(name, files.read(name));
        if (!tome) {
            continue;
        }
        correct_mistakes(*tome);
        bool has_start = false;
        for (const auto& area : tome->areas) {
            const std::string file = files.find(folder_of(name), area->file_name);
            area->plot = open_file<Plot>(file, files.read(file));
            if (!area->plot) {
                area->plot = std::make_shared<Plot>();
            }
            correct_mistakes(*area->plot, tome->name);
            const auto& maps = area->plot->maps;
            has_start = has_start || std::any_of(maps.begin(), maps.end(), [](const auto& map) {
                            return find_start(*map) != nullptr;
                        });
        }
        if (has_start) {
            stories.push_back(
                {std::string(folder_of(name)), std::string(name_of(name)), std::move(tome)});
        }
    }
    return stories;
}

TomeWish usual_wish(const Tome& story) {
    const int party = story.party_size;
    const int level = story.party_average_level;
    return {.party = party <= 1   ? 0
                     : party <= 3 ? 1
                     : party <= 6 ? 2
                                  : 3,
            .level = level <= 3    ? 0
                     : level <= 6  ? 1
                     : level <= 10 ? 2
                                   : 3};
}

Materials list_materials(const GameFiles& files, const World& world, std::string_view own_library) {
    Materials materials;
    for (const std::string& name : find_files(files, world, ".rsm", "Maps", own_library)) {
        if (const auto map = open_file<Map>(name, files.read(name))) {
            correct_mistakes(*map);
            materials.maps.push_back({name, map});
        }
    }
    for (const std::string& name : find_files(files, world, ".rsr", "Themes", own_library)) {
        if (const auto theme = open_file<Theme>(name, files.read(name))) {
            materials.themes.push_back({name, theme});
        }
    }
    return materials;
}

std::shared_ptr<const Map> first_map_of(const Tome& story) {
    for (const auto& area : story.areas) {
        for (const auto& map : area->plot->maps) {
            if (find_start(*map)) {
                return map;
            }
        }
    }
    return nullptr;
}

std::shared_ptr<Tome> story_of(const Map& map) {
    const Exit start = find_start(map);
    if (!start) {
        return nullptr;
    }
    auto story = std::make_shared<Tome>();
    const auto area = story->areas.add();
    area->plot = std::make_shared<Plot>();
    const auto first = std::make_shared<Map>(draft_of(map).map);
    first->index = 1;
    first->entry_points.find(start->index)->area_index = 0;
    area->plot->maps.add_as_is(first);
    return story;
}

std::shared_ptr<Tome> make_tome(const GameFiles& files, const World& world, vb::Random& random,
                                const Tome& story, const TomeWish& wish) {
    return make_tome(list_materials(files, world), world, random, story, {.wish = wish}).tome;
}

MadeTome make_tome(const Materials& materials, const World& world, vb::Random& random,
                   const Tome& story, const TomePlan& plan) {
    const TomeWish& wish = plan.wish;
    const int space = choose_space(random, wish.size);
    std::vector<Part> parts = take_story(story);
    std::vector<Part> drafts =
        plan.maps ? take_drafts(*plan.maps) : choose_drafts(materials.maps, random, space);
    std::move(drafts.begin(), drafts.end(), std::back_inserter(parts));
    Part& first = *std::find_if(parts.begin(), parts.end(),
                                [](const Part& part) { return find_start(part.map) != nullptr; });
    first.wish = &plan.first;
    first.party = wish.party;
    first.level = wish.level;
    const auto count_of_story = static_cast<std::size_t>(parts.size() - drafts.size());
    for (std::size_t i = 0; i < parts.size(); ++i) {
        Map& map = parts[i].map;
        map.index = static_cast<int>(i) + 1;
        // The other maps of a story are as large as its author wanted. 2004:Random.bas:355
        if (is_made_up(map) && (i >= count_of_story || &parts[i] == &first)) {
            choose_size(random, map, space, parts[i].wish != nullptr ? *parts[i].wish : MapWish());
        }
    }
    Connection connection(random, parts, space);
    if (plan.maps) {
        connection.join_all();
    } else {
        connection.go_on(first);
    }

    MadeTome result;
    for (const Part& part : parts) {
        if (!part.is_used && plan.maps) {
            result.left_out.push_back(part.map.name);
        }
    }
    for (const auto& theme : add_themes(materials, random, parts, space, plan.story_themes)) {
        result.left_out.push_back(theme->name);
    }

    const auto tome = std::make_shared<Tome>();
    tome->name = story.name;
    tome->comments = story.comments;
    tome->triggers = story.triggers;
    tome->creatures = story.creatures;
    tome->journals = story.journals;
    tome->factoids = story.factoids;
    tome->area_index = 1;
    tome->map_index = first.map.index;
    tome->entry_index = find_start(first.map)->index;
    tome->party_size = is_community(world.folder) ? size_of_party(wish.party) : 9;
    tome->party_average_level = std::array{2, 5, 9, 12}[static_cast<std::size_t>(wish.level)];
    const auto area = tome->areas.add();
    area->plot = std::make_shared<Plot>();
    for (Part& part : parts) {
        if (part.is_used) {
            // The author of a tome sees it, the game only looks at the themes. Random.bas:505
            if (&part == &first || part.distance > 0) {
                part.map.style = (part.map.style & ~0xF) | part.party | part.level * 4;
            }
            finish(random, world.rules, part.map);
            area->plot->maps.add_as_is(std::make_shared<Map>(std::move(part.map)));
        }
    }
    result.tome = tome;
    return result;
}

}  // namespace ors::core
