// Tomes in one file, see core/game/tome_package.h.
#include "core/game/tome_package.h"

#include <doctest/doctest.h>

#include <algorithm>
#include <string>
#include <string_view>
#include <vector>

#include "core/archive.h"
#include "core/game/tomes.h"
#include "core/model/file_format.h"
#include "data_files.h"

namespace {

using namespace ors;
using core::TomePackage;

std::string tome_bytes(const std::string& name) {
    core::Tome tome;
    tome.name = name;
    const auto area = tome.areas.add();
    area->file_name = "my1.rsa";
    return core::to_bytes(tome);
}

/// The maps of 2.6.x have a version.
std::string area_bytes(int version) {
    core::Plot plot;
    plot.maps.add()->version = version;
    return core::to_bytes(plot);
}

const core::GameFiles& no_files() {
    static const core::GameFiles files;
    return files;
}

std::string folder_of_package(const std::vector<core::ArchivedFile>& archive) {
    const auto package = core::read_package(core::write_archive(archive), no_files());
    return package ? package->folder + " | " + package->file : "nothing";
}

}  // namespace

TEST_CASE("A tome comes out of its package as it was") {
    const TomePackage of_2004{.folder = "Tomes/My Tome",
                              .file = "my.tom",
                              .files = {{"my.tom", tome_bytes("Mine")},
                                        {"my1.rsa", area_bytes(0)},
                                        {"Bear.bmp", "a picture"},
                                        {"Combat/Drums.mid", "music"}}};
    TomePackage of_community = of_2004;
    of_community.folder = "Community/Tomes/Eternia/My Tome";
    for (const TomePackage& package : {of_2004, of_community}) {
        const auto read = core::read_package(core::write_package(package), no_files());
        REQUIRE(read);
        CHECK(read->folder == package.folder);
        CHECK(read->file == package.file);
        CHECK(read->files == package.files);
    }
    // In the archive it has the same place as in the original game.
    const auto archive = core::read_archive(core::write_package(of_community));
    REQUIRE(archive);
    CHECK(archive->front().name == "Tomes/Eternia/My Tome/Bear.bmp");
}

TEST_CASE("Archives of other people have tomes in all kinds of places") {
    const std::string tome = tome_bytes("Mine");
    CHECK(folder_of_package({{"my.tom", tome}}) == "Tomes/my | my.tom");
    CHECK(folder_of_package({{"readme.txt", "x"}, {"My Tome/my.tom", tome}}) ==
          "Tomes/My Tome | my.tom");
    CHECK(folder_of_package({{"RuneSword/tomes/my.tom", tome}}) == "Tomes/my | my.tom");
    CHECK(folder_of_package({{"RuneSword/tomes/My Tome/my.tom", tome}}) ==
          "Tomes/My Tome | my.tom");
    CHECK(folder_of_package({{"Community/Tomes/Supers/My Tome/my.tom", tome}}) ==
          "Community/Tomes/Supers/My Tome | my.tom");
    // The nearest one counts, and only if it is a tome.
    CHECK(folder_of_package({{"a/old/my.tom", tome}, {"a/new.tom", tome}, {"b.tom", "text"}}) ==
          "Tomes/a | new.tom");
    // The maps tell that this one is from 2.6.x.
    CHECK(folder_of_package({{"My Tome/my.tom", tome}, {"My Tome/my1.rsa", area_bytes(260)}}) ==
          "Community/Tomes/Eternia/My Tome | my.tom");
    CHECK(folder_of_package({{"My Tome/my.tom", tome}, {"My Tome/my1.rsa", area_bytes(0)}}) ==
          "Tomes/My Tome | my.tom");
    CHECK(folder_of_package({{"readme.txt", "x"}}) == "nothing");
    CHECK_FALSE(core::read_package("not an archive", no_files()));
}

TEST_CASE("Pictures beside the tome come into its folder, except those of the game") {
    const std::vector<std::string> names{"Data/Graphics/Creatures/Wolf.bmp",
                                         "Community/Data/Graphics/Items/Axe.bmp"};
    const core::GameFiles files(names, [](const std::string&) { return std::string("theirs"); });
    const auto read = [&](const std::string& folder) {
        const auto package =
            core::read_package(core::write_archive({{"Data/Graphics/Creatures/wolf.bmp", "1"},
                                                    {"Data/Graphics/Creatures/bear.bmp", "2"},
                                                    {folder + "/data/graphics/items/axe.bmp", "3"},
                                                    {folder + "/my.tom", tome_bytes("Mine")},
                                                    {"readme.txt", "4"}}),
                               files);
        REQUIRE(package);
        std::vector<std::string> found;
        for (const auto& [name, bytes] : package->files) {
            found.push_back(name);
        }
        return found;
    };
    CHECK(read("Tomes/My Tome") == std::vector<std::string>{"axe.bmp", "bear.bmp", "my.tom"});
    // A tome of 2.6.x finds the files of 2.6.x too.
    CHECK(read("Tomes/Eternia/My Tome") == std::vector<std::string>{"bear.bmp", "my.tom"});
}

TEST_CASE("No package can write outside of the folder of its tome") {
    const std::string tome = tome_bytes("Mine");
    for (const std::string folder :
         {"..", "../..", "/etc", "C:", "../../Tomes/..", "Tomes/../..", "Tomes/con"}) {
        const auto package =
            core::read_package(core::write_archive({{folder + "/my.tom", tome},
                                                    {folder + "/../up.bmp", "x"},
                                                    {folder + "/a:b/../..\\c?.bmp", "x"},
                                                    {"/absolute.bmp", "x"},
                                                    {folder + "//Data/../.. /d.bmp", "x"}}),
                               no_files());
        REQUIRE(package);
        INFO(package->folder);
        core::FilesInMemory own;
        CHECK(core::install(*package, own));
        CHECK(own.list(package->folder).size() == package->files.size());
        for (const auto& [name, bytes] : package->files) {
            const std::string path = package->folder + "/" + name;
            INFO(path);
            CHECK(path.find_first_of("\\:?") == std::string::npos);
            CHECK(("/" + path + "/").find("/../") == std::string::npos);
        }
    }
}

TEST_CASE("A newer package replaces the tome, but not the files that the author has added") {
    core::FilesInMemory own;
    for (const char* name : {"old.tom", "old1.rsa", "MY2.RSA", "Bear.bmp", "notes.txt"}) {
        own.write("Tomes/My Tome/" + std::string(name), "former");
    }
    own.write("World/My Tome/my/my.tom", tome_bytes("As it was played"));
    const TomePackage package{
        .folder = "Tomes/My Tome",
        .file = "my.tom",
        .files = {{"my.tom", tome_bytes("Mine")}, {"my1.rsa", area_bytes(0)}, {"Bear.bmp", "new"}}};
    REQUIRE(core::install(package, own));
    CHECK(own.list("Tomes/My Tome") ==
          std::vector<std::string>{"Bear.bmp", "my.tom", "my1.rsa", "notes.txt"});
    CHECK(own.read("Tomes/My Tome/Bear.bmp") == "new");
    CHECK(own.list("World").empty());

    // The former tome is still there if there is no room for the new one.
    struct FullDisk : core::FilesInMemory {
        bool write(std::string_view name, std::string_view bytes) override {
            return !name.ends_with(".rsa") && core::FilesInMemory::write(name, bytes);
        }
    } full;
    full.core::FilesInMemory::write("Tomes/My Tome/old.tom", "former");
    full.core::FilesInMemory::write("Tomes/My Tome/old1.rsa", "former");
    CHECK_FALSE(core::install(package, full));
    CHECK(full.read("Tomes/My Tome/old.tom") == "former");
    CHECK(full.read("Tomes/My Tome/old1.rsa") == "former");
}

TEST_CASE("Tomes of the game keep their folders") {
    core::GameFiles files(std::vector<std::string>{"Tomes/The Hunt/The Hunt.tom", "Roster/rune.ini",
                                                   "Community/Roster/Eternia/Eternia.ini"},
                          [](const std::string&) { return std::string("theirs"); });
    core::FilesInMemory own;
    own.write("Tomes/The Hunt 2/The Hunt.tom", "mine");
    core::add_own_tomes(files, own);
    using core::FolderOwner;
    CHECK(core::owner_of_folder(files, own, "Tomes/The Hunt") == FolderOwner::Game);
    CHECK(core::owner_of_folder(files, own, "Tomes/The Hunt 2") == FolderOwner::Player);
    CHECK(core::owner_of_folder(files, own, "Tomes/The Hunt 3") == FolderOwner::Nobody);
    CHECK(core::folder_beside_game(files, own, "Tomes/The Hunt") == "Tomes/The Hunt 2");
    CHECK(core::folder_beside_game(files, own, "Tomes/Mine") == "Tomes/Mine");

    CHECK(core::has_world(files, "Tomes/The Hunt"));
    CHECK(core::has_world(files, "Community/Tomes/Eternia/The Hunt"));
    CHECK_FALSE(core::has_world(files, "Community/Tomes/Supers/The Hunt"));
}
