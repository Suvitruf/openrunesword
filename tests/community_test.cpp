// Worlds and tomes of an installed 2.6.x beside those of the release of 2004.
#include <doctest/doctest.h>

#include <algorithm>
#include <memory>
#include <optional>
#include <set>
#include <string>
#include <utility>
#include <vector>

#include "core/game/character.h"
#include "core/game/dialog.h"
#include "core/game/gathering.h"
#include "core/game/roster.h"
#include "core/game/saves.h"
#include "core/game/tomes.h"
#include "core/game/travel.h"
#include "core/model/file_format.h"
#include "core/world.h"
#include "session.h"
#include "small_world.h"

using namespace ors::core;
using namespace ors::tests;

namespace {

using Names = std::vector<std::string>;

GameFiles files_named(const Names& names) {
    return {names, [](const std::string& name) { return std::optional(name); }};
}

/// The small world and a release of 2004 that has a kingdom and a tome.
Contents both_releases() {
    Contents contents = small_world();
    contents.merge(small_tome("Tomes/The Hunt", "The Hunt"));
    contents["Roster/rune.ini"] =
        "[World]\nName=Eternia\nKingdoms=1\nTome=rune.tom\n"
        "[Kingdom1]\nName=Fields\nTemplate=Farmer\nPictureFiles=farmer.bmp|0|0\nNameSet=1";
    Tome people;
    const CreaturePtr farmer = people.creatures.add();
    farmer->name = "Farmer";
    farmer->hp = farmer->hp_max = 20;
    contents["Roster/rune.tom"] = to_bytes(people);
    contents["Data/Graphics/Creatures/farmer.bmp"] = bmp(96, 96, "\x90\x90\x90");
    return contents;
}

const World& world_named(const std::vector<World>& worlds, const std::string& name) {
    const auto found = std::find_if(worlds.begin(), worlds.end(),
                                    [&](const World& world) { return world.name == name; });
    REQUIRE(found != worlds.end());
    return *found;
}

Names files_of(const std::vector<Kingdom::Picture>& pictures) {
    Names names;
    for (const Kingdom::Picture& picture : pictures) {
        names.push_back(picture.file);
    }
    return names;
}

TomeFile tome_in(const GameFiles& files, const std::string& folder) {
    for (TomeFile& file : list_tomes(files)) {
        if (file.folder == folder) {
            return std::move(file);
        }
    }
    FAIL("There is no tome in " << folder);
    return {};
}

}  // namespace

TEST_CASE("folders of a world") {
    CHECK(is_community("Community/Tomes/Ore/The Hunt"));
    CHECK(is_community("community"));
    CHECK_FALSE(is_community("Tomes/Community"));
    CHECK_FALSE(is_community(""));
    CHECK(folder_of_world("Roster", "Tomes/The Hunt") == "Roster");
    CHECK(folder_of_world("Roster", "") == "Roster");
    CHECK(folder_of_world("Roster", "Community/Tomes/Ore/The Hunt") == "Community/Roster/Ore");
    CHECK(folder_of_world("World", "Community/Tomes/Ore") == "Community/World/Ore");
    CHECK(folder_of_world("Tomes", "Community/Roster/Ore") == "Community/Tomes/Ore");
}

TEST_CASE("a tome of 2.6.x looks for files in more folders") {
    const std::string tome = "Community/Tomes/Ore/The Hunt";
    const auto first = [&](Asset kind, Names names, const std::string& file) {
        const std::string found = find_asset(files_named(names), kind, tome, file);
        return std::find(names.begin(), names.end(), found) - names.begin();
    };
    // The names come in the order in which they should be taken.
    const auto check = [&](Asset kind, Names names, const std::string& file) {
        CAPTURE(file);
        while (!names.empty()) {
            CAPTURE(names.front());
            CHECK(first(kind, names, file) == 0);
            names.erase(names.begin());
        }
        CHECK(find_asset(files_named({"Community/x/" + file}), kind, tome, file).empty());
    };
    check(Asset::Creature,
          {tome + "/rat.bmp", tome + "/Creatures/rat.bmp", tome + "/Portraits/rat.bmp",
           "Community/Roster/Ore/rat.bmp", "Community/Roster/Ore/Creatures/rat.bmp",
           "Community/Data/Graphics/Creatures/rat.bmp", "Community/Data/Graphics/Portraits/rat.bmp",
           "Community/Data/Graphics/Items/rat.bmp", "Data/Graphics/Creatures/rat.bmp"},
          "rat.bmp");
    check(Asset::Item,
          {tome + "/axe.bmp", tome + "/items/axe.bmp", "Community/Roster/Ore/Items/axe.bmp",
           "Community/Data/Graphics/Items/axe.bmp", "Community/Data/Graphics/Creatures/axe.bmp",
           "Data/Graphics/Items/axe.bmp"},
          "axe.bmp");
    check(Asset::CutScene,
          {tome + "/sea.bmp", "Community/Data/Graphics/Cutscenes/sea.bmp",
           "Community/Data/Graphics/Creatures/sea.bmp"},
          "sea.bmp");
    check(Asset::Sound,
          {"Community/Data/Sounds/bell.wav", tome + "/bell.wav", "Data/Sounds/bell.wav"},
          "bell.wav");
    check(Asset::Music,
          {tome + "/song.mp3", tome + "/Combat/song.mp3", "Community/Data/Music/song.mp3",
           "Community/Data/Music/Adventure/song.mp3"},
          "song.mp3");
    check(
        Asset::Creature,
        {"Community/Data/Graphics/Items/big_rat.bmp", "Community/Data/Graphics/Items/big rat.bmp"},
        "big_rat.bmp");
    // A tome of 2004 sees nothing of all this.
    const GameFiles more =
        files_named({"Community/Data/Graphics/Items/axe.bmp", "Data/Graphics/Items/big axe.bmp"});
    CHECK(find_asset(more, Asset::Item, "Tomes/The Hunt", "axe.bmp").empty());
    CHECK(find_asset(more, Asset::Item, "Tomes/The Hunt", "big_axe.bmp").empty());
}

TEST_CASE("worlds of both releases") {
    const GameFiles files = ors::tests::files_of(both_releases());
    const std::vector<World> worlds = load_worlds(files);
    REQUIRE(worlds.size() == 2);
    CHECK(worlds[0].name == "Eternia");
    CHECK(worlds[0].folder == "Roster");
    CHECK(worlds[0].name_sets.empty());

    const World& ore = worlds[1];
    CHECK(ore.name == "Ore");
    CHECK(ore.folder == "Community/Roster/Ore");
    CHECK(ore.picture == "Community/Roster/Ore/map.bmp");
    CHECK(ore.rules.skill_points_per_level == 20);
    CHECK(ore.rules.hp_per_level == 7);
    REQUIRE(ore.kingdoms.size() == 2);  // nobody comes from the third one
    // Men and women have their own pictures, and one of the files is not there.
    CHECK(files_of(ore.kingdoms[0].pictures_for(true)) == Names{"miner.bmp", "digger.bmp"});
    CHECK(files_of(ore.kingdoms[0].pictures_for(false)) == Names{"woman.bmp"});
    CHECK(files_of(ore.kingdoms[1].pictures_for(true)) == Names{"miner.bmp"});
    CHECK(files_of(ore.kingdoms[1].pictures_for(false)) == Names{"miner.bmp"});
    REQUIRE(ore.name_sets.size() == 2);
    CHECK(ore.name_sets.at(1).titles == Names{"Boss", "Old", "Last"});
    CHECK(ore.name_sets.at(1).names == Names{"Bor", "Dug", "Gim", "Never"});
    CHECK(ore.name_sets.at(1).nicknames == Names{"the Deaf", "the Wide", "Last"});
    CHECK(ore.name_sets.at(2).titles.empty());
    CHECK(ore.name_sets.at(2).nicknames.empty());

    CHECK(find_world(worlds, "Tomes/The Hunt") == &worlds[0]);
    CHECK(find_world(worlds, "Community/Tomes/Ore/The Hunt") == &worlds[1]);
    CHECK(find_world(worlds, "Community/Tomes/Void/The Hunt") == nullptr);
}

TEST_CASE("names in 2.6.x come from the file of the world") {
    const std::vector<World> worlds = load_worlds(ors::tests::files_of(both_releases()));
    const World& ore = world_named(worlds, "Ore");
    vb::Random random(1);
    std::set<std::string> names;
    std::set<std::string> plain;
    for (int i = 0; i < 2000; ++i) {
        names.insert(make_name(random, ore, 1));
        plain.insert(make_name(random, ore, 2));
    }
    CHECK(
        names.contains("Bor"
                       " Dug"));
    CHECK(names.contains("Boss Gim"));
    CHECK(names.contains("Dug the Wide"));
    CHECK(names.contains("Old Bor the Deaf"));
    CHECK_FALSE(names.contains("Bor"));  // a name is never alone
    // The last one of every list is never taken.
    for (const std::string& name : names) {
        CHECK(name.find("Never") == std::string::npos);
        CHECK(name.find("Last") == std::string::npos);
    }
    CHECK(plain == std::set<std::string>{"Ann Ann", "Ann Bob", "Bob Ann", "Bob Bob"});
    CHECK(make_name(random, ore, 0).empty());
    CHECK_FALSE(make_name(random, ore, 9).empty());  // syllables
}

TEST_CASE("every world has its own tomes and characters") {
    const GameFiles files = ors::tests::files_of(both_releases());
    Names folders;
    for (const TomeFile& file : list_tomes(files)) {
        folders.push_back(file.folder);
    }
    std::sort(folders.begin(), folders.end());
    CHECK(folders ==
          Names{"Community/Tomes/Ore/Lost Mine", "Community/Tomes/Ore/The Hunt", "Tomes/The Hunt"});

    // Two parties are in tomes with the same name.
    FilesInMemory player;
    const auto play = [&](const std::string& folder) {
        auto session = std::make_unique<Session>(player, tome_in(files, folder), 1, files);
        const CreaturePtr nira = add_hero(session->game.tome, "Nira");
        nira->hp = nira->hp_max = folder.starts_with("Tomes") ? 10 : 20;
        REQUIRE(Roster(player, folder_of_world("Roster", folder)).save(*nira));
        run(start_tome(session->game));
        REQUIRE(session->game.state == Game::State::Playing);
        CHECK(session->game.position() == Point{2, 3});
        return session;
    };
    const auto old = play("Tomes/The Hunt");
    const auto ours = play("Community/Tomes/Ore/The Hunt");
    CHECK(Roster(player).find("Nira")->hp_max == 10);
    CHECK(Roster(player, "Community/Roster/Ore").find("Nira")->hp_max == 20);
    CHECK(find_copy(player, tome_in(files, "Tomes/The Hunt"))->creatures[0]->hp_max == 10);
    CHECK(find_copy(player, tome_in(files, "Community/Tomes/Ore/The Hunt"))->creatures[0]->hp_max ==
          20);

    // Both can be saved, and each of them comes back to its own world.
    REQUIRE(save_game(old->game, "Old", 1, ""));
    REQUIRE(save_game(ours->game, "Ours", 2, ""));
    reset_tome(player, tome_in(files, "Tomes/The Hunt"));
    CHECK_FALSE(find_copy(player, tome_in(files, "Tomes/The Hunt")));
    CHECK(find_copy(player, tome_in(files, "Community/Tomes/Ore/The Hunt")));
    CHECK_FALSE(Roster(player).find("Nira")->on_adventure());
    CHECK(Roster(player, "Community/Roster/Ore").find("Nira")->on_adventure());
    const std::vector<SavedGame> games = list_saved_games(player);
    REQUIRE(games.size() == 2);
    CHECK(games[0].name == "Ours");
    const auto loaded = load_game(player, games[0]);
    REQUIRE(loaded);
    CHECK(loaded->folder == "Community/Tomes/Ore/The Hunt");
    CHECK(loaded->tome->creatures[0]->hp_max == 20);

    // Without 2.6.x its games wait.
    CHECK(is_at_hand(files, *loaded));
    CHECK_FALSE(is_at_hand(files_of_2004(), *loaded));
    CHECK(is_at_hand(files_of_2004(), {.folder = "Tomes/1", .file = "TomeWizard1.tom"}));
}

TEST_CASE("a label cannot lead a saved game out of its folder") {
    const GameFiles files = ors::tests::files_of(both_releases());
    FilesInMemory player;
    Session session(player, tome_in(files, "Community/Tomes/Ore/The Hunt"), 1, files);
    add_hero(session.game.tome, "Nira")->hp = 5;
    run(start_tome(session.game));
    REQUIRE(save_game(session.game, "One", 1, ""));
    for (const std::string folder : {"Community/Tomes/../../..", "../x", "Community/..\\..\\x"}) {
        CAPTURE(folder);
        std::string label = "{\"tome_file\": \"The Hunt.tom\", \"tome_folder\": \"";
        for (const char sign : folder) {
            label += sign == '\\' ? "\\\\" : std::string(1, sign);
        }
        player.write("Saves/1/save.json", label + "\"}");
        REQUIRE(load_game(player, list_saved_games(player).front()));
        for (const std::string& name : player.list("")) {
            CHECK(name.find("..") != 0);
            CHECK(name.find("/..") == std::string::npos);
        }
    }
}

TEST_CASE("the author may have saved the tome in the middle of a game") {
    Contents contents = both_releases();
    const std::string name = "Community/Tomes/Ore/The Hunt/The Hunt.tom";
    const auto tome = from_bytes<Tome>(contents[name]).object;
    tome->set(Tome::OnAdventure, true);
    contents[name] = to_bytes(*tome);
    const TomeFile found = tome_in(ors::tests::files_of(contents), "Community/Tomes/Ore/The Hunt");
    CHECK_FALSE(found.tome->is(Tome::OnAdventure));
}

TEST_CASE("a tome of 2.6.x that does not say it is for one hero") {
    Contents contents = both_releases();
    for (const std::string folder : {"Tomes/The Hunt", "Community/Tomes/Ore/The Hunt"}) {
        std::string& bytes = contents[folder + "/The Hunt.tom"];
        const auto tome = from_bytes<Tome>(bytes).object;
        tome->party_size = 0;
        bytes = to_bytes(*tome);
    }
    const GameFiles files = ors::tests::files_of(contents);
    CHECK(places_in_party(*tome_in(files, "Tomes/The Hunt").tome) == 5);
    CHECK(places_in_party(*tome_in(files, "Community/Tomes/Ore/The Hunt").tome) == 1);
}

TEST_CASE("a tome of 2.6.x speaks before the party comes to its first map") {
    Contents contents = small_world();
    const std::string folder = "Community/Tomes/Ore/Lost Mine";
    std::string& bytes = contents[folder + "/Lost Mine1.rsa"];
    const auto plot = from_bytes<Plot>(bytes).object;
    Map& map = *plot->maps[0];
    const auto entrance = map.encounters.add();
    map.at(2, 3).encounter = entrance->index;
    add_sound(entrance->triggers, Event::PostEnterEncounter, "place");
    bytes = to_bytes(*plot);
    const GameFiles files = ors::tests::files_of(contents);

    FilesInMemory player;
    const std::string people = "Community/Roster/Ore";
    const auto open = [&](bool refuses) {
        auto session = std::make_unique<Session>(player, tome_in(files, folder), 1, files);
        Tome& tome = session->game.tome;
        REQUIRE(Roster(player, people).save(*add_hero(tome, "Nira")));
        const TriggerPtr script = add_sound(tome.triggers, Event::PostEnterTome, "tome");
        script->statements.push_back(statement(Op::DialogShow, {}, "DM|Welcome to the mine!"));
        if (refuses) {
            make_fail(*script);
        }
        return session;
    };

    // Nothing has happened if the tome does not let the party in.
    const auto closed = open(/*refuses=*/true);
    run(start_tome(closed->game));
    CHECK(closed->game.state == Game::State::LeftTome);
    CHECK_FALSE(Roster(player, people).find("Nira")->on_adventure());
    CHECK(player.list("Community/World").empty());
    CHECK(closed->host.sounds == Names{"tome"});

    const auto session = open(/*refuses=*/false);
    session->host.decide = [&](const Dialog&) {
        CHECK(session->game.map->is(Map::NoRunes));  // there is no map yet
        CHECK_FALSE(session->game.area);
        CHECK_FALSE(Roster(player, people).find("Nira")->on_adventure());
        return Answer{.button = Button::Done};
    };
    run(start_tome(session->game));
    CHECK(session->game.state == Game::State::Playing);
    CHECK(session->host.sounds == Names{"tome", "place"});
    CHECK(session->host.dialogs.size() == 1);
    CHECK_FALSE(session->game.map->is(Map::NoRunes));
    CHECK(session->game.tome.is(Tome::OnAdventure));
    CHECK(Roster(player, people).find("Nira")->on_adventure());

    // In 2004 the party was already there.
    const auto old = open(/*refuses=*/false);
    old->game.rules = {};
    run(start_tome(old->game));
    CHECK(old->host.sounds == Names{"place", "tome"});
}

TEST_CASE("a tome of 2.6.x begins anew when the party has left it") {
    const GameFiles files = ors::tests::files_of(both_releases());
    const std::string people = "Community/Roster/Ore";
    FilesInMemory player;
    const TomeFile file = tome_in(files, "Community/Tomes/Ore/The Hunt");
    Session session(player, tome_in(files, file.folder), 1, files);
    Game& game = session.game;
    for (const char* name : {"Nira", "Borak"}) {
        const CreaturePtr hero = add_hero(game.tome, name);
        hero->version = 261;  // files of this version know the deeds
        REQUIRE(Roster(player, people).save(*hero));
    }
    run(start_tome(game));
    REQUIRE(game.state == Game::State::Playing);
    game.map->name = "A changed map";
    REQUIRE(keep_copy(game));
    REQUIRE(save_game(game, "One", 1, ""));
    REQUIRE(find_copy(player, file));

    // Borak stays there for ever, only the player can call the hero of the roster back.
    game.tome.creatures.remove(game.tome.creatures[1]);
    run(go_to_map(game, {}));
    CHECK(game.state == Game::State::LeftTome);
    CHECK_FALSE(find_copy(player, file));
    CHECK(player.list("Community/World").empty());
    CHECK_FALSE(open_tome(player, file)->is(Tome::OnAdventure));
    const Roster roster(player, people);
    CHECK_FALSE(roster.find("Nira")->on_adventure());
    CHECK(roster.find("Nira")->record().tomes == 1);
    CHECK(roster.find("Borak")->on_adventure());

    // Saved games are still there.
    const auto loaded = load_game(player, list_saved_games(player).front());
    REQUIRE(loaded);
    CHECK(loaded->tome->is(Tome::OnAdventure));
}

TEST_CASE("ready characters of a world that nobody has thought about") {
    const GameFiles files = ors::tests::files_of(both_releases());
    const std::vector<World> worlds = load_worlds(files);
    FilesInMemory player;
    TomeFile file = tome_in(files, "Community/Tomes/Ore/Lost Mine");
    file.tome->party_size = 6;
    file.tome->party_average_level = 3;
    vb::Random random(1);
    add_ready_characters(*file.tome, *find_world(worlds, file.folder), {"Nobody"}, random);
    REQUIRE(file.tome->creatures.size() == 6);
    std::set<std::string> names;
    for (const CreaturePtr& creature : file.tome->creatures) {
        CAPTURE(creature->name);
        names.insert(creature->name);
        CHECK(creature->level == 3);
        CHECK(creature->hp_max == 30 + 2 * 7);
        CHECK(creature->hp == creature->hp_max);
        CHECK(creature->skill_points >= 0);
        CHECK(creature->skill_points < 15);  // the cheapest skill
        CHECK_FALSE(creature->triggers.empty());
        CHECK(creature->is(Creature::Male) == (creature->picture() != "woman.bmp"));
    }
    CHECK(names.size() == 6);
}

TEST_CASE("a party of every world of 2.6.x starts in its tomes" *
          doctest::skip(!has_community_data())) {
    const GameFiles& files = files_of_both();
    const std::vector<World> worlds = load_worlds(files);
    Names names;
    for (const World& world : worlds) {
        names.push_back(world.folder);
        CAPTURE(world.folder);
        for (const Kingdom& kingdom : world.kingdoms) {
            CAPTURE(kingdom.name);
            CHECK_FALSE(kingdom.pictures_for(true).empty());
            CHECK_FALSE(skills_of(kingdom).empty());
        }
    }
    CHECK(names == Names{"Roster", "Community/Roster/Colony Prime", "Community/Roster/Eternia",
                         "Community/Roster/Glorantha", "Community/Roster/Supers"});
    int tomes = 0;
    for (TomeFile& file : list_tomes(files)) {
        if (!is_community(file.folder)) {
            continue;
        }
        CAPTURE(file.folder);
        ++tomes;
        FilesInMemory player;
        Session session(player, std::move(file), 1, files);
        session.add_ready_party();
        run(start_tome(session.game));
        CHECK(session.game.state == Game::State::Playing);
        CHECK(session.game.map != nullptr);
        CHECK(session.game.map->contains(session.game.tome.map_x, session.game.tome.map_y));
    }
    CHECK(tomes == 7);
}
