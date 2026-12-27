// ZIP archives: tomes travel in them.
#include "core/archive.h"

#include <doctest/doctest.h>

#include <cstdint>
#include <string>
#include <string_view>
#include <vector>

namespace {

using ors::core::ArchivedFile;
using ors::core::read_archive;
using ors::core::write_archive;

std::string from_base64(std::string_view text) {
    constexpr std::string_view signs =
        "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
    std::string bytes;
    std::uint32_t bits = 0;
    int count = 0;
    for (const char sign : text) {
        if (sign == '=') {
            break;
        }
        bits = bits << 6 | static_cast<std::uint32_t>(signs.find(sign));
        count += 6;
        if (count >= 8) {
            count -= 8;
            bytes.push_back(static_cast<char>(bits >> count & 0xFFU));
        }
    }
    return bytes;
}

/// By the module zipfile of Python: a folder, a text with Huffman codes of its own, an empty file,
/// a name in Cyrillic and a comment at the end.
const std::string of_another_program = from_base64(
    "UEsDBBQAAAAAAABgjzAAAAAAAAAAAAAAAAAIAAAATXkgVG9tZS9QSwMEFAAAAAgAAGCPMPUhhw/LAQAASwcAABEA"
    "AABNeSBUb21lL3N0b3J5LnR4dG1ViW3DMAxcRQMEGqIzaAECdRABRV3YKYpuX5M8iielCOzYFJ/j8XE/i5Sf/eN+"
    "K19yPH/LQ85y378/33GX8nxsdPa2PfolToGo0nXps6qmAxl6KneZPqXDeGMAeUoAjs3jTNBgfYTv930/6hIHcGfD"
    "gOph7F5DU6EQ/n4OV3oFGH32cJFygtE389JZiijJTnDnbnrUgVhLXXVzaZgSHJluwFJNvdSXn+jb4PPYOIkj+JbS"
    "RlqOAr49qPlxH+AGhaCS5X3Er3ScdbmsZPDvAiuL6zmG9CADb4MvYtysHUozO6FmRQYgTJKH+tKKawa3CbQF5b4E"
    "BzQDCclN+hLKpcnxPFZQbSgfz1UdBQJ1kAp3J8EMwscbulASWHaGI9bjlvPh2kKQ0dPwZOauxBVah6rTXFWmKctM"
    "Ab3dLVoDlQlxIUTAoYxhy8kwG6j3cxpkrkfNZhKaLYfGRsjQvQXQG+WRjRpktNgNgDnHRcy1AyJx2gcWFVjwN6iZ"
    "hpBWzihvbi0AIEixbbgtZOyN6NFpCzRaDDLRyWl4IBA1s/qPHnWAQeZBmQtLPUiDReNMQxMbYY3PnyRiiPqSl0dW"
    "GdmYwsvIj8+N2A8Teh38AVBLAwQUAAAACAAAYI8wAAAAAAIAAAAAAAAAEQAAAE15IFRvbWUvZW1wdHkudHh0AwBQ"
    "SwMEFAAACAAAAGCPMOIrvvkEAAAABAAAABQAAABNeSBUb21lL9CS0L7Qu9C6LnR4dHdvbGZQSwECFAMUAAAAAAAA"
    "YI8wAAAAAAAAAAAAAAAACAAAAAAAAAAAAAAAgAEAAAAATXkgVG9tZS9QSwECFAMUAAAACAAAYI8w9SGHD8sBAABL"
    "BwAAEQAAAAAAAAAAAAAAgAEmAAAATXkgVG9tZS9zdG9yeS50eHRQSwECFAMUAAAACAAAYI8wAAAAAAIAAAAAAAAA"
    "EQAAAAAAAAAAAAAAgAEgAgAATXkgVG9tZS9lbXB0eS50eHRQSwECFAMUAAAIAAAAYI8w4iu++QQAAAAEAAAAFAAA"
    "AAAAAAAAAAAAgAFRAgAATXkgVG9tZS/QktC+0LvQui50eHRQSwUGAAAAAAQABAD2AAAAhwIAABgATWFkZSBieSBh"
    "bm90aGVyIHByb2dyYW0u");

/// Always the same.
std::string noise(std::size_t size) {
    std::string bytes;
    std::uint32_t state = 1;
    while (bytes.size() < size) {
        state = state * 1664525 + 1013904223;
        bytes.push_back(static_cast<char>(state >> 24));
    }
    return bytes;
}

}  // namespace

TEST_CASE("An archive gives back the same files") {
    std::string distant = noise(40000);
    distant += distant;  // farther than a pair can reach
    std::string near = noise(30000);
    near += near;
    const std::vector<ArchivedFile> files{
        {"Tomes/The Hunt/The Hunt.tom", "The party has found the door, the door, the door."},
        {"empty.txt", ""},
        {"one.txt", "1"},
        {"three.txt", "333"},
        {"long.bmp", std::string(100000, '\0')},
        {"pairs.bin", std::string(258, 'a') + std::string(259, 'b') + std::string(257, 'c')},
        {"distant.bin", distant},
        {"near.bin", near},
        {"\u0412\u043e\u043b\u043a.bmp", noise(300)}};
    const std::string archive = write_archive(files);
    const auto read = read_archive(archive);
    REQUIRE(read);
    CHECK(*read == files);

    // It is smaller where this is possible.
    CHECK(write_archive({files[4]}).size() < 1000);
    CHECK(write_archive({files[7]}).size() < 35000);
    CHECK(write_archive({files[8]}).size() < 500);
    CHECK(read_archive(write_archive({})) == std::vector<ArchivedFile>{});
}

TEST_CASE("A fast archive is not packed") {
    const std::vector<ArchivedFile> files{{"zeros.dat", std::string(10'000, '\0')},
                                          {"empty.txt", ""}};
    const std::string bytes = write_archive(files, ors::core::Packing::Fast);
    CHECK(bytes.size() > 10'000);
    CHECK(bytes.size() < 10'400);
    CHECK(read_archive(bytes) == files);
    CHECK(write_archive(files).size() < 500);
}

TEST_CASE("Archives of other programs can be read") {
    const auto files = read_archive(of_another_program);
    REQUIRE(files);
    REQUIRE(files->size() == 3);  // without the folder
    const ArchivedFile& story = files->front();
    CHECK(story.name == "My Tome/story.txt");
    CHECK(story.bytes.size() == 1867);
    CHECK(story.bytes.starts_with("is a wolf, party has found found a the party"));
    CHECK(story.bytes.ends_with(" has Behind there found a a a door a the"));
    CHECK(files->at(1) == ArchivedFile{"My Tome/empty.txt", ""});
    CHECK(files->at(2) == ArchivedFile{"My Tome/\u0412\u043e\u043b\u043a.txt", "wolf"});
}

TEST_CASE("Backslashes in names of an archive are slashes") {
    const auto files = read_archive(write_archive({{"Tomes\\My Tome\\my.tom", "tome"}}));
    REQUIRE(files);
    CHECK(files->front().name == "Tomes/My Tome/my.tom");
}

TEST_CASE("A damaged archive is not read") {
    CHECK_FALSE(read_archive(""));
    CHECK_FALSE(read_archive(noise(5000)));
    const auto files = read_archive(of_another_program);
    for (std::size_t size = 0; size < of_another_program.size(); ++size) {
        const auto part = read_archive(std::string_view(of_another_program).substr(0, size));
        CHECK((!part || part == files));  // only the comment is shorter
    }
    // Any byte may be wrong. Some do not matter: dates, or a code that the text does not need.
    for (std::size_t place = 0; place < of_another_program.size(); ++place) {
        for (const char change : {'\x01', '\x10', '\xFF'}) {
            std::string damaged = of_another_program;
            damaged[place] = static_cast<char>(damaged[place] ^ change);
            const auto read = read_archive(damaged);
            if (read && read->size() == files->size()) {
                CHECK(read->front().bytes == files->front().bytes);
            }
        }
    }
    const std::size_t story = of_another_program.find("story.txt") + 100;
    CHECK_FALSE(read_archive(std::string(of_another_program).replace(story, 4, "wolf")));
}

TEST_CASE("An archive cannot be larger than anybody needs") {
    // The size of the first file in the list: 24 bytes after the mark.
    std::string archive = write_archive({{"bomb.bin", "boom"}});
    const std::size_t place = archive.find("PK\x01\x02") + 24;
    archive.replace(place, 4, "\xFF\xFF\xFF\x7F");
    CHECK_FALSE(read_archive(archive));
}
