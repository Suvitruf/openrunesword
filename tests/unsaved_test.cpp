// Copies of changes that are not saved yet, see creator/unsaved.h.
#include "creator/unsaved.h"

#include <doctest/doctest.h>

#include <memory>
#include <set>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include "core/game/tome_package.h"
#include "core/model/file_format.h"
#include "core/model/model.h"
#include "small_world.h"

namespace {

using namespace ors;
using creator::UnsavedCopies;
using creator::UnsavedTome;

/// Several editors work with the same folder.
struct SharedFiles : core::FilesInMemory {
    std::shared_ptr<void> hold(std::string_view name) override {
        if (!held.emplace(name).second) {
            return nullptr;
        }
        return {this, [this, file = std::string(name)](void* /*files*/) { held.erase(file); }};
    }

    std::set<std::string> held;
};

using Names = std::vector<std::string>;

std::string tome_bytes(const std::string& name) {
    core::Tome tome;
    tome.name = name;
    tome.areas.add()->file_name = "mill1.rsa";
    return core::to_bytes(tome);
}

UnsavedTome mill() {
    return {.name = "Мельница",
            .shelf = "Tomes",
            .folder = "Tomes/Old Mill",
            .file = "mill.tom",
            .files = {{"mill.tom", tome_bytes("Мельница")},
                      {"mill1.rsa", core::to_bytes(core::Plot{})},
                      {"miller.bmp", std::string("\0\xFF picture", 10)}},
            .added = {"miller.bmp"},
            .time = 1'800'000'000,
            .on_disk = 0xFEDCBA98U};
}

void check_same(const UnsavedTome& a, const UnsavedTome& b) {
    CHECK(a.name == b.name);
    CHECK(a.shelf == b.shelf);
    CHECK(a.folder == b.folder);
    CHECK(a.file == b.file);
    CHECK(a.files == b.files);
    CHECK(a.added == b.added);
    CHECK(a.time == b.time);
    CHECK(a.on_disk == b.on_disk);
}

}  // namespace

TEST_CASE("The copy of a fallen editor has everything to go on") {
    UnsavedTome never_saved = mill();
    never_saved.folder.clear();
    never_saved.on_disk = 0;
    UnsavedTome of_community = mill();
    of_community.shelf = "Community/Tomes/Eternia";
    of_community.folder = "Community/Tomes/Eternia/Old Mill";
    for (const UnsavedTome& tome : {mill(), never_saved, of_community}) {
        CAPTURE(tome.folder);
        SharedFiles files;
        {
            UnsavedCopies editor(files);
            CHECK(editor.empty());
            REQUIRE(editor.write(tome));
            CHECK_FALSE(editor.empty());
            CHECK(editor.size() > tome.files.at("mill.tom").size());
        }
        REQUIRE(files.list("Unsaved") == Names{"1800000000.zip"});
        const auto found = UnsavedCopies(files).find();
        REQUIRE(found.size() == 1);
        REQUIRE(found[0].tome);
        check_same(*found[0].tome, tome);

        // It is a package too, so the tome is not lost even without the editor.
        const auto package = core::read_package(*files.read("Unsaved/1800000000.zip"), {});
        REQUIRE(package);
        CHECK(package->files == tome.files);
        CHECK(package->file == tome.file);
        CHECK(package->folder == (tome.folder.empty() ? "Tomes/mill" : tome.folder));
    }
}

TEST_CASE("The copy goes away as soon as everything is saved") {
    SharedFiles files;
    UnsavedCopies editor(files);
    editor.forget();  // there is none yet
    REQUIRE(editor.write(mill()));
    UnsavedTome later = mill();
    later.time += 10;
    later.files["mill.tom"] = tome_bytes("The New Mill");
    later.files.erase("miller.bmp");
    REQUIRE(editor.write(later));
    CHECK(files.list("Unsaved") == Names{"1800000000.zip"});  // always the same file
    CHECK(files.held == std::set<std::string>{"Unsaved/1800000000.lock"});
    editor.forget();
    CHECK(editor.empty());
    CHECK(files.list("Unsaved").empty());
    CHECK(files.held.empty());
    REQUIRE(editor.write(later));
    CHECK(files.list("Unsaved") == Names{"1800000010.zip"});
}

TEST_CASE("Nobody takes the copy of an editor that still runs") {
    SharedFiles files;
    auto first = std::make_unique<UnsavedCopies>(files);
    UnsavedCopies second(files);
    REQUIRE(first->write(mill()));
    CHECK(second.find().empty());
    CHECK(first->find().empty());  // its own one is no news

    // Both have begun in the same second.
    UnsavedTome other = mill();
    other.name = "The Lighthouse";
    REQUIRE(second.write(other));
    CHECK(files.list("Unsaved") == Names{"1800000000.zip", "1800000001.zip"});

    first.reset();
    {
        const auto found = second.find();
        REQUIRE(found.size() == 1);
        CHECK(found[0].tome->name == "Мельница");
        // The author looks at it here, so a third editor does not offer it.
        CHECK(UnsavedCopies(files).find().empty());
    }
    CHECK(UnsavedCopies(files).find().size() == 1);
}

TEST_CASE("The author goes on with a copy") {
    SharedFiles files;
    REQUIRE(UnsavedCopies(files).write(mill()));
    UnsavedCopies editor(files);
    UnsavedTome former = mill();
    former.time += 5;
    REQUIRE(editor.write(former));  // of the tome that was on the desk before
    editor.take_over(std::move(editor.find().at(0)));
    CHECK(files.list("Unsaved") == Names{"1800000000.zip"});
    CHECK(UnsavedCopies(files).find().empty());
    UnsavedTome later = mill();
    later.name = "The New Mill";
    REQUIRE(editor.write(later));
    CHECK(files.list("Unsaved") == Names{"1800000000.zip"});
    editor.forget();
    CHECK(files.list("Unsaved").empty());
    CHECK(files.held.empty());
}

TEST_CASE("The newest copies are the first ones, damaged ones the last") {
    SharedFiles files;
    for (const int seconds : {5, 50, 20}) {
        UnsavedTome tome = mill();
        tome.time += seconds;
        REQUIRE(UnsavedCopies(files).write(tome));
    }
    std::string damaged = *files.read("Unsaved/1800000050.zip");
    damaged[damaged.size() / 2] = static_cast<char>(~damaged[damaged.size() / 2]);
    files.write("Unsaved/1900000000.zip", damaged);
    files.write("Unsaved/1900000001.zip", "");
    // An editor has fallen while it was writing its first copy, another one after its last copy.
    files.write("Unsaved/1900000002.zip.tmp", "PK");
    files.write("Unsaved/1800000005.lock", "");

    UnsavedCopies editor(files);
    auto found = editor.find();
    REQUIRE(found.size() == 5);
    CHECK(found[0].tome->time == 1'800'000'050);
    CHECK(found[1].tome->time == 1'800'000'020);
    CHECK(found[2].tome->time == 1'800'000'005);
    CHECK_FALSE(found[3].tome);
    CHECK_FALSE(found[4].tome);
    CHECK_FALSE(files.read("Unsaved/1900000002.zip.tmp"));
    editor.remove(found[3]);
    editor.remove(found[0]);
    found.clear();
    CHECK(editor.find().size() == 3);
}

TEST_CASE("A copy that cannot be written leaves the former one") {
    struct SmallDisk : SharedFiles {
        bool write(std::string_view name, std::string_view bytes) override {
            return !is_full && SharedFiles::write(name, bytes);
        }
        bool is_full = false;
    };
    SmallDisk files;
    {
        UnsavedCopies editor(files);
        files.is_full = true;
        CHECK_FALSE(editor.write(mill()));
        CHECK(editor.empty());
        CHECK(files.held.empty());
        files.is_full = false;
        REQUIRE(editor.write(mill()));
        files.is_full = true;
        UnsavedTome later = mill();
        later.name = "The New Mill";
        CHECK_FALSE(editor.write(later));
        CHECK_FALSE(editor.empty());
    }
    CHECK(UnsavedCopies(files).find().at(0).tome->name == "Мельница");
}

TEST_CASE("The editor sees that a tome has been saved since then") {
    tests::Contents contents{{"Tomes/Old Mill/mill.tom", tome_bytes("Mill")},
                             {"Tomes/Old Mill/mill1.rsa", "an area"},
                             {"Tomes/Old Mill/miller.bmp", "a picture"},
                             {"Tomes/Old Mill/notes.tom", "not a tome"}};
    const auto sum = [&](const std::string& file) {
        return creator::sum_of_tome(tests::files_of(contents), "Tomes/Old Mill", file);
    };
    const auto before = sum("mill.tom");
    CHECK(before != 0);
    CHECK(sum("mill.tom") == before);
    contents["Tomes/Old Mill/miller.bmp"] = "another picture";
    CHECK(sum("mill.tom") == before);
    contents["Tomes/Old Mill/mill1.rsa"] = "An area";
    const auto after = sum("mill.tom");
    CHECK(after != before);
    contents["Tomes/Old Mill/mill.tom"] = tome_bytes("The Mill");
    CHECK(sum("mill.tom") != after);
    CHECK(sum("notes.tom") == 0);
    CHECK(sum("no such.tom") == 0);
}
