// Tomes that the player makes: a village, and dungeons that are different every time.
#include "core/game/tome_wizard.h"

#include <doctest/doctest.h>

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <iterator>
#include <map>
#include <memory>
#include <set>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include "core/game/saves.h"
#include "core/game/travel.h"
#include "core/model/file_format.h"
#include "core/player_files.h"
#include "map_walk.h"
#include "session.h"
#include "small_world.h"

using namespace ors::core;
using namespace ors::tests;

namespace {

const World& world_of_2004() {
    static const World world = world_in("Roster");
    return world;
}

/// The only one in the library of 2004
const Tome& story() {
    static const std::vector<TomeFile> stories = list_stories(files_of_2004(), world_of_2004());
    REQUIRE(stories.size() == 1);
    return *stories[0].tome;
}

std::shared_ptr<Tome> make(std::uint32_t seed, const TomeWish& wish) {
    vb::Random random(seed);
    return make_tome(files_of_2004(), world_of_2004(), random, story(), wish);
}

const Collection<Map>& maps_of(const Tome& tome) {
    REQUIRE(tome.areas.size() == 1);
    REQUIRE(tome.areas[0]->plot);
    return tome.areas[0]->plot->maps;
}

/// The entry where the party appears behind this exit
std::shared_ptr<EntryPoint> behind(const Collection<Map>& maps, const EntryPoint& exit) {
    const auto map = maps.find(exit.map_index);
    return map ? map->entry_points.find(exit.entry_index) : nullptr;
}

/// Exits and rooms of the map where the party cannot come to from the first exit. A house may have
/// a counter with a merchant behind it, so one cell of a room is enough.
std::ptrdiff_t count_lost_places(const Map& map) {
    REQUIRE(!map.entry_points.empty());
    const auto cell_of = [](const auto& exit) { return Point{exit->map_x, exit->map_y}; };
    const std::set<Point> seen = walk(map, {cell_of(map.entry_points[0])});
    std::set<int> rooms;
    for (const Point cell : seen) {
        rooms.insert(map.at(cell.x, cell.y).encounter);
    }
    return std::count_if(map.entry_points.begin(), map.entry_points.end(),
                         [&](const auto& exit) { return !seen.contains(cell_of(exit)); }) +
           std::count_if(map.encounters.begin(), map.encounters.end(),
                         [&](const auto& room) { return !rooms.contains(room->index); });
}

/// Maps that the party can come to from this one
std::set<int> maps_around(const Collection<Map>& maps, int first) {
    std::set<int> seen{first};
    std::vector<int> edge{first};
    while (!edge.empty()) {
        const auto map = maps.find(edge.back());
        edge.pop_back();
        for (const auto& exit : map->entry_points) {
            if (exit->area_index > 0 && seen.insert(exit->map_index).second) {
                edge.push_back(exit->map_index);
            }
        }
    }
    return seen;
}

/// The encounters of every theme with this flag, by the name of the theme
std::map<std::string, std::set<std::string>> places_of_themes(int flags) {
    std::map<std::string, std::set<std::string>> places;
    for (const auto& path : files_with(".rsr")) {
        const auto theme = from_bytes<Theme>(read_file(path)).object;
        REQUIRE(theme);
        if (has_bit(theme->flags, flags)) {
            for (const auto& encounter : theme->encounters) {
                places[theme->name].insert(encounter->name);
            }
        }
    }
    return places;
}

/// The small world and its library
const GameFiles& files_of_ore() {
    static const GameFiles files = [] {
        Contents contents = small_world();
        contents.merge(small_library());
        return ors::tests::files_of(contents);
    }();
    return files;
}

const Materials& materials_of_2004() {
    static const Materials materials = list_materials(files_of_2004(), world_of_2004());
    return materials;
}

std::shared_ptr<const Map> draft(std::string_view name) {
    for (const auto& map : materials_of_2004().maps) {
        if (map.object->name == name) {
            return map.object;
        }
    }
    FAIL("no such map");
    return nullptr;
}

std::shared_ptr<const Theme> theme_of_2004(std::string_view name) {
    for (const auto& theme : materials_of_2004().themes) {
        if (theme.object->name == name) {
            return theme.object;
        }
    }
    FAIL("no such theme");
    return nullptr;
}

MadeTome make_by(std::uint32_t seed, const TomePlan& plan, const Tome& beginning = story()) {
    vb::Random random(seed);
    return make_tome(materials_of_2004(), world_of_2004(), random, beginning, plan);
}

/// Maps with this name in the new tome
std::vector<std::shared_ptr<Map>> maps_named(const Tome& tome, std::string_view name) {
    std::vector<std::shared_ptr<Map>> found;
    for (const auto& map : maps_of(tome)) {
        if (map->name == name) {
            found.push_back(map);
        }
    }
    return found;
}

/// Whether the party can come to all maps, and there to all rooms
void check_ways(const Tome& tome) {
    const Collection<Map>& maps = maps_of(tome);
    CHECK(maps_around(maps, tome.map_index).size() == maps.size());
    for (const auto& map : maps) {
        CAPTURE(map->name);
        CHECK(count_lost_places(*map) == 0);
    }
}

struct Totals {
    int cells = 0;
    int enemies = 0;
    int points = 0;  // how strong all enemies are together
};

Totals count(const TomeWish& wish) {
    Totals totals;
    for (std::uint32_t seed = 1; seed <= 10; ++seed) {
        const auto tome = make(seed, wish);
        for (const auto& map : maps_of(*tome)) {
            totals.cells += (map->last_x() + 1) * (map->last_y() + 1);
            for (const auto& encounter : map->encounters) {
                for (const auto& creature : encounter->creatures) {
                    ++totals.enemies;
                    totals.points += creature->encounter_points();
                }
            }
        }
    }
    return totals;
}

}  // namespace

TEST_CASE("The party can visit every place of a new tome") {
    for (int size = 0; size < 4; ++size) {
        CAPTURE(size);
        std::set<std::size_t> numbers_of_maps;
        for (std::uint32_t seed = 1; seed <= 10; ++seed) {
            CAPTURE(seed);
            const auto tome = make(seed, {.size = size});
            const Collection<Map>& maps = maps_of(*tome);
            numbers_of_maps.insert(maps.size());
            CHECK(maps_around(maps, tome->map_index).size() == maps.size());
            for (const auto& map : maps) {
                CAPTURE(map->name);
                CHECK(count_lost_places(*map) == 0);  // the third cave of the village, too
                CHECK_FALSE(has_bit(map->generate, Map::UponEntry));
                for (const auto& exit : map->entry_points) {
                    CAPTURE(exit->name);
                    if (exit->area_index == 0) {
                        CHECK(map->index == tome->map_index);
                        CHECK(exit->index == tome->entry_index);
                        continue;
                    }
                    REQUIRE(exit->area_index == 1);
                    const auto entry = behind(maps, *exit);
                    REQUIRE(entry);
                    CHECK(behind(maps, *entry) == exit);
                }
            }
        }
        CHECK(*numbers_of_maps.begin() > 5);  // the village and its four houses
        CHECK(numbers_of_maps.size() > 1);
    }
}

TEST_CASE("every house in the village has its own door") {
    const std::map<std::string, std::string> houses{
        {"Herbert the Merchant", "Herbert the Merchant"},
        {"Johan the Merchant", "Johan the Merchant"},
        {"Benard the Smith", "Bernard the Smith"},
        {"Chance Temple", "Chance Temple"}};
    const auto tome = make(1, {});
    const Collection<Map>& maps = maps_of(*tome);
    std::set<std::string> seen;
    for (const auto& exit : maps.find(tome->map_index)->entry_points) {
        const auto house = houses.find(exit->name);
        if (house != houses.end()) {
            CHECK(maps.find(exit->map_index)->name == house->second);
            seen.insert(exit->name);
        }
    }
    CHECK(seen.size() == houses.size());
}

TEST_CASE("no part of a quest is missing") {
    auto quests = places_of_themes(Theme::Quest);
    const auto great = places_of_themes(Theme::Major);
    quests.insert(great.begin(), great.end());
    REQUIRE(quests.size() == 3);
    std::map<std::string, int> how_often;
    for (int size = 0; size < 4; ++size) {
        CAPTURE(size);
        for (std::uint32_t seed = 1; seed <= 10; ++seed) {
            CAPTURE(seed);
            std::set<std::string> there;
            const auto tome = make(seed, {.size = size});
            for (const auto& map : maps_of(*tome)) {
                for (const auto& encounter : map->encounters) {
                    there.insert(encounter->name);
                }
            }
            for (const auto& [quest, places] : quests) {
                CAPTURE(quest);
                const auto found =
                    std::count_if(places.begin(), places.end(),
                                  [&](const std::string& place) { return there.contains(place); });
                CHECK((found == 0 || found == std::ssize(places)));
                how_often[quest] += found > 0 ? 1 : 0;
            }
        }
    }
    CHECK(how_often.size() == 3);
    CHECK(std::all_of(how_often.begin(), how_often.end(),
                      [](const auto& quest) { return quest.second > 0; }));
}

TEST_CASE("The marks change the tome") {
    const Totals usual = count({.party = 1, .level = 0, .size = 0});
    CHECK(count({.party = 1, .level = 0, .size = 3}).cells > usual.cells * 2);
    CHECK(count({.party = 3, .level = 0, .size = 0}).enemies > usual.enemies);
    const Totals hard = count({.party = 1, .level = 3, .size = 0});
    CHECK(hard.points > usual.points * 2);
    CHECK(make(1, {.level = 0})->party_average_level == 2);
    CHECK(make(1, {.level = 3})->party_average_level == 12);

    const TomeWish wish = usual_wish(story());
    CHECK(wish.party == 2);
    CHECK(wish.level == 0);
}

TEST_CASE("The same dice make the same tome") {
    const auto bytes = [](std::uint32_t seed) {
        const auto tome = make(seed, {});
        return to_bytes(*tome->areas[0]->plot);
    };
    CHECK(bytes(1) == bytes(1));
    CHECK(bytes(1) != bytes(2));
}

TEST_CASE("The player keeps new tomes until they are deleted") {
    FilesInMemory files;
    const auto tome = make(1, {});
    const auto first = keep_own_tome(files, "Roster", *tome, /*time=*/1'800'000'000);
    const auto second = keep_own_tome(files, "Roster", *make(2, {}), /*time=*/1'800'000'000);
    REQUIRE(first);
    REQUIRE(second);
    CHECK(first->created == 1'800'000'000);
    CHECK(second->created == 1'800'000'001);
    CHECK(first->file != second->file);
    CHECK(tome->areas[0]->plot);  // the new tome itself has not changed

    auto tomes = list_own_tomes(files, "Roster");
    REQUIRE(tomes.size() == 2);
    CHECK(tomes[0].folder == first->folder);
    CHECK(tomes[0].file == first->file);
    CHECK(tomes[0].created == first->created);
    CHECK(tomes[0].tome->name == story().name);
    CHECK(tomes[1].file == second->file);

    Creature nira;
    nira.name = "Nira";
    nira.set(Creature::DmControlled, false);
    Roster(files).save(nira);
    Session session(files, std::move(tomes[0]));
    session.game.tome.creatures.append(std::make_shared<Creature>(nira));
    run(start_tome(session.game));
    REQUIRE(session.game.state == Game::State::Playing);
    CHECK(session.game.map->name == "Calm Village");
    CHECK(find_copy(files, *first));
    CHECK(Roster(files).find("Nira")->on_adventure());
    // What happens in the game changes only the copy.
    const auto plot = files.read(first->folder + "/" + first->tome->areas[0]->file_name);
    REQUIRE(plot);
    CHECK(*plot == to_bytes(*tome->areas[0]->plot));

    delete_own_tome(files, *first);
    CHECK_FALSE(find_copy(files, *first));
    CHECK_FALSE(Roster(files).find("Nira")->on_adventure());
    tomes = list_own_tomes(files, "Roster");
    REQUIRE(tomes.size() == 1);
    CHECK(tomes[0].file == second->file);
}

TEST_CASE("A new tome that cannot be written leaves nothing behind") {
    struct FullDisk : FilesInMemory {
        bool write(std::string_view name, std::string_view bytes) override {
            return !name.ends_with(".tom") && FilesInMemory::write(name, bytes);
        }
    };
    FullDisk files;
    CHECK_FALSE(keep_own_tome(files, "Roster", *make(1, {.size = 0}), /*time=*/1));
    CHECK(files.list("Tomes").empty());
}

// ------------------------------------------------------------- What an author can choose

TEST_CASE("All maps that the author has chosen are in the new tome") {
    const auto caverns = draft("Regular Caverns I");
    const auto dungeon = draft("Regular Dungeon I");
    const auto pass = draft("Narrow Pass");
    for (std::uint32_t seed = 1; seed <= 10; ++seed) {
        CAPTURE(seed);
        const MadeTome made = make_by(
            seed, TomePlan{.maps = std::vector<WantedMap>{{caverns, {.size = 0, .rooms = 0}},
                                                          {dungeon, {.size = 1, .rooms = 2}},
                                                          {dungeon, {.size = 1, .rooms = 2}},
                                                          {pass},
                                                          {pass}}});
        CHECK(made.left_out.empty());
        const Tome& tome = *made.tome;
        CHECK(maps_of(tome).size() == 5 + 5);  // the village and its four houses
        CHECK(maps_named(tome, "Narrow Pass").size() == 2);
        const auto small = maps_named(tome, "Regular Caverns I");
        REQUIRE(small.size() == 1);
        CHECK(small[0]->default_width >= 16);
        CHECK(small[0]->encounters.size() >= 5);
        CHECK(small[0]->encounters.size() <= 9);
        const auto large = maps_named(tome, "Regular Dungeon I");
        REQUIRE(large.size() == 2);
        for (const auto& map : large) {
            CHECK(map->default_width >= 32);
            CHECK(map->last_x() >= 28);  // the generator changes it by a tenth
            CHECK(map->encounters.size() >= 16);
            CHECK(map->encounters.size() <= 31);
        }
        check_ways(tome);
    }
}

TEST_CASE("Without maps there is only the story") {
    const MadeTome made = make_by(1, TomePlan{.maps = std::vector<WantedMap>{}});
    CHECK(made.left_out.empty());
    CHECK(maps_of(*made.tome).size() == 5);
    for (const auto& map : maps_of(*made.tome)) {
        for (const auto& exit : map->entry_points) {
            CHECK(exit->area_index >= 0);  // the caves are closed
        }
    }
}

TEST_CASE("Maps with many exits come first, and those without a way are named") {
    const auto dungeon = [](std::string name, int exits) {
        auto map = std::make_shared<Map>(*draft("Narrow Pass"));
        map->name = std::move(name);
        while (std::ssize(map->entry_points) > exits) {
            map->entry_points.remove(map->entry_points[map->entry_points.size() - 1]);
        }
        return map;
    };
    const auto town = std::make_shared<Map>(*draft("Narrow Pass"));
    town->name = "Town";
    town->set_kind(Map::Kind::Town);
    // Three caves of the village are not enough for so many dead ends.
    constexpr int dead_ends = 4;
    TomePlan plan{.maps = std::vector<WantedMap>{{town}}};
    for (int i = 0; i < dead_ends; ++i) {
        plan.maps->push_back({dungeon("Dead End", 1)});
    }
    plan.maps->push_back({dungeon("Crossing", 5)});
    for (std::uint32_t seed = 1; seed <= 10; ++seed) {
        CAPTURE(seed);
        const MadeTome made = make_by(seed, plan);
        CHECK(made.left_out == std::vector<std::string>{"Town"});
        CHECK(maps_named(*made.tome, "Dead End").size() == dead_ends);
        CHECK(maps_named(*made.tome, "Crossing").size() == 1);
    }
}

TEST_CASE("The author chooses who lives on a map") {
    const auto dungeon = draft("Regular Dungeon I");
    const TomePlan plan{
        .wish = {.party = 3, .level = 2},
        .maps = std::vector<WantedMap>{
            {dungeon, {.themes = {theme_of_2004("Undead Fill"), theme_of_2004("Dune Slaughter")}}},
            {dungeon}}};
    const MadeTome made = make_by(1, plan);
    const auto maps = maps_named(*made.tome, "Regular Dungeon I");
    REQUIRE(maps.size() == 2);
    const auto common = [](const Map& map) {
        std::vector<std::string> names;
        for (const auto& theme : map.themes) {
            if (theme->coverage > 1) {  // others are parts of stories
                names.push_back(theme->name);
                CHECK((theme->style & 3) == 3);
                CHECK((theme->style & 0xC) / 4 >= 2);
            }
        }
        return names;
    };
    std::vector<std::vector<std::string>> themes{common(*maps[0]), common(*maps[1])};
    std::ranges::sort(themes, {}, &std::vector<std::string>::size);
    CHECK(themes[0].size() == 1);  // by chance
    CHECK(themes[1] == std::vector<std::string>{"Undead Fill", "Dune Slaughter"});
}

TEST_CASE("The author chooses the stories that are scattered over the tome") {
    const auto wands = theme_of_2004("Wonder Wands");
    CHECK(is_story_theme(*wands));
    CHECK_FALSE(is_story_theme(*theme_of_2004("Dune Slaughter")));
    TomePlan plan{
        .maps = std::vector<WantedMap>{{draft("Regular Dungeon I")}, {draft("Regular Caverns I")}},
        .story_themes = {{wands}}};
    const auto stories = [](const Tome& tome) {
        std::multiset<std::string> names;
        for (const auto& map : maps_of(tome)) {
            for (const auto& encounter : map->encounters) {
                names.insert(encounter->name);
            }
        }
        return names;
    };
    const MadeTome made = make_by(1, plan);
    CHECK(made.left_out.empty());
    for (const auto& encounter : wands->encounters) {
        CAPTURE(encounter->name);
        CHECK(stories(*made.tome).contains(encounter->name));
    }

    // They need maps that wait for the generator.
    const auto finished = std::make_shared<Map>(*draft("Narrow Pass"));
    CHECK(is_made_up(*finished));  // it is painted, but nobody lives there yet
    finished->set(Map::UponEntry, false);
    plan.maps = std::vector<WantedMap>{{finished}};
    CHECK(make_by(1, plan).left_out == std::vector<std::string>{"Wonder Wands"});
}

TEST_CASE("A new tome can begin with one map of the library") {
    const auto dungeon = draft("Regular Dungeon I");
    CHECK(is_made_up(*dungeon));
    CHECK(needs_theme(*dungeon));
    const auto beginning = story_of(*dungeon);
    REQUIRE(beginning);
    for (std::uint32_t seed = 1; seed <= 5; ++seed) {
        CAPTURE(seed);
        const MadeTome made =
            make_by(seed,
                    {.first = {.size = 0, .themes = {theme_of_2004("Undead Fill")}},
                     .maps = std::vector<WantedMap>{{draft("Regular Caverns I")}}},
                    *beginning);
        const Tome& tome = *made.tome;
        REQUIRE(maps_of(tome).size() == 2);
        check_ways(tome);
        const auto first = maps_of(tome).find(tome.map_index);
        REQUIRE(first);
        CHECK(first->name == "Regular Dungeon I");
        CHECK(first->last_x() < 40);
        CHECK(first->themes[0]->name == "Undead Fill");
        const auto start = first->entry_points.find(tome.entry_index);
        REQUIRE(start);
        CHECK(start->area_index == 0);
        CHECK(first->entry_points.size() == 2);  // the other stairs are gone
    }

    Map closed = *dungeon;
    for (const auto& exit : closed.entry_points) {
        exit->area_index = 1;
    }
    CHECK_FALSE(story_of(closed));
}

TEST_CASE("The library of an author adds stories, maps and themes") {
    Contents contents;
    Map map = *draft("Narrow Pass");
    map.name = "Own Pass";
    contents["Own/Library/Maps/Pass.rsm"] = to_bytes(map);
    Theme theme;
    theme.name = "Own Bats";
    contents["Own/Library/Bats.rsr"] = to_bytes(theme);
    contents["Own/Library/broken.rsr"] = "?";
    const GameFiles own = files_of(contents);
    const Materials found = list_materials(own, world_of_2004(), "Own/Library");
    REQUIRE(found.maps.size() == 1);
    CHECK(found.maps[0].object->name == "Own Pass");
    CHECK(found.maps[0].file == "Own/Library/Maps/Pass.rsm");
    REQUIRE(found.themes.size() == 1);
    CHECK(found.themes[0].object->name == "Own Bats");
    CHECK(list_materials(own, world_of_2004()).maps.empty());
}

// --------------------------------------------------------------------------------- Worlds of 2.6.x

TEST_CASE("Every world of 2.6.x has its own library") {
    const GameFiles& files = files_of_ore();
    const World ore = load_worlds(files).at(0);
    const std::vector<TomeFile> stories = list_stories(files, ore);
    REQUIRE(stories.size() == 1);
    CHECK(stories[0].tome->name == "Camp");

    std::set<std::string> maps;
    std::set<std::string> themes;
    for (std::uint32_t seed = 1; seed <= 20; ++seed) {
        vb::Random random(seed);
        const auto tome = make_tome(files, ore, random, *stories[0].tome, {});
        for (const auto& map : maps_of(*tome)) {
            CHECK(count_lost_places(*map) == 0);
            maps.insert(map->name);
            for (const auto& theme : map->themes) {
                themes.insert(theme->name);
            }
        }
    }
    CHECK(maps == std::set<std::string>{"Camp", "Cave", "Mine"});
    CHECK(themes == std::set<std::string>{"Bats", "Rats"});
}

TEST_CASE("monsters of a new tome are made for the party that the player wants") {
    const GameFiles& files = files_of_ore();
    const World ore = load_worlds(files).at(0);
    const auto story_of_ore = list_stories(files, ore).at(0).tome;
    for (const auto& [mark, places] : {std::pair{0, 1}, {1, 3}, {2, 6}, {3, 9}}) {
        CAPTURE(mark);
        vb::Random random(1);
        const auto tome = make_tome(files, ore, random, *story_of_ore, {.party = mark});
        CHECK(tome->party_size == places);
        CHECK(make(1, {.party = mark})->party_size == 9);  // in 2004 everybody could come
        const Collection<Map>& maps = maps_of(*tome);
        REQUIRE(maps.size() == 3);
        for (const auto& map : maps) {
            for (const auto& theme : map->themes) {
                CHECK((theme->style & 3) == mark);
            }
        }
    }
}

TEST_CASE("monsters that wander in the story wander in the new tome too") {
    const GameFiles& files = files_of_ore();
    const World ore = load_worlds(files).at(0);
    const auto story_of_ore = list_stories(files, ore).at(0).tome;
    Map& camp = *maps_of(*story_of_ore)[0];
    camp.wander_interval = 2;
    camp.wander_hazard = 30;
    camp.wandering_creatures.add()->name = "Wolf";
    vb::Random random(1);
    const auto tome = make_tome(files, ore, random, *story_of_ore, {});
    const auto map = maps_of(*tome).find(tome->map_index);
    REQUIRE(map);
    CHECK(map->wander_interval == 2);
    CHECK(map->wander_hazard == 30);
    REQUIRE(map->wandering_creatures.size() == 1);
    CHECK(map->wandering_creatures[0]->name == "Wolf");
}

TEST_CASE("A new tome belongs to its world") {
    const GameFiles& files = files_of_ore();
    const World ore = load_worlds(files).at(0);
    FilesInMemory player;
    vb::Random random(1);
    const auto tome = make_tome(files, ore, random, *list_stories(files, ore).at(0).tome, {});
    const auto kept = keep_own_tome(player, ore.folder, *tome, /*time=*/7);
    REQUIRE(kept);
    CHECK(kept->folder == "Community/Tomes/Ore/7");
    CHECK(list_own_tomes(player, "Roster").empty());
    CHECK(list_own_tomes(player, "Community/Roster/Void").empty());
    std::vector<TomeFile> tomes = list_own_tomes(player, ore.folder);
    REQUIRE(tomes.size() == 1);
    CHECK(tomes[0].created == 7);
    CHECK(is_at_hand(files, tomes[0]));
    CHECK_FALSE(is_at_hand(files_of_2004(), tomes[0]));  // without 2.6.x there are no pictures

    Session session(player, std::move(tomes[0]), 1, files);
    CHECK(session.game.rules.hp_per_level == 7);
    session.add_ready_party();
    run(start_tome(session.game));
    REQUIRE(session.game.state == Game::State::Playing);
    CHECK(session.game.map->name == "Camp");
    REQUIRE(save_game(session.game, "One", 1, ""));
    const auto loaded = load_game(player, list_saved_games(player).at(0));
    REQUIRE(loaded);
    CHECK(loaded->folder == kept->folder);
    delete_own_tome(player, *kept);
    CHECK(list_own_tomes(player, ore.folder).empty());
}

TEST_CASE("the store in The Wild has a door, and a path leads to all caves" *
          doctest::skip(!has_community_data())) {
    const World eternia = world_in("Community/Roster/Eternia");
    const auto stories = list_stories(files_of_both(), eternia);
    const auto wild = std::find_if(stories.begin(), stories.end(), [](const TomeFile& file) {
        return file.tome->name == "The Wild";
    });
    REQUIRE(wild != stories.end());
    const auto map = maps_of(*wild->tome).find(wild->tome->map_index);
    std::set<Point> doors;
    for (const auto& exit : map->entry_points) {
        doors.insert({exit->map_x, exit->map_y});
    }
    CHECK(doors.size() == map->entry_points.size());
    CHECK(count_lost_places(*map) == 0);
}

TEST_CASE("Every exit of a new tome of 2.6.2 can be used" * doctest::skip(!has_community_data())) {
    const GameFiles& files = files_of_both();
    std::map<std::string, std::set<std::string>> stories;
    for (const World& world : load_worlds(files)) {
        for (const TomeFile& story : list_stories(files, world)) {
            CAPTURE(story.tome->name);
            stories[world.name].insert(story.tome->name);
            for (const int size : {0, 1, 2, 3}) {
                CAPTURE(size);
                for (std::uint32_t seed = 1; seed <= 5; ++seed) {
                    CAPTURE(seed);
                    vb::Random random(seed);
                    const auto tome = make_tome(files, world, random, *story.tome, {.size = size});
                    const Collection<Map>& maps = maps_of(*tome);
                    const std::set<int> around = maps_around(maps, tome->map_index);
                    for (const auto& map : maps) {
                        CAPTURE(map->name);
                        // The author of the station has forgotten a map that nothing leads to.
                        CHECK(around.contains(map->index) == (map->name != "Map3"));
                        std::vector<Point> exits;
                        for (const auto& exit : map->entry_points) {
                            exits.push_back({exit->map_x, exit->map_y});
                        }
                        const std::set<Point> seen = walk(*map, {exits.at(0)});
                        CHECK(std::all_of(exits.begin(), exits.end(),
                                          [&](Point exit) { return seen.contains(exit); }));
                    }
                }
            }
        }
    }
    CHECK(stories ==
          std::map<std::string, std::set<std::string>>{{"Colony Prime", {"Space Adventures"}},
                                                       {"Eternia", {"Calm Village", "The Wild"}},
                                                       {"Supers", {"Phulish Town"}}});
}
