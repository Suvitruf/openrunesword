#include "core/game/saves.h"

#include <doctest/doctest.h>

#include <algorithm>
#include <array>
#include <cstdint>
#include <memory>
#include <string>
#include <utility>
#include <vector>

#include "core/game/battle.h"
#include "core/game/battlefield.h"
#include "core/game/encounter.h"
#include "core/game/roster.h"
#include "core/game/state_file.h"
#include "core/game/travel.h"
#include "core/model/file_format.h"
#include "session.h"
#include "simple_fighter.h"

using namespace ors::core;
using namespace ors::tests;

namespace {

/// Everything that the player has in the game: the tome with the party, all areas and the rest.
std::vector<std::string> contents(const Game& game) {
    std::vector<std::string> result{state_to_json(game), to_bytes(game.tome)};
    for (const auto& area : game.tome.areas) {
        // An area that has not been opened again is still in its file.
        if (area->plot && area->index == game.tome.area_index) {
            result.push_back(to_bytes(*area->plot));
        }
    }
    return result;
}

void check_same(const Game& a, const Game& b) {
    const auto ours = contents(a);
    const auto theirs = contents(b);
    REQUIRE(ours.size() == theirs.size());
    CHECK(ours[0] == theirs[0]);
    for (std::size_t i = 1; i < ours.size(); ++i) {
        CAPTURE(i);
        CHECK_MESSAGE(ours[i] == theirs[i], "other bytes");
    }
}

/// What the player sees after "Save" and "Load".
std::unique_ptr<Session> save_and_load(const Game& game) {
    PlayerFiles& files = *game.player_files;
    REQUIRE(save_game(game, "Test", 1000, ""));
    const std::vector<SavedGame> games = list_saved_games(files);
    REQUIRE(!games.empty());
    auto file = load_game(files, games.front());
    REQUIRE(file);
    auto loaded = std::make_unique<Session>(files, std::move(*file));
    run(start_tome(loaded->game));
    CHECK(loaded->host.dialogs.empty());
    CHECK(loaded->host.sounds.empty());
    delete_saved_game(files, games.front());
    return loaded;
}

/// The encounters of the area where the party is, with somebody to fight.
std::vector<std::pair<std::shared_ptr<Map>, std::shared_ptr<Encounter>>> battles_in(
    const Area& area) {
    std::vector<std::pair<std::shared_ptr<Map>, std::shared_ptr<Encounter>>> result;
    for (const auto& map : area.plot->maps) {
        for (const auto& encounter : map->encounters) {
            const auto& creatures = encounter->creatures;
            if (encounter->is(Encounter::CanFight) &&
                std::any_of(creatures.begin(), creatures.end(),
                            [](const CreaturePtr& creature) { return creature->is_alive(); })) {
                result.emplace_back(map, encounter);
            }
        }
    }
    return result;
}

/// Puts the party on a cell of the encounter, as if it had walked there.
void appear_at(Game& game, const std::shared_ptr<Map>& map,
               const std::shared_ptr<Encounter>& encounter) {
    game.map = map;
    game.tome.map_index = map->index;
    game.encounter = encounter;
    for (int x = 0; x <= map->last_x(); ++x) {
        for (int y = 0; y <= map->last_y(); ++y) {
            if (map->at(x, y).encounter == encounter->index) {
                game.tome.map_x = x;
                game.tome.map_y = y;
            }
        }
    }
    game.walk = {.goal = game.position(), .path = {}, .next_goal = {}, .retreat = game.position()};
    for (const CreaturePtr& member : game.tome.creatures) {
        member->map_x = game.tome.map_x;
        member->map_y = game.tome.map_y;
    }
}

/// A tome in memory with one small area, and a party of one.
struct SmallTome {
    FilesInMemory files;
    TestHost host;
    Game game{files_of_2004(), host, 1};

    SmallTome() {
        game.player_files = &files;
        game.tome.name = "Camp";
        game.tome.area_index = 1;
        game.tome.map_index = 1;
        game.tome_folder = "Tomes/Camp";
        game.tome_file = "Camp.tom";
        game.tome.set(Tome::OnAdventure, true);
        game.area = game.tome.areas.add();
        game.area->file_name = "Camp1.rsa";
        game.area->plot = std::make_shared<Plot>();
        game.map = game.area->plot->maps.add();
        game.map->resize(5, 5);
        const int grass = game.map->tiles.add()->index;
        for (int x = 0; x <= 5; ++x) {
            for (int y = 0; y <= 5; ++y) {
                game.map->at(x, y).bottom = grass;
            }
        }
        game.active = add_hero(game.tome, "Nira");
    }

    std::vector<std::string> names() const {
        std::vector<std::string> result;
        for (const SavedGame& saved : list_saved_games(files)) {
            result.push_back(saved.name);
        }
        return result;
    }
    /// The state file of the copy.
    std::string state() const { return files.read("World/Camp/Camp/state.json").value_or(""); }
};

}  // namespace

TEST_CASE("a loaded game is the same as the one that was saved") {
    FilesInMemory files;
    Session session(files, original_tome("The Ninth Mirror"));
    session.add_ready_party();
    Game& game = session.game;
    run(start_tome(game));
    REQUIRE(game.state == Game::State::Playing);
    session.walk_to({game.tome.map_x, game.tome.map_y - 6});
    REQUIRE(game.position() != Point{4, 62});

    // Things that the original did not keep.
    game.step_points = 7;
    game.globals.offer = 120;
    game.globals.integers = {0, -5, 40000};
    game.globals.texts[1] = "Привет, \"друг\"\n";
    game.globals.ticks = 777;
    game.real_time.minutes = 12;
    game.rest = {.turns_awake = 31, .is_disturbed = true};
    game.walk.last_exit = Point{4, 63};
    REQUIRE(game.walk.has_moved);
    const CreaturePtr member = game.tome.creatures[2];
    member->strength_bonus = -3;
    member->runes[0] = 4;
    member->runes[1] = 1;
    member->rune_top = 2;
    member->rune_limit = 6;
    game.active = member;

    const auto loaded = save_and_load(game);
    CHECK(loaded->game.position() == game.position());
    CHECK(loaded->game.active->name == member->name);
    CHECK(loaded->game.active->strength_bonus == -3);
    CHECK(loaded->game.globals.texts[1] == "Привет, \"друг\"\n");
    CHECK(loaded->game.globals.integers[2] == 40000);
    CHECK(loaded->game.real_time.minutes == 12);
    CHECK(loaded->game.rest.turns_awake == 31);
    CHECK(loaded->game.rest.is_disturbed);
    CHECK(loaded->game.walk.last_exit == Point{4, 63});
    CHECK(loaded->game.walk.has_moved);
    check_same(game, loaded->game);

    // Both go on with the same dice.
    loaded->game.random = game.random;
    for (Session* one : {&session, loaded.get()}) {
        one->walk_to({one->game.tome.map_x, one->game.tome.map_y - 8});
    }
    check_same(game, loaded->game);
}

TEST_CASE("a map that was made up in one game stays in its copy") {
    FilesInMemory files;
    Session session(files, original_tome("The Hunt"));
    session.add_ready_party();
    Game& game = session.game;
    run(start_tome(game));
    run(go_to_map(game, {.area = 1, .map = 4, .entry = 1}));
    REQUIRE(game.map->name == "Den of Disease");
    const auto loaded = save_and_load(game);
    CHECK(loaded->game.position() == game.position());
    check_same(game, loaded->game);
}

TEST_CASE("a battle goes on after loading as if nothing had happened") {
    int fights = 0;
    int longer = 0;
    for (const char* name : {"The Hunt", "The Ninth Mirror"}) {
        FilesInMemory files;
        Session session(files, original_tome(name));
        session.add_ready_party();
        Game& game = session.game;
        run(start_tome(game));
        const std::string party = to_bytes(game.tome);
        for (const auto& [map, encounter] : battles_in(*game.area)) {
            if (fights % 20 == 19) {
                break;  // enough
            }
            CAPTURE(map->name);
            CAPTURE(encounter->name);
            game.tome.creatures = from_bytes<Tome>(party).object->creatures;
            game.active = game.tome.creatures[0];
            game.battle.reset();
            game.state = Game::State::Playing;
            game.random = vb::Random(static_cast<std::uint32_t>(fights));
            appear_at(game, map, encounter);
            run(start_battle(game));
            for (int i = 0; i < 3 + fights % 7 && is_fighting(game); ++i) {
                go_and_strike(game);
            }
            ++fights;
            if (!is_fighting(game)) {
                continue;
            }
            ++longer;
            const auto loaded = save_and_load(game);
            REQUIRE(loaded->game.in_combat());
            check_same(game, loaded->game);

            loaded->game.random = game.random;
            CHECK(fight(loaded->game) == fight(game));
            CHECK(loaded->game.state == game.state);
            CHECK(loaded->game.random.state() == game.random.state());
            check_same(game, loaded->game);
        }
        ++fights;
    }
    MESSAGE("battles: " << fights << ", saved in the middle: " << longer);
    CHECK(longer > 10);
}

TEST_CASE("a party that has fled from a battle goes away after loading too") {
    SmallTome tome;
    Game& game = tome.game;
    go_to_cell(game, {4, 4});
    game.walk.retreat = {2, 2};
    game.walk.exit_waits = true;
    REQUIRE(game.walk.moving);
    const auto loaded = save_and_load(game);
    CHECK(loaded->game.walk.moving);
    CHECK(loaded->game.walk.goal == Point{4, 4});
    CHECK(loaded->game.walk.path == game.walk.path);
    CHECK(loaded->game.walk.retreat == Point{2, 2});
    CHECK(loaded->game.walk.exit_waits);
}

TEST_CASE("the list of saved games") {
    SmallTome tome;
    CHECK(tome.names().empty());
    CHECK(new_saved_number(tome.files) == 1);

    REQUIRE(save_game(tome.game, "First", 100, "a picture"));
    tome.game.globals.offer = 7;
    REQUIRE(save_game(tome.game, "Второе", 300, ""));
    REQUIRE(save_game(tome.game, "Third", 200, ""));
    REQUIRE(save_game(tome.game, "Fourth", 200, ""));
    // The newest one is the first, whatever the clock says.
    CHECK(tome.names() == std::vector<std::string>{"Fourth", "Third", "Второе", "First"});
    CHECK(tome.files.list("Saves/1") == std::vector<std::string>{"Camp.tom", "Camp1.rsa",
                                                                 "picture.png", "save.json",
                                                                 "state.json"});

    const SavedGame first = list_saved_games(tome.files).back();
    CHECK(first.number == 1);
    CHECK(first.time == 100);
    CHECK(first.tome == "Camp");
    CHECK(first.tome_folder == "Tomes/Camp");
    CHECK(first.tome_file == "Camp.tom");
    CHECK(picture_of(tome.files, first) == "a picture");
    CHECK(tome.files.read("Saves/1/state.json") != tome.files.read("Saves/2/state.json"));

    // The new one takes the place of the old one, but it is written before the old one goes.
    REQUIRE(save_game(tome.game, "Better", 400, "", &first));
    CHECK(tome.names() == std::vector<std::string>{"Better", "Fourth", "Third", "Второе"});
    CHECK(tome.files.list("Saves/1").empty());
    CHECK(new_saved_number(tome.files) == 6);

    delete_saved_game(tome.files, list_saved_games(tome.files)[3]);
    CHECK(tome.names() == std::vector<std::string>{"Better", "Fourth", "Third"});
    CHECK(tome.files.list("Saves/2").empty());
    CHECK(tome.files.list("Saves/3").size() == 5);
}

TEST_CASE("the old saved game stays if the new one cannot be written") {
    /// A disk with little room.
    struct FullDisk : FilesInMemory {
        int writes = 1000;
        bool write(std::string_view name, std::string_view bytes) override {
            return --writes >= 0 && FilesInMemory::write(name, bytes);
        }
    };
    SmallTome tome;
    FullDisk disk;
    tome.game.player_files = &disk;
    REQUIRE(save_game(tome.game, "First", 100, ""));
    const SavedGame first = list_saved_games(disk).front();
    const auto before = disk.list("Saves");
    for (int writes = 0; writes < 8; ++writes) {
        CAPTURE(writes);
        disk.writes = writes;
        CHECK_FALSE(save_game(tome.game, "Second", 200, "", &first));
        CHECK(disk.list("Saves") == before);
    }
    disk.writes = 8;
    CHECK(save_game(tome.game, "Second", 200, "", &first));
    REQUIRE(list_saved_games(disk).size() == 1);
    CHECK(list_saved_games(disk).front().name == "Second");
}

TEST_CASE("the next party finds the tome as it was left") {
    FilesInMemory files;
    const TomeFile original = original_tome("The Hunt");
    CHECK_FALSE(find_copy(files, original));
    Creature nira;
    nira.name = "Nira";
    nira.set(Creature::DmControlled, false);
    Roster(files).save(nira);
    {
        Session session(files, {original.folder, original.file, open_tome(files, original)});
        Game& game = session.game;
        game.tome.creatures.append(std::make_shared<Creature>(*Roster(files).find("Nira")));
        run(start_tome(game));
        REQUIRE(game.state == Game::State::Playing);
        CHECK(Roster(files).find("Nira")->on_adventure());
        game.map->name = "A changed map";
        game.tome.journals.add()->text = "Somebody was here";
        REQUIRE(keep_copy(game));

        // The program could end here: the party waits in its tome.
        const auto copy = open_tome(files, original);
        CHECK(copy->is(Tome::OnAdventure));
        CHECK(copy->creatures.size() == game.tome.creatures.size());

        run(go_to_map(game, {}));
        REQUIRE(game.state == Game::State::LeftTome);
    }
    CHECK_FALSE(Roster(files).find("Nira")->on_adventure());
    const auto tome = open_tome(files, original);
    CHECK_FALSE(tome->is(Tome::OnAdventure));
    CHECK(tome->creatures.empty());
    REQUIRE(!tome->journals.empty());
    CHECK(tome->journals[tome->journals.size() - 1]->text == "Somebody was here");
    {
        Session session(files, {original.folder, original.file, tome});
        add_hero(session.game.tome, "Argos");
        run(start_tome(session.game));
        CHECK(session.game.map->name == "A changed map");
    }

    reset_tome(files, original);
    CHECK(files.list("World").empty());
    CHECK(to_bytes(*open_tome(files, original)) == to_bytes(*original.tome));
}

TEST_CASE("the program goes on with the tome that was interrupted") {
    FilesInMemory files;
    CHECK_FALSE(return_to_place(files));
    const TomeFile original = original_tome("The Land Beyond");
    Session session(files, {original.folder, original.file, open_tome(files, original)});
    Game& game = session.game;
    session.add_ready_party();
    run(start_tome(game));
    REQUIRE(game.state == Game::State::Playing);

    // The party has been in the other area too, but not since the tome was opened.
    REQUIRE(game.tome.areas.size() == 2);
    const int other = 3 - game.tome.area_index;
    open_area(game, other)->plot->maps[0]->name = "A changed map";
    REQUIRE(keep_copy(game));
    game.tome.areas.find(other)->plot = nullptr;

    REQUIRE(remember_place(game));
    game.map->name = "Here";
    game.tome.map_x += 1;
    REQUIRE(remember_place(game));
    CHECK(files.list("Interrupted").size() == 4);  // only the last one
    const Point last = game.position();
    game.tome.map_x += 1;

    SUBCASE("the next program finds everything") {
        auto file = return_to_place(files);
        CHECK(files.list("Interrupted").empty());
        CHECK_FALSE(return_to_place(files));
        REQUIRE(file);
        CHECK(file->folder == original.folder);
        CHECK(file->file == original.file);
        Session next(files, std::move(*file));
        run(start_tome(next.game));
        CHECK(next.host.dialogs.empty());
        CHECK(next.game.position() == last);
        CHECK(next.game.map->name == "Here");
        CHECK(open_area(next.game, other)->plot->maps[0]->name == "A changed map");
        CHECK(next.game.tome.creatures.size() == game.tome.creatures.size());
        check_same(next.game, save_and_load(next.game)->game);
    }
    SUBCASE("the tome was over before the program") {
        forget_place(files);
        CHECK_FALSE(return_to_place(files));
        CHECK(find_copy(files, original));
    }
    SUBCASE("something interrupts the writing") {
        files.write("Interrupted/7/" + original.file, "half of a file");
        CHECK(return_to_place(files));
    }
    SUBCASE("the files are damaged") {
        for (const char* label : {"", "[]", "{\"tome_file\": 5}", "{\"tome_file\": \"../x\"}"}) {
            files.write("Interrupted/7/save.json", label);
            CHECK_FALSE(return_to_place(files));
            CHECK(files.list("Interrupted").empty());
        }
        CHECK(find_copy(files, original));
    }
}

TEST_CASE("characters are free when their tome begins anew") {
    FilesInMemory files;
    const TomeFile original = original_tome("The Hunt");
    Creature nira;
    nira.name = "Nira";
    nira.set(Creature::DmControlled, false);
    Roster(files).save(nira);
    const auto enter = [&] {
        const auto tome = open_tome(files, original);
        CHECK(tome->creatures.empty());
        Session session(files, {original.folder, original.file, tome});
        session.game.tome.creatures.append(std::make_shared<Creature>(*Roster(files).find("Nira")));
        run(start_tome(session.game));
        CHECK(Roster(files).find("Nira")->on_adventure());
        return session.game.tome.creatures.size();
    };

    SUBCASE("the player wants it") {
        enter();
        reset_tome(files, original);
        CHECK_FALSE(Roster(files).find("Nira")->on_adventure());
        CHECK(enter() == 1);
    }
    SUBCASE("the program was closed in the very beginning") {
        // The copy has been written before the first scene, the tome does not count as begun.
        enter();
        CHECK(open_tome(files, original)->creatures.empty());
        CHECK_FALSE(Roster(files).find("Nira")->on_adventure());
        CHECK(enter() == 1);
    }
    SUBCASE("another party comes back with a saved game") {
        SmallTome tome;
        Roster(tome.files).save(nira);
        Creature argos = nira;
        argos.name = "Argos";
        Roster(tome.files).save(argos);
        REQUIRE(save_game(tome.game, "With Nira", 1, ""));
        // Nira has left the tome since then, and now Argos is there.
        tome.game.tome.creatures[0]->name = "Argos";
        REQUIRE(keep_copy(tome.game));
        {
            Roster roster(tome.files);
            send_out(roster, tome.game.tome);
        }
        REQUIRE(Roster(tome.files).find("Argos")->on_adventure());

        auto file = load_game(tome.files, list_saved_games(tome.files).front());
        REQUIRE(file);
        Session session(tome.files, std::move(*file));
        run(start_tome(session.game));
        CHECK_FALSE(Roster(tome.files).find("Argos")->on_adventure());
        CHECK(Roster(tome.files).find("Nira")->on_adventure());
    }
}

TEST_CASE("a damaged saved game does no harm") {
    SmallTome tome;
    tome.game.globals.offer = 5;
    REQUIRE(save_game(tome.game, "Good", 100, ""));
    REQUIRE(save_game(tome.game, "Bad", 200, ""));

    SUBCASE("without its label it is not in the list") {
        tome.files.write("Saves/2/save.json", "{\"name\": ");
        tome.files.write("Saves/readme.txt", "");
        tome.files.write("Saves/x/save.json", "{}");
        tome.files.write("Saves/3/more/save.json", "{}");
        CHECK(tome.names() == std::vector<std::string>{"Good"});
        CHECK(new_saved_number(tome.files) == 4);
    }
    SUBCASE("without a tome it is not loaded, and the current one stays") {
        tome.files.write("Saves/2/Camp.tom", "nothing useful");
        const std::string before = tome.state();
        CHECK_FALSE(load_game(tome.files, list_saved_games(tome.files).front()));
        CHECK(tome.state() == before);
        CHECK(find_copy(tome.files, {.folder = "Tomes/Camp", .file = "Camp.tom"}));
    }
    SUBCASE("a bad state gives the usual values") {
        const auto load = [&](const std::string& state) {
            tome.files.write("Saves/2/state.json", state);
            auto file = load_game(tome.files, list_saved_games(tome.files).front());
            REQUIRE(file);
            auto session = std::make_unique<Session>(tome.files, std::move(*file));
            run(start_tome(session->game));
            CHECK(session->game.state == Game::State::Playing);
            CHECK(session->game.active->name == "Nira");
            CHECK(session->game.position() == Point{0, 0});
            return session;
        };
        for (const char* state :
             {"", "null", "[1, 2]", "{\"scripts\": 5, \"creatures\": {\"a\": 1}, \"goal\": 7}",
              "{\"active\": 99, \"creatures\": [5, 6, 7], \"battle\": []}",
              "{\"battle\": {\"order\": [4, 0, -7], \"turn\": 3}}"}) {
            CAPTURE(state);
            const auto session = load(state);
            CHECK(session->game.globals.offer == 0);
            CHECK_FALSE(session->game.in_combat());
        }
        const auto session = load(
            "{\"creatures\": [{\"column\": 1000, \"row\": -1, \"rune_top\": 99, "
            "\"runes\": [1, 99, -4]}], \"goal\": [900, -900], \"scripts\": {\"texts\": [1, "
            "\"b\"], \"offer\": 1e30, \"ticks\": 99999999999}}");
        const Creature& nira = *session->game.active;
        CHECK(Field::contains(cell_of(nira)));
        CHECK(nira.rune_top == 6);
        CHECK(nira.runes == std::array<int, 6>{1, 20, 0, 0, 0, 0});
        CHECK(session->game.walk.goal == Point{5, 0});
        CHECK(session->game.globals.offer == 0);
        CHECK(session->game.globals.ticks == INT32_MAX);
        CHECK(session->game.globals.texts[1] == "b");
    }
}

TEST_CASE("names from the data do not lead outside of the folder") {
    SmallTome tome;
    tome.game.area->file_name = "..\\..\\evil.rsa";
    REQUIRE(save_game(tome.game, "One", 1, ""));
    for (const std::string& name : tome.files.list("World")) {
        CHECK(name.starts_with("Camp/Camp/"));
        CHECK(std::count(name.begin(), name.end(), '/') == 2);
        CHECK(name.find('\\') == std::string::npos);
    }
    tome.files.write("Saves/1/save.json", "{\"tome_file\": \"../../../evil.tom\"}");
    REQUIRE(list_saved_games(tome.files).size() == 1);
    CHECK(list_saved_games(tome.files).front().tome_file.find('/') == std::string::npos);
}
