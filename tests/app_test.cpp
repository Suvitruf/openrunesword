// The map, dialogs and the keys. Windows of the game have files of their own.
#include <doctest/doctest.h>

#include <format>
#include <string>
#include <vector>

#include "app/map/geometry.h"
#include "app/ui/action.h"
#include "core/json.h"
#include "core/model/file_format.h"
#include "core/script/grammar.h"
#include "core/script/interpreter.h"
#include "running_game.h"

using namespace ors;
using namespace ors::app;
using core::Point;
using ors::tests::RunningGame;

namespace {

SDL_KeyboardEvent pressed_key(SDL_Keycode key, SDL_Scancode scancode) {
    SDL_KeyboardEvent event{};
    event.type = SDL_EVENT_KEY_DOWN;
    event.key = key;
    event.scancode = scancode;
    event.down = true;
    return event;
}

}  // namespace

TEST_CASE("every cell of a map is found by the points of its floor") {
    for (int x = 0; x < 64; ++x) {
        for (int y = 0; y < 64; ++y) {
            const SDL_FPoint corner = floor_position({x, y});
            const SDL_FPoint middle{corner.x + cell_width / 2, corner.y + cell_height / 2};
            const bool all_inside =
                cell_at(middle) == Point{x, y} &&
                cell_at({middle.x - cell_width / 2 + 1, middle.y}) == Point{x, y} &&
                cell_at({middle.x + cell_width / 2 - 1, middle.y}) == Point{x, y} &&
                cell_at({middle.x, middle.y - cell_height / 2 + 1}) == Point{x, y} &&
                cell_at({middle.x, middle.y + cell_height / 2 - 1}) == Point{x, y};
            const bool neighbours_differ =
                cell_at({middle.x + cell_width / 2, middle.y + cell_height / 2 - 1}) ==
                    Point{x, y + 1} &&
                cell_at({middle.x + cell_width / 2, middle.y - cell_height / 2 + 1}) ==
                    Point{x + 1, y};
            if (!all_inside || !neighbours_differ) {
                FAIL_CHECK("cell " << x << ", " << y);
            }
        }
    }
}

TEST_CASE("real time stops while a window is open") {
    RunningGame running("The Ninth Mirror");
    running.skip_introduction();
    core::Game& game = running.game();
    const auto ticks_in_a_second = [&] {
        const int before = game.globals.ticks;
        running.play("wait 60");
        return game.globals.ticks - before;
    };
    CHECK(ticks_in_a_second() == 10);
    running.play("key i\nwait 3");
    REQUIRE(running.window_is_open());
    CHECK(ticks_in_a_second() == 0);
    running.play("key Escape\nwait 3");
    REQUIRE_FALSE(running.window_is_open());
    CHECK(ticks_in_a_second() == 10);

    // The party goes on, and so does the player who looks at another part of the map.
    const Point view{game.map->left, game.map->top};
    running.play("key shift+Up\nkey shift+Up\nwait 30");
    CHECK(ticks_in_a_second() == 10);
    CHECK(Point{game.map->left, game.map->top} != view);

    // A script may do anything, for example show a window.
    core::Trigger& trigger = *game.tome.triggers.add();
    trigger.type = static_cast<int>(core::Event::OnRealTime);
    trigger.turns = 1;
    trigger.statements.push_back(
        core::script::parse({.trigger = &trigger}, "DialogShow \"DM\" Normal Says \"Boo!\"")
            .statement);
    running.play("wait 12");
    CHECK(running.window_is_open());
    running.play("key Return\nwait 12");
    CHECK_FALSE(running.window_is_open());
}

TEST_CASE("hot keys work in the Russian layout") {
    // A browser reports Cyrillic letters, SDL for desktops already Latin ones.
    constexpr SDL_Keycode cyrillic_o = 0x43E;  // on the key J
    const Key key{latin_key(pressed_key(cyrillic_o, SDL_SCANCODE_J))};
    CHECK(action_for(key) == Action::Journal);
    CHECK(action_for({latin_key(pressed_key(SDLK_J, SDL_SCANCODE_J))}) == Action::Journal);
    // The French layout has other letters on the same keys, the letter counts.
    CHECK(action_for({latin_key(pressed_key(SDLK_S, SDL_SCANCODE_Q))}) == Action::Search);
    CHECK(action_for({SDLK_S, true}) == Action::Save);
    CHECK(action_for({SDLK_UP, false, true}) == Action::ScrollUp);
}

TEST_CASE("a click that is shorter than a frame is not lost") {
    InputQueue queue;
    SDL_Event event{};
    event.type = SDL_EVENT_MOUSE_BUTTON_DOWN;
    event.button.button = SDL_BUTTON_LEFT;
    event.button.down = true;
    event.button.x = 5;
    queue.add(event);
    event.type = SDL_EVENT_MOUSE_BUTTON_UP;
    event.button.down = false;
    queue.add(event);
    Input input = queue.next_frame();
    CHECK((input.pressed && input.held && !input.released && input.mouse.x == 5));
    input = queue.next_frame();
    CHECK((!input.pressed && !input.held && input.released));
    input = queue.next_frame();
    CHECK((!input.pressed && !input.held && !input.released));
}

TEST_CASE("a click belongs to the place where it was made") {
    InputQueue queue;
    const auto add = [&](SDL_EventType type, float x, SDL_MouseID which) {
        SDL_Event event{};
        event.type = type;
        if (type == SDL_EVENT_MOUSE_MOTION) {
            event.motion.x = x;
            event.motion.which = which;
        } else {
            event.button.button = SDL_BUTTON_LEFT;
            event.button.down = type == SDL_EVENT_MOUSE_BUTTON_DOWN;
            event.button.x = x;
            event.button.which = which;
        }
        queue.add(event);
    };
    constexpr SDL_MouseID mouse = 1;
    // All of this comes between two frames.
    add(SDL_EVENT_MOUSE_BUTTON_DOWN, 10, mouse);
    add(SDL_EVENT_MOUSE_MOTION, 20, mouse);
    add(SDL_EVENT_MOUSE_BUTTON_UP, 30, mouse);
    add(SDL_EVENT_MOUSE_MOTION, 40, mouse);
    Input input = queue.next_frame();
    CHECK((input.pressed && input.mouse.x == 10));
    input = queue.next_frame();
    CHECK((input.released && input.mouse.x == 30));
    CHECK(queue.next_frame().mouse.x == 40);
}

TEST_CASE("a mouse that has left the window points at nothing") {
    InputQueue queue;
    SDL_Event event{};
    event.type = SDL_EVENT_MOUSE_MOTION;
    event.motion.x = 1;  // the left edge, the map goes after the mouse
    event.motion.y = 100;
    queue.add(event);
    CHECK(queue.next_frame().mouse.x == 1);
    event = {};
    event.type = SDL_EVENT_WINDOW_MOUSE_LEAVE;
    queue.add(event);
    CHECK(queue.next_frame().mouse.x < 0);

    // A browser says that at the beginning, although a phone has no mouse.
    InputQueue phone(Device::Finger);
    phone.add(event);
    CHECK(phone.next_frame().by_finger());
}

TEST_CASE("a mistake in a script of the robot is noticed") {
    Robot robot;
    CHECK_FALSE(robot.add("dance"));
    CHECK_FALSE(robot.add("wait 1\nclick here"));
    CHECK_FALSE(robot.add("key nothing"));
    CHECK_FALSE(robot.next());
    CHECK(robot.add("# nothing\n\nkey ctrl+s\nclick 1 2"));
    CHECK(robot.add("wait 1"));
    float mouse = 0;
    while (const auto frame = robot.next()) {
        mouse = frame->input.mouse.x;
    }
    CHECK(mouse == 1);  // it stays there
}

TEST_CASE("a picture of the screen does not change the course of a script") {
    Robot robot;
    REQUIRE(robot.add("wait 2\nshot a.png\nkey s\nshot b.png\nshot c.png"));
    std::vector<std::string> pictures;
    while (const auto frame = robot.next()) {
        pictures.push_back(frame->screenshot);
    }
    // Two frames of waiting, two for the key, and one because a frame has only one picture.
    CHECK(pictures == std::vector<std::string>{"", "a.png", "", "b.png", "c.png"});
}

TEST_CASE("a tome begins with a party that suits it") {
    RunningGame running("The Ninth Mirror", l10n::Language::Russian);
    const core::Tome& tome = running.game().tome;
    CHECK(tome.creatures.size() == 7);
    for (const auto& member : tome.creatures) {
        CHECK(member->level == 3);
        CHECK(member->item_in_hand()->name != "Hand");
    }
    running.skip_introduction();
    running.shot("ready_party");
}

TEST_CASE("the party goes where the player clicks and where the arrows point") {
    RunningGame running("The Hunt");
    running.skip_introduction();
    core::Game& game = running.game();
    game.tome.triggers.clear();  // the members of the party like to talk
    const Point start = game.position();

    running.click_cell({start.x, start.y + 3});
    running.play("wait 60");
    CHECK(game.position() == Point{start.x, start.y + 3});
    CHECK_FALSE(game.walk.moving);

    running.play("key Up\nwait 20");
    CHECK(game.position() == Point{start.x, start.y + 2});
    running.play("key Down\nwait 20\nkey Right\nwait 20\nkey Left\nwait 20");
    CHECK(game.position() == Point{start.x, start.y + 3});

    // Two quick taps are two steps.
    running.play("key Up\nwait 3\nkey Up\nwait 40");
    CHECK(game.position() == Point{start.x, start.y + 1});
}

TEST_CASE("the player looks around and does not lose the party") {
    RunningGame running("The Land Beyond");
    running.skip_introduction();
    core::Game& game = running.game();
    const int left = game.map->left;
    running.play("key shift+Right\nkey shift+Right");
    CHECK(game.map->left == left + 2);
    for (int i = 0; i < 50; ++i) {
        running.play("key shift+Right");
    }
    CHECK(game.map->left < left + 12);
    // The edge of the screen does the same.
    const int far_left = game.map->left;
    running.play("move 1 200\nwait 30");
    CHECK(game.map->left < far_left);
}

TEST_CASE("an exit asks first") {
    RunningGame running("The Hunt");
    running.skip_introduction();
    core::Game& game = running.game();
    const Point start = game.position();
    running.play("key Down\nwait 20\nkey Up\nwait 20");
    REQUIRE(game.position() == start);
    REQUIRE(running.window_is_open());

    // Clicks on the map do not reach it now.
    running.play("click 464 40\nwait 20");
    CHECK(game.position() == start);
    CHECK(running.window_is_open());

    SUBCASE("No is the right button") {
        running.play("click 565 278\nwait 5");
        CHECK_FALSE(running.window_is_open());
        CHECK(game.state == core::Game::State::Playing);
    }
    SUBCASE("Enter presses the left one, and it is Yes") {
        running.play("key Return\nwait 5");
        CHECK(running.lobby() != nullptr);
    }
}

TEST_CASE("the introduction of a tome is shown by its scripts") {
    RunningGame running("The Ninth Mirror");
    CHECK(running.window_is_open());
    CHECK(running.game().state == core::Game::State::Playing);
    running.shot("scene");
    for (int i = 0; i < 5; ++i) {
        CHECK(running.window_is_open());
        running.play("click 400 300\nwait 5");
    }
    CHECK_FALSE(running.window_is_open());
}

TEST_CASE("a reply is chosen with the mouse or the keys") {
    RunningGame running("The Hunt", l10n::Language::Russian);
    core::Dialog dialog;
    dialog.kind = core::Dialog::Kind::Replies;
    dialog.speaker = running.game().active;
    dialog.text = core::Message::from_tome("The guard looks at you. What do you say?");
    for (const char* reply :
         {"Nothing.", "Good morning!", "Out of my way or you will regret it."}) {
        dialog.replies.push_back(core::Message::from_tome(reply));
    }
    const auto answer_after = [&](const char* script) {
        auto task = running.start(running.adventure().show(dialog));
        running.play(script);
        REQUIRE(task.done());
        return task.result().reply;
    };
    CHECK(answer_after("key 2\nwait 2") == 1);
    CHECK(answer_after("key Down\nkey Down\nkey Down\nkey Up\nkey Return\nwait 2") == 1);
    CHECK(answer_after("key Return\nwait 2") == 0);

    auto task = running.start(running.adventure().show(dialog));
    running.play("move 300 255\nwait 2");
    running.shot("replies");
    running.play("key Escape\nkey 7\nwait 2");
    CHECK_FALSE(task.done());
    running.play("click 300 255\nwait 2");
    REQUIRE(task.done());
    CHECK(task.result().reply == 1);
}

TEST_CASE("the player types letters of any alphabet") {
    RunningGame running("The Hunt", l10n::Language::Russian);
    core::Dialog dialog;
    dialog.kind = core::Dialog::Kind::Text;
    dialog.text = core::Message::from_tome("What is the word?");
    auto task = running.start(running.adventure().show(dialog));
    running.play("type Ёжик 7\ntype <>|\nkey Backspace\nkey Backspace\ntype и\nwait 2");
    running.shot("text");
    running.play("key Return\nwait 2");
    REQUIRE(task.done());
    CHECK(task.result().text == "Ёжики");
}

TEST_CASE("dice roll before the player can go on") {
    RunningGame running("The Hunt");
    core::Dialog dialog;
    dialog.kind = core::Dialog::Kind::Dice;
    dialog.text = core::Message::from_tome("Roll against your fate.");
    dialog.buttons = {core::Button::Ok};
    dialog.die_sides = 6;
    dialog.dice = {1, 6, 3};
    auto task = running.start(running.adventure().show(dialog));
    running.play("key Return\nwait 2");
    CHECK_FALSE(task.done());
    running.play("wait 60");
    running.shot("dice");
    running.play("key Return\nwait 2");
    CHECK(task.done());
}

TEST_CASE("a creature or an item is chosen from a list") {
    RunningGame running("The Hunt", l10n::Language::Russian);
    const auto& party = running.game().tome.creatures;
    auto creature = running.start(
        running.adventure().choose_creature({party[0], party[1], party[2], party[3]}));
    running.play("key Down\nwait 2");
    running.shot("choose_creature");
    running.play("key Return\nwait 2");
    REQUIRE(creature.done());
    CHECK(creature.result() == party[1]);

    creature = running.start(running.adventure().choose_creature({party[0], party[1]}));
    running.play("key Escape\nwait 2");
    REQUIRE(creature.done());
    CHECK(creature.result() == nullptr);

    std::vector<core::ItemPtr> items;
    for (const char* name : {"Torch", "Long Sword", "Rope"}) {
        items.push_back(std::make_shared<core::Item>());
        items.back()->name = name;
        items.back()->picture = "sword.bmp";
    }
    auto item = running.start(running.adventure().choose_item(items));
    running.play("click 300 150\nwait 2");
    running.shot("choose_item");
    running.play("key Return\nwait 2");
    REQUIRE(item.done());
    CHECK(item.result() == items[1]);
}

TEST_CASE("Ctrl + D shows what the scripts do, Halt hides it again") {
    RunningGame running("The Ninth Mirror");
    running.skip_introduction();
    running.play("key ctrl+d\nwait 2");
    const auto trigger = running.game().tome.triggers[0];
    auto task = running.start(
        core::fire_trigger(running.game(), core::triggers_of(running.game().tome), trigger));
    for (int i = 0; i < 20 && !task.done(); ++i) {
        running.play("wait 2");
        running.shot("trace");
        running.play("key Return\nwait 5");
    }
    CHECK(task.done());

    auto trace = running.start(running.adventure().show_trace("Title", {"One", "Two"}));
    running.play("key Escape\nwait 5");
    REQUIRE(trace.done());
    CHECK_FALSE(trace.result());
}

TEST_CASE("every word fits into its button") {
    for (const l10n::Language language : l10n::all_languages) {
        RunningGame running("", language);
        const auto file =
            engine::read_asset(std::format("l10n/{}.json", l10n::language_code(language)));
        REQUIRE(file);
        const core::Json phrases = core::parse_json(*file);
        for (const auto& [key, phrase] : phrases.items()) {
            if (key.starts_with("button.")) {
                CAPTURE(key);
                CHECK(running.text_width(app::styles::title, phrase.get<std::string>()) <=
                      app::Ui::button_width);
            }
        }
    }
}

TEST_CASE("the language does not change the game") {
    const auto play = [](l10n::Language language) {
        RunningGame running("The Ninth Mirror", language);
        running.skip_introduction();
        for (int i = 0; i < 3; ++i) {
            running.play("key Up\nwait 20\nkey Up\nwait 20\nkey Right\nwait 20");
            running.skip_introduction();
        }
        return core::to_bytes(running.game().tome);
    };
    const std::string english = play(l10n::Language::English);
    CHECK(english.size() > 1000);
    CHECK(english == play(l10n::Language::Russian));
}

TEST_CASE("brief words do not stop the game") {
    RunningGame running("The Hunt");
    running.skip_introduction();
    core::Game& game = running.game();
    const Point start = game.position();
    for (const char* text : {"Look, a road!", "It is a long one."}) {
        running.adventure().show_brief(game.active, core::Message::from_tome(text));
    }
    running.play("key Down\nwait 20");
    running.shot("brief");
    CHECK(game.position() == Point{start.x, start.y + 1});
    CHECK_FALSE(running.window_is_open());
}

TEST_CASE("the journal lies on the map, and the party can walk meanwhile") {
    RunningGame running("The Ninth Mirror", l10n::Language::Russian);
    running.skip_introduction();
    core::Game& game = running.game();
    game.tome.journals.add()->text = "The first entry.";
    game.tome.journals.add()->text =
        "Quest|Find Holy Sword|Located somewhere in the Cave of Wonders is this magic item.";
    game.tome.journals.add()->text = "The second entry.";
    running.play("key J\nwait 3");
    running.shot("journal_entries");
    running.play("key PageDown\nwait 2");
    running.shot("journal_second");
    running.play("click 400 102\nwait 3");
    running.shot("journal_quests");
    running.play("click 500 102\nwait 3");
    running.shot("journal_map");

    const core::Point start = game.position();
    running.play("click 464 200\nwait 30");  // on the small map
    CHECK(game.position() == start);
    CHECK_FALSE(game.walk.moving);
    running.play("drag 400 200 460 260\nwait 3");
    running.shot("journal_map_moved");
    running.play("drag 400 60 700 60\nwait 3");
    running.shot("journal_moved");
    for (const char* key : {"Left", "Right", "Up", "Down"}) {
        if (game.position() == start) {
            running.play(std::format("key {}\nwait 30", key));
        }
    }
    CHECK(game.position() != start);
    running.shot("journal_walk");
    running.play("key Escape\nwait 3");
    running.shot("journal_closed");
}
