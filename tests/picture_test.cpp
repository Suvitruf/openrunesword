#include "engine/picture.h"

#include <doctest/doctest.h>

#include <cstdlib>
#include <filesystem>
#include <string>
#include <string_view>

#include "app/graphics/pictures.h"
#include "data_files.h"
#include "engine/sdl_ptr.h"
#include "small_world.h"

using namespace ors::engine;

namespace {

constexpr SDL_Color white{255, 255, 255, 255};
constexpr SDL_Color red{255, 0, 0, 255};
constexpr SDL_Color yellow{255, 255, 0, 255};
constexpr SDL_Color black{0, 0, 0, 255};

bool operator==(SDL_Color a, SDL_Color b) {
    return a.r == b.r && a.g == b.g && a.b == b.b && a.a == b.a;
}

}  // namespace

TEST_CASE("every picture of 2004 can be read") {
    const auto files = ors::tests::files_with(".bmp");
    // Some are not in the public repository, see original/README.md.
    const bool is_whole =
        std::filesystem::exists(ors::tests::original_data() / "Data/Graphics/Creatures/muppet.BMP");
    CHECK(files.size() == (is_whole ? 600 : 598));
    for (const auto& path : files) {
        CAPTURE(path);
        const auto picture = read_picture(ors::tests::read_file(path), Background::Transparent);
        REQUIRE_MESSAGE(picture, std::string(SDL_GetError()));
        CHECK(!picture->empty());
        CHECK(picture->at(0, picture->height() - 1).a == 0);
    }
}

TEST_CASE("a creature of 2.6.x can be seen even if its picture is missing") {
    using namespace ors;
    tests::Contents contents = tests::small_world();
    contents.insert(
        {"Community/Data/Graphics/Creatures/NoSuchFile.bmp", tests::bmp(90, 90, "\x10\x10\x10")});
    const core::GameFiles files = tests::files_of(contents);
    const SdlPtr<SDL_Surface> screen(SDL_CreateSurface(8, 8, SDL_PIXELFORMAT_RGBA32));
    const SdlPtr<SDL_Renderer> renderer(SDL_CreateSoftwareRenderer(screen.get()));
    REQUIRE(renderer);
    app::Pictures pictures(renderer.get(), files);
    pictures.set_tome_folder("Community/Tomes/Ore/Lost Mine");
    const app::CreaturePicture& creature = pictures.creature("nobody.bmp", "", 0, 0);
    CHECK(creature.plain);
    CHECK(creature.on_map);
    CHECK(creature.portrait);
}

TEST_CASE("a damaged picture is an error") {
    CHECK(!read_picture("", Background::Keep));
    CHECK(!read_picture("BM and then something else", Background::Keep));
}

namespace {

std::string from_hex(std::string_view digits) {
    std::string bytes;
    for (std::size_t i = 0; i + 1 < digits.size(); i += 2) {
        bytes += static_cast<char>(std::stoi(std::string(digits.substr(i, 2)), nullptr, 16));
    }
    return bytes;
}

bool is_near(SDL_Color a, SDL_Color b) {
    constexpr int most = 12;
    return std::abs(a.r - b.r) < most && std::abs(a.g - b.g) < most && std::abs(a.b - b.b) < most;
}

}  // namespace

TEST_CASE("colours that a picture does not name are black") {
    using namespace std::string_literals;
    // Four points in a row, and only the first two colours: red and yellow.
    const std::string picture =
        "BM\x42\0\0\0\0\0\0\0\x3E\0\0\0"  // the points begin at 62
        "\x28\0\0\0\x04\0\0\0\x01\0\0\0\x01\0\x08\0\0\0\0\0\x04\0\0\0"
        "\0\0\0\0\0\0\0\0\x02\0\0\0\0\0\0\0"
        "\0\0\xFF\0\0\xFF\xFF\0"
        "\x01\0\xFF\x02"s;
    REQUIRE(picture.size() == 66);
    const auto read = read_picture(picture, Background::Keep);
    REQUIRE_MESSAGE(read, std::string(SDL_GetError()));
    CHECK(read->width() == 4);
    CHECK(read->at(0, 0) == yellow);
    CHECK(read->at(1, 0) == red);
    CHECK(read->at(2, 0) == black);
    CHECK(read->at(3, 0) == black);
    // This is no reason to believe everything.
    for (std::size_t size = 0; size < 54; ++size) {
        CHECK_FALSE(read_picture(picture.substr(0, size), Background::Keep));
    }
    std::string wrong = picture;
    wrong[17] = '\x7F';  // the length of the header
    CHECK_FALSE(read_picture(wrong, Background::Keep));
}

TEST_CASE("JPG and GIF can be read") {
    constexpr SDL_Color brick{200, 30, 30, 255};
    // 16 x 8, the left half is red and the right one is white.
    const auto photo = read_picture(
        from_hex("ffd8ffe000104a46494600010100000100010000ffdb0043000d090a0b0a080d0b0a0b0e0e0d0f13"
                 "201513121213271c1e17202e2931302e292d2c333a4a3e333646372c2d405741464c4e52535232"
                 "3e5a615a50604a51524fffdb0043010e0e0e131113261515264f352d354f4f4f4f4f4f4f4f4f4f"
                 "4f4f4f4f4f4f4f4f4f4f4f4f4f4f4f4f4f4f4f4f4f4f4f4f4f4f4f4f4f4f4f4f4f4f4f4f4f4f4f"
                 "4fffc00011080008001003012200021101031101ffc40016000101010000000000000000000000"
                 "0000000507ffc40014100100000000000000000000000000000000ffc400150101010000000000"
                 "0000000000000000000405ffc4001a110001050100000000000000000000000000040541428"
                 "1c1ffda000c03010002110311003f0084dac074f25876a6f0ffd9"),
        Background::Keep);
    REQUIRE(photo);
    CHECK(photo->width() == 16);
    CHECK(photo->height() == 8);
    CHECK(is_near(photo->at(2, 4), brick));
    CHECK(is_near(photo->at(13, 4), white));

    // 4 x 2, only the first point is red.
    const auto drawing = read_picture(
        from_hex("47494638376104000200810000ffffffc81e1e0000000000002c00000000040002000008080003"
                 "001848104040003b"),
        Background::Keep);
    REQUIRE(drawing);
    CHECK(drawing->width() == 4);
    CHECK(drawing->height() == 2);
    CHECK(drawing->at(0, 0) == brick);
    CHECK(drawing->at(1, 0) == white);
}

TEST_CASE("every photo of 2.6.x can be read" * doctest::skip(!ors::tests::has_community_data())) {
    int count = 0;
    for (const auto& path : ors::tests::files_inside(ors::tests::community_data())) {
        const std::string ending = ors::core::to_lower(path.extension().string());
        if (ending != ".jpg" && ending != ".gif") {
            continue;
        }
        CAPTURE(path);
        const auto picture = read_picture(ors::tests::read_file(path), Background::Keep);
        REQUIRE_MESSAGE(picture, std::string(SDL_GetError()));
        CHECK(!picture->empty());
        ++count;
    }
    CHECK(count == 56);
}

TEST_CASE("the colour of the bottom left pixel becomes transparent everywhere") {
    const auto bytes =
        ors::tests::read_file(ors::tests::original_data() / "Data/Graphics/Creatures/bear1.BMP");
    const auto kept = read_picture(bytes, Background::Keep);
    const auto creature = read_picture(bytes, Background::Transparent);
    REQUIRE(kept);
    REQUIRE(creature);
    const SDL_Color background = kept->at(0, kept->height() - 1);
    int holes = 0;
    for (int y = 0; y < kept->height(); ++y) {
        for (int x = 0; x < kept->width(); ++x) {
            const bool hole = kept->at(x, y) == background;
            CHECK((creature->at(x, y).a == 0) == hole);
            holes += hole ? 1 : 0;
        }
    }
    CHECK(holes > kept->width());
    CHECK(holes < kept->width() * kept->height());
}

TEST_CASE("mirrored, scaled, cut and put") {
    Picture picture(4, 2, white);
    picture.at(0, 0) = red;
    picture.at(3, 1) = {};

    const Picture mirror = mirrored(picture);
    CHECK(mirror.at(3, 0) == red);
    CHECK(mirror.at(0, 1).a == 0);

    const Picture twice = scaled(picture, 8, 4);
    CHECK(twice.at(1, 1) == red);
    CHECK(twice.at(2, 0) == white);
    CHECK(twice.at(6, 2).a == 0);
    const Picture half = scaled(twice, 4, 2);
    for (int x = 0; x < 4; ++x) {
        CHECK(half.at(x, 0) == picture.at(x, 0));
        CHECK(half.at(x, 1) == picture.at(x, 1));
    }

    const Picture part = cut(picture, {-1, -1, 3, 2});
    CHECK(part.at(0, 0).a == 0);
    CHECK(part.at(1, 1) == red);
    CHECK(part.at(2, 1) == white);

    Picture target(3, 3, yellow);
    put(target, picture, 2, 2);
    CHECK(target.at(2, 2) == red);
    put(target, picture, -3, 0);
    CHECK(target.at(0, 0) == white);
    CHECK(target.at(0, 1) == yellow);  // a transparent pixel changes nothing
}

TEST_CASE("a picture half as large has the mean colours of the visible pixels") {
    Picture picture(4, 2);
    picture.at(0, 0) = {100, 0, 0, 255};
    picture.at(1, 0) = {0, 50, 0, 255};
    picture.at(0, 1) = {0, 0, 200, 0};
    const Picture half = halved(picture);
    CHECK(half.width() == 2);
    CHECK(half.height() == 1);
    const SDL_Color pixel = half.at(0, 0);
    CHECK(pixel.r == 50);
    CHECK(pixel.g == 25);
    CHECK(pixel.b == 0);
    CHECK(pixel.a == 127);
    CHECK(half.at(1, 0).a == 0);
}

TEST_CASE("every pixel of the large picture counts in the small one") {
    Picture picture(5, 3, white);
    picture.at(4, 2) = {255, 255, 0, 255};
    const Picture small = shrunk(picture, 2, 1);
    REQUIRE(small.width() == 2);
    REQUIRE(small.height() == 1);
    CHECK(small.at(0, 0) == white);  // two columns
    const SDL_Color pixel = small.at(1, 0);
    CHECK(pixel.r == 255);
    CHECK(pixel.b == 255 * 8 / 9);  // three columns
    CHECK(pixel.a == 255);
}

TEST_CASE("a picture comes back from a PNG file") {
    Picture picture(3, 2, white);
    picture.at(1, 0) = red;
    picture.at(2, 1) = {10, 20, 30, 40};
    const std::string bytes = to_png(picture);
    CHECK(bytes.starts_with("\x89PNG"));
    const auto copy = read_picture(bytes, Background::Keep);
    REQUIRE(copy);
    REQUIRE(copy->width() == 3);
    REQUIRE(copy->height() == 2);
    for (int y = 0; y < 2; ++y) {
        for (int x = 0; x < 3; ++x) {
            CHECK(copy->at(x, y) == picture.at(x, y));
        }
    }
    CHECK(!read_picture(to_png(Picture{}), Background::Keep));
}

TEST_CASE("the outline replaces the edge of the figure and leaves the edge of the picture") {
    Picture picture(5, 4);
    for (int y = 1; y < 4; ++y) {
        for (int x = 1; x < 4; ++x) {
            picture.at(x, y) = white;
        }
    }
    const Picture result = outlined(picture, red);
    CHECK(result.at(1, 1) == red);
    CHECK(result.at(3, 2) == red);
    CHECK(result.at(2, 2) == white);
    CHECK(result.at(2, 3) == white);  // the figure is cut by the border here
    CHECK(result.at(0, 0).a == 0);
}
