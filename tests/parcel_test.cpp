// Objects of other authors on their way into the library.
#include "creator/parcel.h"

#include <doctest/doctest.h>

#include <algorithm>
#include <filesystem>
#include <memory>
#include <string>
#include <vector>

#include "core/archive.h"
#include "core/files.h"
#include "core/model/file_format.h"
#include "core/model/model.h"
#include "data_files.h"

namespace core = ors::core;
using namespace ors::creator;
using namespace ors::tests;

namespace {

using Names = std::vector<std::string>;

/// A creature with a picture and a sound.
std::string wolf(const std::string& name) {
    core::Creature creature;
    creature.name = name;
    creature.set_picture("wolf.bmp");
    creature.set_portrait("bones.bmp");
    creature.move_sound = "paws";
    return core::to_bytes(creature);
}

std::string stone() {
    core::Item item;
    item.name = "Stone";
    return core::to_bytes(item);
}

Names files_of(const Parcel& parcel) {
    Names names;
    for (const auto& [name, bytes] : parcel.files) {
        names.push_back(name);
    }
    return names;
}

Names titles_of(const Parcel& parcel) {
    Names names;
    for (const LibraryFile& file : parcel.objects) {
        names.push_back(file.place() + ": " + std::string(file.title()));
    }
    return names;
}

}  // namespace

TEST_CASE("A whole library of another author keeps its folders") {
    if (!has_tutorial_data()) {
        return;
    }
    // It came with the tutorial of the original, in the year 2002.
    const auto archive =
        core::read_archive(read_file(tutorial_data() / "Simple Tome - 9" / "RSII Library.zip"));
    REQUIRE(archive);
    const Parcel parcel = parcel_of(*archive, "RSII Library");
    CHECK(parcel.damaged.empty());
    CHECK(parcel.others.empty());
    CHECK(parcel.objects.size() == 287);
    CHECK(archive->size() == 289);  // two texts explain what the objects are for
    CHECK(parcel.files.size() == archive->size());
    for (const core::ArchivedFile& file : *archive) {
        CAPTURE(file.name);
        REQUIRE(parcel.files.contains("Library/" + file.name));
        CHECK(parcel.files.at("Library/" + file.name) == file.bytes);
    }
    CHECK(std::ranges::count(parcel.objects, std::string("RSII Library/Items/Gems"),
                             &LibraryFile::folder) == 19);
}

TEST_CASE("Objects find their place in the library") {
    CHECK(is_library_object("The Trader.RSE"));
    CHECK_FALSE(is_library_object("wolf.bmp"));
    CHECK_FALSE(is_library_object("The Hunt.tom"));

    // Files without folders get one with the name of the archive.
    CHECK(titles_of(parcel_of({{"b.rsi", stone()}, {"A.rsi", stone()}}, "Stones")) ==
          Names{"Own/Library/Stones: A", "Own/Library/Stones: b"});
    CHECK(titles_of(parcel_of({{"b.rsi", stone()}}, "")) == Names{"Own/Library: b"});
    // An archive of the whole game, or what an author has packed from there.
    CHECK(titles_of(parcel_of({{"RuneSword II/Library/Caves/Deep/a.rsi", stone()},
                               {"library/b.rsi", stone()},
                               {"RuneSword II/c.rsi", stone()}},
                              "My Things")) == Names{"Own/Library/Caves/Deep: a",
                                                     "Own/Library/My Things: b",
                                                     "Own/Library/RuneSword II: c"});
}

TEST_CASE("Objects of other authors bring their pictures and sounds") {
    const std::vector<core::ArchivedFile> files{
        {"Beasts/Wolf.rsc", wolf("Wolf")},
        {"Beasts/wolf.BMP", "a grey one"},
        {"White/Old Wolf.rsc", wolf("Old Wolf")},
        {"White/wolf.bmp", "a white one"},
        {"Data/Sounds/Paws.wav", "steps"},
        {"Data/Sounds/howl.wav", "nobody howls"},
        {"Read me.txt", "Two wolves"},
        {"White/Broken.rsc", "not a creature"},
    };
    const Parcel parcel = parcel_of(files, "Wolves");
    CHECK(titles_of(parcel) == Names{"Own/Library/Beasts: Wolf", "Own/Library/White: Old Wolf"});
    CHECK(files_of(parcel) == Names{"Library/Beasts/Paws.wav", "Library/Beasts/Wolf.rsc",
                                    "Library/Beasts/wolf.BMP", "Library/White/Old Wolf.rsc",
                                    "Library/White/Paws.wav", "Library/White/wolf.bmp",
                                    "Library/Wolves/Read me.txt"});
    CHECK(parcel.files.at("Library/Beasts/wolf.BMP") == "a grey one");
    CHECK(parcel.files.at("Library/White/wolf.bmp") == "a white one");
    CHECK(parcel.damaged == Names{"Broken.rsc"});
    CHECK(parcel.others == Names{"Data/Sounds/howl.wav"});
    CHECK(parcel_of(files, "").others == Names{"Data/Sounds/howl.wav", "Read me.txt"});
    CHECK(parcel.missing == std::set<std::string>{"bones.bmp"});  // the game has it
}

TEST_CASE("Objects of other authors stay inside of the library") {
    core::Creature creature;
    creature.set_picture("../../secret.bmp");
    const Parcel parcel = parcel_of({{"../../a.rsi", stone()},
                                     {"/etc/b.rsi", stone()},
                                     {"C:\\Windows\\c.rsi", stone()},
                                     {"d/../../e.rsc", core::to_bytes(creature)},
                                     {"Same/x.rsi", stone()},
                                     {"same/X.RSI", stone()},
                                     {"same/y.rsi", stone()}},
                                    "Traps");
    CHECK(parcel.damaged.empty());
    CHECK(parcel.objects.size() == 6);  // two of them have the same name
    for (const std::string& name : files_of(parcel)) {
        CAPTURE(name);
        CHECK(name.starts_with("Library/"));
        CHECK(name.find("/../") == std::string::npos);
        CHECK(name.find_first_of("\\:") == std::string::npos);
        CHECK(std::string(core::folder_of(name)) != "Library");
    }
    CHECK(parcel.missing.contains(".._.._secret.bmp"));
}
