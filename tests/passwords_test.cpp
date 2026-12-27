// Passwords of the tomes, typed in windows. The scripts wait for English words, but a player who
// reads the tome in another language knows only the translated ones.
#include <doctest/doctest.h>

#include <algorithm>
#include <format>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include "app/windows/dialog_window.h"
#include "core/game/examine.h"
#include "core/game/travel.h"
#include "running_game.h"

using namespace ors;
using l10n::Language;
using ors::tests::RunningGame;

namespace {

/// The party appears somewhere in a tome.
class Visit : public RunningGame {
public:
    Visit(const char* tome, Language language, core::Destination place)
        : RunningGame(tome, language) {
        skip_introduction();
        begin(core::go_to_map(game(), place));
    }

    /// Runs a rule until it opens a window.
    void begin(core::Task<> rule) {
        rule_ = std::move(rule);
        rule_.start();
        play("wait 2");
    }
    core::Dialog::Kind question() {
        const auto* window = dynamic_cast<app::DialogWindow*>(adventure().windows().top());
        REQUIRE(window != nullptr);
        return window->dialog().kind;
    }
    void type(const std::string& word) {
        REQUIRE(question() == core::Dialog::Kind::Text);
        play(std::format("type {}\nwait 2", word));
        shot("password");
        play("key Return\nwait 2");
    }
    void close_windows() { skip_introduction(); }

    std::shared_ptr<core::Encounter> encounter(std::string_view name) {
        const auto& encounters = game().map->encounters;
        const auto found = std::find_if(encounters.begin(), encounters.end(),
                                        [&](const auto& one) { return one->name == name; });
        REQUIRE(found != encounters.end());
        return *found;
    }

private:
    core::Task<> rule_;
};

core::Task<> examine(core::Game& game, core::ItemPtr item) {
    co_await core::examine_item(game, std::move(item), false);
}

struct Password {
    Language language;
    std::string word;
    bool is_right;
};

}  // namespace

TEST_CASE("the golems of The Land Beyond let the party pass") {
    for (const auto& [language, word, is_right] : std::vector<Password>{
             {Language::English, "neverwinter", true},
             {Language::Russian, "Neverwinter", true},
             {Language::Russian, "Невервинтер", true},
             {Language::Russian, "Мы знаем: НЕВЕРВИНТЕР!", true},
             {Language::Russian, "Зимовье", false},
         }) {
        CAPTURE(word);
        Visit visit("The Land Beyond", language, {.area = 2, .map = 4, .cell = {30, 47}});
        visit.shot("golems");
        visit.play("click 569 278\nwait 2\nkey 1\nwait 2");  // Talk
        visit.type(word);
        visit.shot("golem_answers");
        visit.close_windows();
        CHECK(visit.game().in_combat() == !is_right);
        const auto golems = visit.encounter("The Golems")->creatures.snapshot();
        CHECK(golems.size() == 6);
        for (const core::CreaturePtr& golem : golems) {
            CHECK(golem->is(core::Creature::Friendly) == is_right);
        }
    }
}

TEST_CASE("both altars of The Land Beyond hear the same word") {
    constexpr core::Destination above{.area = 2, .map = 8, .cell = {11, 11}};
    constexpr core::Destination below{.area = 2, .map = 9, .cell = {8, 2}};
    for (const auto& [language, word, is_right] : std::vector<Password>{
             {Language::English, "Nothing", true},
             {Language::Russian, "nothing", true},
             {Language::Russian, "Ничего", true},
             {Language::Russian, "ничто", true},
             {Language::Russian, "Помогите", false},
         }) {
        CAPTURE(word);
        const bool has_moved = is_right;
        Visit down("The Land Beyond", language, above);
        down.type(word);
        down.shot("altar");
        down.close_windows();
        CHECK(down.game().map->index == (has_moved ? below.map : above.map));

        Visit up("The Land Beyond", language, below);
        up.type(word);
        up.close_windows();
        CHECK(up.game().map->index == (has_moved ? above.map : below.map));
    }
}

TEST_CASE("the skull of The Hunt knows the words of the scrolls") {
    using Words = std::vector<std::string>;
    const Words english{"Gruummai", "Catokai", "Tokrinch", "Quapon", "Wulfrak"};
    const Words russian{"Груумай", "Катокай", "Токринч", "Квапон", "Вульфрак"};
    const Words wrong{"Груумай", "Катокай", "Токринч", "Вульфрак"};
    for (const auto& [language, words] : std::vector<std::pair<Language, Words>>{
             {Language::English, english},
             {Language::Russian, english},
             {Language::Russian, russian},
             {Language::Russian, wrong},
         }) {
        CAPTURE(words.front());
        Visit visit("The Hunt", language, {.area = 1, .map = 8, .cell = {2, 12}});
        visit.close_windows();
        const auto place = visit.encounter("Ummush Skull");
        visit.begin(examine(visit.game(), place->items[0]));
        visit.shot("skull");
        if (visit.question() == core::Dialog::Kind::Message) {  // the thing is described
            visit.play("key Return\nwait 2");
        }
        visit.shot("skull_speaks");
        REQUIRE(visit.question() == core::Dialog::Kind::Replies);
        visit.play("key 1\nwait 2");
        for (const std::string& word : words) {
            visit.type(word);
        }
        visit.shot("skull_answers");
        visit.close_windows();
        const auto things = place->items.snapshot();
        const bool has_opened = std::any_of(things.begin(), things.end(), [](const auto& thing) {
            return thing->name == "Stone of Gruumai";
        });
        CHECK(has_opened == (words.size() == 5));
    }
}
