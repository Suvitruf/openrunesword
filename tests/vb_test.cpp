#include "core/vb.h"

#include <doctest/doctest.h>

using namespace ors::core;

TEST_CASE("CInt sends halves to the even neighbour") {
    CHECK(vb::round(2.5) == 2);
    CHECK(vb::round(3.5) == 4);
    CHECK(vb::round(-0.5) == 0);
    CHECK(vb::round(-1.5) == -2);
    CHECK(vb::round(-2.5) == -2);
    CHECK(vb::round(2.4999) == 2);
    CHECK(vb::round(2.5001) == 3);
    CHECK(vb::round(7) == 7);
}

TEST_CASE("Int rounds down and Fix towards zero") {
    CHECK(vb::floor(-0.5) == -1);
    CHECK(vb::floor(2.9) == 2);
    CHECK(vb::fix(-0.5) == 0);
    CHECK(vb::fix(-2.9) == -2);
    CHECK(vb::fix(2.9) == 2);
}

TEST_CASE("Rnd gives the numbers of VB6") {
    vb::Random random;
    CHECK(random.next() == doctest::Approx(0.7055475));
    CHECK(random.next() == doctest::Approx(0.533424));
    CHECK(random.next() == doctest::Approx(0.5795186));
    CHECK(random.next() == doctest::Approx(0.2895625));

    vb::Random dice;
    CHECK(dice.die(6) == 5);
    CHECK(dice.below(100) == 53);
}

TEST_CASE("Random numbers stay in their range") {
    vb::Random random(12345);
    bool seen[6] = {};
    for (int i = 0; i < 1000; ++i) {
        const int number = random.die(6);
        REQUIRE(number >= 1);
        REQUIRE(number <= 6);
        seen[number - 1] = true;
    }
    for (const bool was_seen : seen) {
        CHECK(was_seen);
    }
}
