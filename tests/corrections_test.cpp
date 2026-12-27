// The Hunt has three quests, one after another. Without the corrections only the first one can be
// played.
#include <doctest/doctest.h>

#include <algorithm>
#include <memory>
#include <string>
#include <string_view>
#include <vector>

#include "core/game/clock.h"
#include "core/game/examine.h"
#include "core/game/saves.h"
#include "core/game/turn.h"
#include "session.h"

using namespace ors::core;
using namespace ors::tests;

namespace {

struct Hunt {
    FilesInMemory files;
    Session session{files, original_tome("The Hunt")};
    Game& game = session.game;

    Hunt() {
        session.host.answer = Button::Yes;
        session.add_ready_party();
        run(start_tome(game));
        REQUIRE(game.state == Game::State::Playing);
    }

    std::shared_ptr<Encounter> find(std::string_view name) const {
        for (const auto& map : game.area->plot->maps) {
            for (const auto& encounter : map->encounters) {
                if (encounter->name == name) {
                    return encounter;
                }
            }
            for (const auto& theme : map->themes) {
                for (const auto& encounter : theme->encounters) {
                    if (encounter->name == name) {
                        return encounter;
                    }
                }
            }
        }
        FAIL("there is no such encounter: ", std::string(name));
        return nullptr;
    }
    bool is_active(std::string_view name) const { return find(name)->is_active(); }

    void begin_day(int day) {
        session.host.clear();
        game.tome.cycle = day;
        game.tome.turn = 100;
        run(pass_turn(game));
    }
    bool has_heard(std::string_view words) const {
        const auto& dialogs = session.host.dialogs;
        return std::any_of(dialogs.begin(), dialogs.end(), [&](const Dialog& dialog) {
            return dialog.text.text.find(words) != std::string::npos;
        });
    }
    bool has_quest(std::string_view name) const {
        const auto& journals = game.tome.journals;
        return std::any_of(journals.begin(), journals.end(), [&](const auto& journal) {
            return journal->text.find(name) != std::string::npos;
        });
    }
};

}  // namespace

TEST_CASE("every quest of The Hunt begins on its day") {
    Hunt hunt;
    CHECK(hunt.is_active("Bubbling Acid Pool"));
    for (const char* name : {"Darkover Trolls", "Spiders", "Thugs 2", "Hedge Wizard 8", "Hag",
                             "Seer Quest", "Gold Room", "Hedge Wizard 9", "Thugs 3"}) {
        CAPTURE(name);
        CHECK_FALSE(hunt.is_active(name));
    }

    hunt.game.tome.map_y += 1;
    hunt.begin_day(10);
    CHECK(hunt.has_heard("you have been beaten to the Rod of Rulership"));
    CHECK(hunt.game.map->name == "Trapper Jungle");
    CHECK(hunt.game.position() == Point{30, 7});
    CHECK(hunt.has_quest("Blessing of St. Zyrix"));
    CHECK_FALSE(hunt.has_quest("Rod of Rulership"));
    for (const char* name :
         {"Darkover Trolls", "Ummush Skull", "Trollish Word Scroll", "Spiders", "Thugs 2",
          "Big Scorps 2", "Hedge Wizard 2", "Hedge Wizard 4", "Hedge Wizard 6", "Hedge Wizard 8"}) {
        CAPTURE(name);
        CHECK(hunt.is_active(name));
    }
    CHECK_FALSE(hunt.is_active("Bubbling Acid Pool"));
    CHECK_FALSE(hunt.is_active("Interesting Chest"));
    CHECK_FALSE(hunt.is_active("Hag"));

    hunt.begin_day(15);
    CHECK(hunt.has_heard("you have been beaten to the Blessing of St. Zyrix"));
    CHECK(hunt.has_quest("Ancient Coin"));
    CHECK_FALSE(hunt.has_quest("Blessing of St. Zyrix"));
    for (const char* name : {"Hag", "Seer Quest", "Gold Room", "Thugs 3", "Hedge Wizard 3",
                             "Hedge Wizard 5", "Hedge Wizard 7", "Hedge Wizard 9"}) {
        CAPTURE(name);
        CHECK(hunt.is_active(name));
    }
    CHECK_FALSE(hunt.is_active("Darkover Trolls"));
    CHECK_FALSE(hunt.is_active("Ummush Skull"));
    CHECK_FALSE(hunt.is_active("Trollish Word Scroll"));
}

TEST_CASE("the last day of The Hunt lets the party go home") {
    for (const bool has_won : {true, false}) {
        CAPTURE(has_won);
        Hunt hunt;
        if (has_won) {
            hunt.game.tome.factoids.add()->text = "part 3 success";
        }
        hunt.begin_day(21);
        CHECK(hunt.game.map->name == "Twisted Speare Pub");
        REQUIRE(hunt.game.position() == Point{30, 10});
        for (int i = 0; i < 20 && hunt.game.state == Game::State::Playing; ++i) {
            hunt.session.walk_to({18, 10});
        }
        CHECK(hunt.game.state == Game::State::LeftTome);
        CHECK(hunt.has_heard("For your fine work in recovering the ancient coin") == has_won);
        CHECK(hunt.has_heard("Too bad about not solving the last quest") == !has_won);
    }
}

TEST_CASE("the ancient coin counts") {
    Hunt hunt;
    int balls = 0;
    // Both the hag and the seer have one in the script that gives the box away.
    for (const char* name : {"Hag", "Seer Quest"}) {
        for (const auto& give : hunt.find(name)->triggers) {
            for (const ItemPtr& box : give->items) {
                for (const ItemPtr& ball : box->items) {
                    REQUIRE(ball->name == "Oceania Crystal Ball");
                    const auto& script = ball->triggers[0]->statements;
                    CHECK(std::count_if(script.begin(), script.end(), [](const Statement& one) {
                              return one.op() == Op::AddFactoid && one.text == "part 3 success";
                          }) == 1);
                    ++balls;
                }
            }
        }
    }
    CHECK(balls == 2);

    const ItemPtr horn = hunt.find("Horn")->items[0];
    const auto& script = horn->triggers[0]->statements;
    CHECK(std::any_of(script.begin(), script.end(), [](const Statement& one) {
        return one.op() == Op::AddFactoid && one.text == "horn hit";
    }));
}

TEST_CASE("the skull knows the words of the scrolls") {
    std::vector<std::string> scrolls;
    {
        Hunt hunt;
        for (const ItemPtr& scroll : hunt.find("Trollish Word Scroll")->items) {
            const std::string& text = scroll->comments;
            const auto quote = text.find('"');
            if (quote != std::string::npos) {
                scrolls.push_back(text.substr(quote + 1, text.find('"', quote + 1) - quote - 1));
            }
        }
    }
    REQUIRE(scrolls ==
            std::vector<std::string>{"Gruummai", "Catokai", "Tokrinch", "Quapon", "Wulfrak"});

    const auto opens = [](const std::vector<std::string>& words) {
        Hunt hunt;
        auto word = words.begin();
        hunt.session.host.decide = [&](const Dialog& dialog) {
            const bool is_typed = dialog.kind == Dialog::Kind::Text && word != words.end();
            return Answer{.text = is_typed ? *word++ : ""};
        };
        const auto place = hunt.find("Ummush Skull");
        hunt.game.encounter = place;
        run(examine_item(hunt.game, place->items[0], false));
        CHECK(word == words.end());
        return std::any_of(place->items.begin(), place->items.end(),
                           [](const ItemPtr& item) { return item->name == "Stone of Gruumai"; });
    };
    CHECK(opens(scrolls));
    scrolls[0] = "grummai";  // this one opened it in the original
    CHECK(opens(scrolls));
    CHECK_FALSE(opens({"Catokai"}));
}

TEST_CASE("The files of the player are not corrected again") {
    Hunt hunt;
    const auto statements_of_days = [](const Tome& tome) {
        for (const auto& trigger : tome.triggers) {
            if (trigger->name == "Next Act of this Play?") {
                return trigger->statements.size();
            }
        }
        return std::size_t{0};
    };
    const std::size_t count = statements_of_days(hunt.game.tome);
    CHECK(count > 200);
    REQUIRE(keep_copy(hunt.game));
    const auto copy = open_tome(hunt.files, original_tome("The Hunt"));
    CHECK(statements_of_days(*copy) == count);
}
