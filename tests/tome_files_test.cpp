// Files that belong to a tome, and the package that takes them to another computer.
#include "creator/tome_files.h"

#include <doctest/doctest.h>

#include <algorithm>
#include <memory>
#include <optional>
#include <string>
#include <utility>
#include <vector>

#include "core/game/tomes.h"
#include "core/model/file_format.h"
#include "creator/document.h"
#include "creator/library.h"
#include "data_files.h"

namespace core = ors::core;
using namespace ors::creator;
using namespace ors::tests;

using enum Kind;
using Lines = std::vector<std::string>;

namespace {

/// Files that hold their own names.
core::GameFiles disk(const std::vector<std::string>& names) {
    return {names, [](const std::string& name) { return std::optional("bytes of " + name); }};
}

const Path first_map{{Area, 1}, {Map, 1}};

std::unique_ptr<Document> tome_with_things(const std::vector<std::string>& pictures,
                                           bool community = false) {
    auto document = Document::create([](const std::string&) { return std::nullopt; }, community);
    document->find(first_map).as<core::Map>()->picture.clear();
    const Path place = *document->add(first_map, Encounter);
    for (const std::string& picture : pictures) {
        const Path thing = *document->add(place, Item);
        document->find(thing).as<core::Item>()->picture = picture;
        document->touch(thing);
    }
    document->commit();
    return document;
}

/// "bear.bmp x2 -> Tomes/Mine/Bear.bmp"
Lines show(const std::vector<FileOfTome>& files) {
    Lines lines;
    for (const FileOfTome& file : files) {
        lines.push_back(file.name + " x" + std::to_string(file.uses.size()) + " -> " + file.path);
    }
    return lines;
}

Lines names_in(const core::TomePackage& package) {
    Lines names;
    for (const auto& [name, bytes] : package.files) {
        names.push_back(name);
    }
    return names;
}

}  // namespace

TEST_CASE("The list has files that the tome needs and those in its folder") {
    const core::GameFiles files = disk(
        {"Tomes/Mine/Bear.bmp", "Tomes/Mine/Old.bmp", "Tomes/Mine/mine.tom", "Tomes/Mine/mine1.rsa",
         "Tomes/Mine/Thumbs.db", "Tomes/Mine/Song.mid", "Tomes/other.tom", "Tomes/Other.bmp",
         "Tomes//Notes.txt", "Data/Graphics/Items/Axe.bmp"});
    const auto document = tome_with_things({"bear.bmp", "BEAR.BMP", "axe.bmp", "lost.bmp", ""});
    const std::vector<FileOfTome> all = files_of_tome(files, *document, "Tomes/Mine");
    CHECK(show(all) == Lines{"axe.bmp x1 -> Data/Graphics/Items/Axe.bmp",
                             "bear.bmp x2 -> Tomes/Mine/Bear.bmp", "lost.bmp x1 -> ",
                             "Old.bmp x0 -> Tomes/Mine/Old.bmp",
                             "Song.mid x0 -> Tomes/Mine/Song.mid"});
    CHECK(all[2].is_missing());
    CHECK(all[4].kind == core::Asset::Music);
    CHECK(all[1].uses[0].key == "item.picture");
    CHECK(document->find(all[1].uses[1].place).as<core::Item>()->picture == "BEAR.BMP");

    // A new tome has no folder yet, there are only files that the author has added. See Desk.
    CHECK(show(files_of_tome(files, *document, "Tomes/", {"Notes.txt"})) ==
          Lines{"axe.bmp x1 -> Data/Graphics/Items/Axe.bmp", "bear.bmp x2 -> ", "lost.bmp x1 -> ",
                "Notes.txt x0 -> Tomes//Notes.txt"});
}

TEST_CASE("A package has what other computers do not have") {
    const auto document = tome_with_things({"bear.bmp", "axe.bmp", "sword.bmp", "lost.bmp"}, true);
    core::FilesInMemory own;
    REQUIRE(document->save(own, "Community/Tomes/Eternia/Mine", "Mine.tom"));
    own.write("Community/Tomes/Eternia/Mine/Readme.txt", "x");
    own.write("Community/Tomes/Eternia/Mine/Mine7.rsa", "an area that has been removed");
    own.write("Community/Tomes/Eternia/Mine/Combat/Drums.mid", "x");
    own.write("Community/Tomes/Eternia/Mine/desktop.ini", "x");
    core::GameFiles files(
        {"Community/Data/Graphics/Items/Bear.bmp", "Community/Data/Graphics/Items/Axe.bmp",
         "Data/Graphics/Items/Sword.bmp", "Community/Data/Stock/RSStock.txt"},
        [](const std::string& name) {
            return std::optional(name.ends_with(".txt") ? std::string("2\r\nAXE.BMP\r\nx.wav\r\n")
                                                        : "bytes of " + name);
        });
    core::add_own_tomes(files, own);
    const core::TomePackage package = pack_tome(files, *document);
    CHECK(package.folder == "Community/Tomes/Eternia/Mine");
    CHECK(package.file == "Mine.tom");
    // The picture of the bear is not from the usual 2.6.x.
    CHECK(names_in(package) ==
          Lines{"Bear.bmp", "Combat/Drums.mid", "Mine.tom", "Mine1.rsa", "Readme.txt"});
}

TEST_CASE("A tome beside others takes only its own files along") {
    const auto document = tome_with_things({"bear.bmp"});
    core::FilesInMemory own;
    REQUIRE(document->save(own, "Tomes", "Mine.tom"));
    own.write("Tomes/Bear.bmp", "a bear");
    own.write("Tomes/Wolf.bmp", "of another tome");
    own.write("Tomes/Other.tom", "another tome");
    core::GameFiles files;
    core::add_own_tomes(files, own);
    const core::TomePackage package = pack_tome(files, *document);
    CHECK(package.folder == "Tomes/Mine");
    CHECK(names_in(package) == Lines{"Bear.bmp", "Mine.tom", "Mine1.rsa"});
}

TEST_CASE("The tomes of the game miss a few known files, and their packages have the rest") {
    const core::GameFiles files = original_files();
    Lines missing;
    for (const std::string& path : core::list_tome_files(files, "Tomes")) {
        const std::string folder(core::folder_of(path));
        const auto document = Document::open(
            [&](const std::string& name) { return files.read(name); }, folder, core::name_of(path));
        REQUIRE(document);
        for (const FileOfTome& file : files_of_tome(files, *document, folder)) {
            if (file.is_missing() && !is_left_out(file.name)) {
                missing.push_back(folder + ": " + file.name);
            }
        }
        // Its package has everything that it brings along.
        const core::TomePackage package = pack_tome(files, *document);
        const auto read = core::read_package(core::write_package(package), files);
        REQUIRE(read);
        CHECK(read->folder == folder);
        CHECK(read->files == package.files);
    }
    // See files_test.cpp: music that is not in the open release, and a copy without its pictures.
    CHECK(missing == Lines{"Tomes/The Hunt: spring.mid", "Tomes/The Land Beyond: valkyrie.mid",
                           "Tomes/TheLandBeyond: durge.bmp", "Tomes/TheLandBeyond: eternal.bmp",
                           "Tomes/TheLandBeyond: goblin4.bmp", "Tomes/TheLandBeyond: kingsmen.bmp",
                           "Tomes/TheLandBeyond: lotharien ruu.bmp",
                           "Tomes/TheLandBeyond: ship.bmp", "Tomes/TheLandBeyond: tulshar.bmp",
                           "Tomes/TheLandBeyond: valkyrie.mid"});
}

TEST_CASE("A tome with pictures of 2.6.x opens on a computer without it" *
          doctest::skip(!has_community_data())) {
    // Here somebody makes a tome of 2004 with a creature of 2.6.x...
    core::GameFiles here = files_of_both();
    core::FilesInMemory own;
    const auto document = tome_with_things({});
    const Path den = *document->add(first_map, Encounter);
    Path creature;
    for (const LibraryFile& file : list_library(here)) {
        if (file.kind != Creature || file.shelf != LibraryFile::Shelf::Community) {
            continue;
        }
        const Object object = read_library(here, file);
        const auto files = files_to_take(here, needs_of(object), file.place(), "Tomes/Mine");
        if (object && files.size() >= 2) {
            creature = *document->insert(den, object);
            for (const auto& [name, path] : files) {
                own.write("Tomes/Mine/" + name, *here.read(path));
            }
            break;
        }
    }
    REQUIRE_FALSE(creature.empty());
    REQUIRE(document->save(own, "Tomes/Mine", "Mine.tom"));
    core::add_own_tomes(here, own);
    const std::string archive = core::write_package(pack_tome(here, *document));

    // ...and there somebody else opens it.
    core::GameFiles there = original_files();
    core::FilesInMemory theirs;
    const auto package = core::read_package(archive, there);
    REQUIRE(package);
    REQUIRE(core::install(*package, theirs));
    core::add_own_tomes(there, theirs);
    const auto opened = Document::open([&](const std::string& name) { return there.read(name); },
                                       package->folder, package->file);
    REQUIRE(opened);
    CHECK(core::to_bytes(*opened->tome()->areas[0]->plot) ==
          core::to_bytes(*document->tome()->areas[0]->plot));
    const std::set<Need> needs = needs_of(opened->find(creature));
    CHECK(needs.size() >= 2);
    for (const Need& need : needs) {
        INFO(need.name);
        CHECK_FALSE(core::find_asset(there, need.kind, package->folder, need.name).empty());
    }
    for (const FileOfTome& file : files_of_tome(there, *opened, package->folder)) {
        INFO(file.name);
        CHECK_FALSE(file.is_missing());
    }
}
