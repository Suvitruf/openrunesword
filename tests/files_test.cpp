#include "core/files.h"

#include <doctest/doctest.h>

#include <cstdint>
#include <filesystem>
#include <map>
#include <optional>
#include <set>
#include <utility>

#include "core/game/tome_wizard.h"
#include "core/ini.h"
#include "core/model/file_format.h"
#include "core/model/layout.h"
#include "core/world.h"
#include "data_files.h"

using namespace ors::core;

namespace {

GameFiles small_disk() {
    const std::vector<std::string> names{"Data",
                                         "Data/Sounds",
                                         "Data/Sounds/Bell.WAV",
                                         "Data/Graphics/Items/Sword.bmp",
                                         "Data/Graphics/Items/Axe.BMP",
                                         "Tomes/The Hunt",
                                         "Tomes/The Hunt/hunt.tom",
                                         "Tomes/The Hunt/sword.bmp",
                                         "Tomes/The Hunt/bell.wav",
                                         "Tomes/readme.txt"};
    return {names, [](const std::string& name) { return std::optional("bytes of " + name); }};
}

/// Goes through an object with everything inside it and collects names of other files.
class References {
public:
    struct Names {
        std::set<std::string> found;
        std::set<std::string> missing;
        int uses = 0;
        int missing_uses = 0;
    };

    References(const GameFiles& files, std::string folder)
        : files_(files), folder_(std::move(folder)) {}

    template <class T>
    void visit(const T& object) {
        collect(object);
        Layout<T>::describe(*this, object);
    }

    // What layouts call. Only lists matter here.
    void u8(const char*, int) {}
    void i16(const char*, int) {}
    void i32(const char*, int) {}
    void text(const char*, const std::string&) {}
    void u8_list(const char*, const auto&) {}
    void i16_list(const char*, const auto&) {}
    void fixed_list(const char*, const auto&) {}
    void object(const char*, const auto&) {}
    void cells(const char*, const Map&, int, int) {}
    template <class T>
    void many(const char*, const std::vector<T>& objects) {
        for (const T& object : objects) {
            visit(object);
        }
    }
    template <class T>
    void many(const char*, const Collection<T>& objects) {
        for (const auto& object : objects) {
            visit(*object);
        }
    }

    static inline std::map<Asset, Names> names;

private:
    void collect(const auto&) {}
    void collect(const Item& item) { use(Asset::Item, item.picture); }
    void collect(const Map& map) { use(Asset::Tiles, map.picture); }
    void collect(const Encounter& encounter) {
        use(Asset::Wallpaper, part_of(encounter.wallpaper, 1));
    }
    void collect(const Creature& creature) {
        use(Asset::Creature, creature.picture());
        use(Asset::Creature, creature.portrait());
        for (const std::string& sound :
             {creature.move_sound, creature.die_sound, creature.attack_sound, creature.hit_sound}) {
            use(Asset::Sound, sound);
        }
    }
    void collect(const Statement& statement) {
        switch (statement.op()) {
            case Op::PlaySound: use(Asset::Sound, statement.text); break;
            case Op::PlayMusic: use(Asset::Music, statement.text); break;
            case Op::PlaySFX: use(Asset::Effect, statement.text); break;
            case Op::PlayVideo: use(Asset::Video, statement.text); break;
            case Op::CutScene: use(Asset::CutScene, part_of(statement.text, 2)); break;
            default: break;
        }
    }

    void use(Asset kind, std::string_view name) {
        if (trim(name).empty()) {
            return;
        }
        Names& seen = names[kind];
        ++seen.uses;
        if (find_asset(files_, kind, folder_, name).empty()) {
            ++seen.missing_uses;
            seen.missing.insert(folder_ + ": " + std::string(name));
        } else {
            seen.found.insert(std::string(name));
        }
    }

    const GameFiles& files_;
    std::string folder_;
};

template <class T>
void collect_references(const GameFiles& files, const std::string& extension) {
    for (const auto& path : ors::tests::files_with(extension)) {
        const auto name = std::filesystem::relative(path, ors::tests::original_data());
        const auto loaded = from_bytes<T>(ors::tests::read_file(path));
        REQUIRE(loaded.object);
        References(files, name.parent_path().generic_string()).visit(*loaded.object);
    }
}

/// Tomes and areas in this folder and in the folders inside.
void collect_references_of_tomes(const GameFiles& files, const std::string& folder) {
    for (const std::string& name : files.files_in(folder)) {
        const std::string file = folder + "/" + name;
        const std::string extension = to_lower(name.substr(name.rfind('.') + 1));
        if (extension == "tom") {
            const auto loaded = from_bytes<Tome>(*files.read(file));
            REQUIRE_MESSAGE(loaded.object, file << ": " << loaded.error);
            References(files, folder).visit(*loaded.object);
        } else if (extension == "rsa") {
            const auto loaded = from_bytes<Plot>(*files.read(file));
            REQUIRE_MESSAGE(loaded.object, file << ": " << loaded.error);
            References(files, folder).visit(*loaded.object);
        }
    }
    for (const std::string& name : files.folders_in(folder)) {
        collect_references_of_tomes(files, folder + "/" + name);
    }
}

}  // namespace

TEST_CASE("Files are found without letter case") {
    const GameFiles files = small_disk();
    CHECK(files.find("DATA\\sounds/bell.wav") == "Data/Sounds/Bell.WAV");
    CHECK(files.find("data/sounds", "bell.WAV") == "Data/Sounds/Bell.WAV");
    CHECK(files.find("data/bell.wav") == "");
    CHECK(files.find("data/sounds", "") == "");
    CHECK(files.find("data") == "");
    CHECK(files.read("DATA/SOUNDS/BELL.WAV") == "bytes of Data/Sounds/Bell.WAV");
    CHECK(files.read("nothing") == std::nullopt);
}

TEST_CASE("Folders list their files and folders in alphabetical order") {
    const GameFiles files = small_disk();
    using Names = std::vector<std::string>;
    CHECK(files.files_in("data/graphics/ITEMS") == Names{"Axe.BMP", "Sword.bmp"});
    CHECK(files.folders_in("tomes/") == Names{"The Hunt"});
    CHECK(files.files_in("Tomes") == Names{"readme.txt"});
    CHECK(files.folders_in("") == Names{"Data", "Tomes"});
    CHECK(files.files_in("Data").empty());
    CHECK(files.files_in("nowhere").empty());
}

TEST_CASE("Files of the player stand beside those of the game") {
    GameFiles files = small_disk();
    ors::core::FilesInMemory own;
    own.write("Tomes/Mine/Mine.tom", "a tome");
    own.write("Tomes/THE HUNT/Sword.bmp", "a better sword");
    own.write("Community/Tomes/Eternia/Mine/Mine.tom", "a tome for 2.6");
    own.write("Saves/1/save.json", "{}");
    add_own_tomes(files, own);

    CHECK(files.read("tomes/mine/mine.tom") == "a tome");
    CHECK(files.read("Tomes/The Hunt/sword.bmp") == "a better sword");  // instead of the old one
    CHECK(files.files_in("Tomes/The Hunt").size() ==
          small_disk().files_in("Tomes/The Hunt").size());
    CHECK(files.read("Data/Sounds/Bell.WAV") == "bytes of Data/Sounds/Bell.WAV");
    CHECK(files.find("Saves/1/save.json").empty());
    CHECK(list_shelves(files) == std::vector<std::string>{"Tomes", "Community/Tomes/Eternia"});
    CHECK(list_tome_files(files, "Tomes") ==
          std::vector<std::string>{"Tomes/Mine/Mine.tom", "Tomes/The Hunt/hunt.tom"});
    CHECK(list_tome_files(files, "Community/Tomes/Eternia") ==
          std::vector<std::string>{"Community/Tomes/Eternia/Mine/Mine.tom"});
}

TEST_CASE("A tome of 2.6.x belongs to a world") {
    CHECK(folder_of_world("Roster", "Tomes/The Hunt") == "Roster");
    CHECK(folder_of_world("Roster", "Community/Tomes/Eternia/The Hunt") ==
          "Community/Roster/Eternia");
    CHECK(folder_of_world("Tomes", "community/Tomes/Eternia") == "Community/Tomes/Eternia");
    // In the library too, but not every folder there is a world.
    CHECK(folder_of_world("Tomes", "Community/Library/Worlds/Eternia/The Wild") ==
          "Community/Tomes/Eternia");
    CHECK(folder_of_world("Tomes", "Community/Library/Triggers/Blinking") == "Community/Tomes/");
    CHECK(folder_of_world("Tomes", "Library/Calm Village") == "Tomes");
}

TEST_CASE("Pictures are taken from the tome first, sounds from the common folder") {
    const GameFiles files = small_disk();
    const std::string tome = "Tomes/The Hunt";
    CHECK(find_asset(files, Asset::Item, tome, "SWORD.bmp") == "Tomes/The Hunt/sword.bmp");
    CHECK(find_asset(files, Asset::Item, "Tomes/Other", "sword.bmp") ==
          "Data/Graphics/Items/Sword.bmp");
    CHECK(find_asset(files, Asset::Sound, tome, "bell") == "Data/Sounds/Bell.WAV");
    CHECK(find_asset(files, Asset::Sound, tome, "gong") == "");
    CHECK(find_asset(files, Asset::Item, tome, "") == "");
}

TEST_CASE("A film and a melody in a new format take the place of the old one") {
    using Names = std::vector<std::string>;
    CHECK(names_of_asset(Asset::Video, " Chest.AVI ") == Names{"Chest.mpg", "Chest.AVI"});
    CHECK(names_of_asset(Asset::Video, "chest.MPG") == Names{"chest.MPG"});
    CHECK(names_of_asset(Asset::Music, "spring.mid") ==
          Names{"spring.mp3", "spring.ogg", "spring.wav", "spring.mid"});
    CHECK(names_of_asset(Asset::Sound, "growl") == Names{"growl.wav"});
    CHECK(names_of_asset(Asset::Item, "sword") == Names{"sword"});
    CHECK(names_of_asset(Asset::Video, " ").empty());

    const GameFiles files(
        {"Data/Video/chest.mpg", "Data/Music/war.mid", "Tomes/Mine/chest.avi",
         "Tomes/Mine/moon.avi", "Tomes/Mine/Moon.mpg", "Tomes/Mine/sun.avi", "Tomes/Mine/War.ogg",
         "Tomes/Mine/peace.mid", "Community/Tomes/Eternia/Hers/two_words.mid",
         "Community/Data/Music/Combat/two words.mp3"},
        {});
    const std::string tome = "Tomes/Mine";
    CHECK(find_asset(files, Asset::Video, tome, "chest.avi") == "Data/Video/chest.mpg");
    CHECK(find_asset(files, Asset::Video, tome, "moon.avi") == "Tomes/Mine/Moon.mpg");
    CHECK(find_asset(files, Asset::Video, tome, "sun.avi") == "Tomes/Mine/sun.avi");
    CHECK(find_asset(files, Asset::Video, tome, "stars.avi").empty());
    CHECK(find_asset(files, Asset::Music, tome, "war.mid") == "Tomes/Mine/War.ogg");
    CHECK(find_asset(files, Asset::Music, tome, "peace.mid") == "Tomes/Mine/peace.mid");
    // The films of the port are there for the tomes of 2.6.x too.
    const std::string hers = "Community/Tomes/Eternia/Hers";
    CHECK(find_asset(files, Asset::Video, hers, "chest.avi") == "Data/Video/chest.mpg");
    CHECK(find_asset(files, Asset::Music, hers, "two_words.mid") == hers + "/two_words.mid");

    CHECK(is_readable(Asset::Video, "Moon.MPG"));
    CHECK_FALSE(is_readable(Asset::Video, "moon.avi"));
    CHECK_FALSE(is_readable(Asset::Music, "peace.mid"));
    CHECK(list_assets(files, Asset::Video, tome) == Names{"Moon.mpg", "chest.mpg"});
    CHECK(list_assets(files, Asset::Music, tome) == Names{"War.ogg"});
}

TEST_CASE("The author of a tome chooses from its own files and from the common ones") {
    const GameFiles files = small_disk();
    using Names = std::vector<std::string>;
    CHECK(list_assets(files, Asset::Item, "Tomes/The Hunt") == Names{"sword.bmp", "Axe.BMP"});
    CHECK(list_assets(files, Asset::Item, "Tomes/Other") == Names{"Axe.BMP", "Sword.bmp"});
    // The common one is heard, but its name is the same.
    CHECK(list_assets(files, Asset::Sound, "Tomes/The Hunt") == Names{"Bell.WAV"});
    CHECK(list_assets(files, Asset::Video, "Tomes/The Hunt").empty());

    const GameFiles all = ors::tests::original_files();
    int count = 0;
    for (const Asset kind : {Asset::Creature, Asset::Item, Asset::Tiles, Asset::Wallpaper,
                             Asset::Effect, Asset::CutScene, Asset::Sound, Asset::Music}) {
        for (const std::string& name : list_assets(all, kind, "Tomes/The Hunt")) {
            CAPTURE(name);
            CHECK(name_of(find_asset(all, kind, "Tomes/The Hunt", name)) == name);
            ++count;
        }
    }
    CHECK(count > 500);
}

TEST_CASE("Every file that the data of 2004 refer to is found") {
    const GameFiles files = ors::tests::original_files();
    collect_references<Tome>(files, ".tom");
    collect_references<Plot>(files, ".rsa");
    collect_references<Map>(files, ".rsm");
    collect_references<Theme>(files, ".rsr");
    collect_references<Creature>(files, ".rsc");
    collect_references<Item>(files, ".rsi");
    collect_references<Trigger>(files, ".rst");

    // CrossCut removed the music from the open release. The folder TheLandBeyond is a second copy
    // of The Land Beyond without pictures of its cut scenes.
    for (const auto& [kind, names] : References::names) {
        for (const std::string& missing : names.missing) {
            CAPTURE(missing);
            const std::string file = missing.substr(missing.rfind(": ") + 2);
            CHECK((kind == Asset::Music || missing.starts_with("Tomes/TheLandBeyond: ") ||
                   (kind == Asset::Sound && ors::tests::is_left_out(file))));
        }
    }
    CHECK(References::names[Asset::Music].missing_uses == 3);
    CHECK(References::names[Asset::CutScene].missing.size() == 7);
    CHECK(References::names[Asset::Item].uses == 3273);
    CHECK(References::names[Asset::Creature].uses > 1000);
    CHECK(References::names[Asset::Sound].uses > 2000);
    CHECK(References::names[Asset::Wallpaper].uses == 100);
}

TEST_CASE("Files that the tomes of 2.6.x refer to are found" *
          doctest::skip(!ors::tests::has_community_data())) {
    References::names.clear();
    collect_references_of_tomes(ors::tests::files_of_both(), "Community/Tomes");
    for (const auto& [kind, names] : References::names) {
        for (const std::string& missing : names.missing) {
            CAPTURE(missing);
            CHECK(names.missing.empty());
        }
    }
    CHECK(References::names[Asset::Creature].uses == 1254);
    CHECK(References::names[Asset::Item].uses == 2851);
    CHECK(References::names[Asset::CutScene].uses == 26);
}

TEST_CASE("Files that a new tome of 2.6.2 refers to are found" *
          doctest::skip(!ors::tests::has_community_data())) {
    References::names.clear();
    const GameFiles files = ors::tests::files_of_both();
    for (const World& world : load_worlds(files)) {
        for (const TomeFile& story : list_stories(files, world)) {
            for (std::uint32_t seed = 1; seed <= 5; ++seed) {
                vb::Random random(seed);
                const auto tome = make_tome(files, world, random, *story.tome, {.size = 3});
                // The player keeps it somewhere else, and there is nothing but the tome.
                References references(files, folder_of_world("Tomes", world.folder) + "/1");
                references.visit(*tome);
                references.visit(*tome->areas[0]->plot);
            }
        }
    }
    // Nobody has drawn the enchantress.
    for (const auto& [kind, names] : References::names) {
        CAPTURE(static_cast<int>(kind));
        CHECK(names.uses > 50);
        CHECK(names.missing == (kind == Asset::Creature
                                    ? std::set<std::string>{"Community/Tomes/Supers/1: "
                                                            "MageFemStaff_t1.bmp"}
                                    : std::set<std::string>{}));
    }
    CHECK(References::names.size() == 7);
}

TEST_CASE("Settings are read like Windows does it") {
    const Ini ini(
        "[World]\r\nName = Eternia \r\n;Name=Other\r\nkingdoms=12x\r\n[Empty]\r\nName=\r\n"
        "[world]\nNAME=Second\nLast=1");
    CHECK(ini.get("world", "name") == "Eternia");
    CHECK(ini.get("World", "Last") == "1");
    CHECK(ini.get("Empty", "Name", "x") == "");
    CHECK(ini.get("Empty", "Other", "x") == "x");
    CHECK(ini.get_int("World", "Kingdoms", 5) == 12);
    CHECK(ini.get_int("World", "Name", 5) == 0);
    CHECK(ini.get_int("World", "Nothing", 5) == 5);
    CHECK(leading_number(" -7,1") == -7);
}

TEST_CASE("The world Eternia") {
    const GameFiles files = ors::tests::original_files();
    const std::vector<World> worlds = load_worlds(files);
    REQUIRE(worlds.size() == 1);
    const World& world = worlds[0];
    CHECK(world.name == "Eternia");
    CHECK(world.picture == "Roster/rune.BMP");
    CHECK(world.rules.hp_per_level == 10);
    REQUIRE(world.kingdoms.size() == 12);
    const Kingdom& north = world.kingdoms[0];
    CHECK(north.name == "The Northlands");
    CHECK(north.left == 10);
    CHECK(north.height == 200);
    CHECK(north.name_set == 4);
    CHECK(north.character->name == "Northlander");
    REQUIRE(north.pictures.size() == 9);
    CHECK(north.pictures[1].file == "ranger2.bmp");
    CHECK(north.pictures[1].face_left == 28);
    CHECK(north.pictures[1].face_top == 45);
    for (const Kingdom& kingdom : world.kingdoms) {
        for (const auto& picture : kingdom.pictures) {
            CHECK_FALSE(find_asset(files, Asset::Creature, "", picture.file).empty());
        }
    }
}
