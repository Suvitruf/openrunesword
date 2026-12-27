// A player with a mouse and keys, in the windows of the game.
#pragma once

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <format>
#include <optional>
#include <set>
#include <sstream>
#include <string>
#include <vector>

#include "app/map/geometry.h"
#include "app/windows/choice_window.h"
#include "app/windows/dialog_parts.h"
#include "app/windows/dialog_window.h"
#include "app/windows/items_window.h"
#include "app/windows/menu_window.h"
#include "app/windows/movie_window.h"
#include "app/windows/saves_window.h"
#include "app/windows/scene_window.h"
#include "app/windows/shop_window.h"
#include "app/windows/skills_window.h"
#include "app/windows/talk_window.h"
#include "app/windows/tome_menu.h"
#include "core/game/battle_moves.h"
#include "core/game/battlefield.h"
#include "core/game/path.h"
#include "core/game/skills.h"
#include "core/game/tome_wizard.h"
#include "core/game/trade.h"
#include "data_files.h"
#include "engine/storage.h"
#include "player.h"
#include "route.h"
#include "running_game.h"
#include "session.h"

namespace ors::tests {

/// ORS_WINDOW=1280x800 in the environment is stronger than the usual size.
inline SDL_Point size_or(SDL_Point usual) {
    if (const char* const wanted = SDL_getenv("ORS_WINDOW")) {
        REQUIRE(SDL_sscanf(wanted, "%dx%d", &usual.x, &usual.y) == 2);
    }
    return usual;
}

/// ORS_LANG=ru in the environment: the windows have other texts, and other sizes because of them.
inline l10n::Language language_of_player() {
    const char* const wanted = SDL_getenv("ORS_LANG");
    const auto language = l10n::find_language(wanted != nullptr ? wanted : "en");
    REQUIRE(language);
    return *language;
}

class MousePlayer : public Player {
public:
    /// Begins the tome with the ready characters.
    explicit MousePlayer(const char* tome, std::uint32_t seed = 1)
        : MousePlayer(tome, seed, SDL_Point{}) {
        settle();
        choose_fast_battles();
    }
    /// The same, but the tome is a new one from the first row of the list.
    explicit MousePlayer(const NewTome& order, std::uint32_t seed = 1)
        : MousePlayer("", seed, SDL_Point{}, order.world) {
        begin_new_tome(order);
        choose_fast_battles();
    }

    ~MousePlayer() override {
        // In another language nothing should be left in English.
        for (const std::string& text : running_.ui().texts.untranslated()) {
            FAIL_CHECK(text);
        }
        // Everything that it has done, the robot can repeat that.
        if (const char* const file = SDL_getenv("ORS_RECORD")) {
            CHECK(engine::write_file(file, running_.script()));
        }
    }
    MousePlayer(const MousePlayer&) = delete;
    MousePlayer& operator=(const MousePlayer&) = delete;

    core::PlayerFiles& files() { return running_.player_files(); }

    core::Game::State state() override {
        using State = core::Game::State;
        return running_.lobby() == nullptr ? game().state
               : somebody_lives_           ? State::LeftTome
                                           : State::PartyDied;
    }
    core::Game& game() override { return running_.game(); }

    /// Goes as far as the player can see.
    void walk(core::Point cell) override {
        leave_talk();
        const std::vector<core::Point> path = core::find_path(*game().map, game().position(), cell);
        const core::Point goal = cell;
        for (const core::Point& step : path) {
            if (!is_in_view(step)) {
                break;
            }
            if (step == goal || step == path.front() || !is_exit(*game().map, step)) {
                cell = step;
            }
        }
        while (running_.adventure().screen().map_view().cell_under(point_of(cell)) != cell) {
            running_.play("wait 1");  // the view glides
        }
        click(point_of(cell));
        close_windows();
    }

    void open_door() override {
        leave_talk();
        command("o", "button.open");
        close_windows();
    }

    void search(const std::vector<std::string>& wanted) override {
        leave_talk();
        command("s", "button.search");
        for (const std::string& name : wanted) {
            if (items_window() != nullptr) {
                take(name);
            }
        }
        close_windows();
    }

    void choose(core::CreaturePtr member) override {
        for (int i = 0; game().active != member; ++i) {
            REQUIRE(i < 10);
            leave_talk();
            const auto place = place_of(member);
            click(place ? *place : arrow_to(*member));
            settle();
        }
    }

    void talk(const std::string& partner, const std::vector<std::string>& topics,
              const Trader& trader) override {
        CAPTURE(partner);
        if (talk_window() == nullptr) {
            command("t", "button.talk");
        }
        speak_to(partner);
        for (const std::string& topic : topics) {
            REQUIRE(talk_window() != nullptr);
            CHECK(talk_window()->talk().partner->name == partner);
            say(find_topic(talk_window()->talk(), topic));
            trade(trader);
        }
        close_windows();
    }

    void use(const std::string& thing, core::CreaturePtr target) override {
        open_bag();
        right_click(show(take_out(thing), List::Bag));
        settle();  // the first button is "Use"
        // Some potions are only for the owner in a battle. A companion who does not obey the player
        // chooses without asking.
        if (target && has_to_choose()) {
            point_at(target);
        }
        close_windows();
    }

    void combine(const std::string& thing, const std::string& onto) override {
        open_bag();
        take_out(thing);
        take_out(onto);
        drag(show(find_in_bag(game().active->items, thing), List::Bag),
             show(find_in_bag(game().active->items, onto), List::Bag));
        close_windows();
    }

    void bash(const std::string& chest) override {
        open_bag();
        look_at(find_in_bag(game().active->items, chest), List::Bag);
        close_windows();
    }

    void put_on(const std::string& thing) override {
        open_bag();
        const core::ItemPtr item = take_out(thing);
        CAPTURE(thing);
        constexpr int hand = 33;
        drag(show(item, List::Bag), middle_of(List::Worn, hand));
        CHECK(item->is_ready());
        close_windows();
    }

    void take_off(const std::string& thing) override {
        open_bag();
        const core::ItemPtr item = game().active->item_in_hand();
        CHECK(is_called(*item, thing));
        drag(show(item, List::Worn), free_place());
        CHECK_FALSE(item->is_ready());
        close_windows();
    }

    void give(const std::string& thing, core::CreaturePtr receiver) override {
        while (std::abs(number_of(*receiver) - number_of(*game().active)) >= places) {
            // They cannot see each other, somebody between them has to help.
            if (!pass_on(thing, *receiver)) {
                return;
            }
        }
        for (int i = 0; !place_of(receiver); ++i) {
            REQUIRE(i < 10);
            click(arrow_to(*receiver));
            settle();
        }
        open_bag();
        const core::ItemPtr item = take_out(thing);
        drag(show(item, List::Bag), *place_of(receiver));
        close_windows();
    }

    void use_skill(const std::string& name, core::CreaturePtr target) override {
        choose_skill(name);
        command("Return", "button.use");
        if (target && has_to_choose()) {
            point_at(target);
        }
        close_windows();
    }

    void raise_skill(const std::string& name) override {
        choose_skill(name);
        push("button.raise");
        close_windows();
    }

    void camp() override {
        leave_talk();
        command("c", "button.camp");
        close_windows();
    }

    void hurry() override {
        CHECK_FALSE(running_.settings().fast_move);
        open_menu();
        push("menu.options");
        settle();
        choose_row(11);  // the list goes there
        push("fast_move");
        close_windows();
        CHECK(running_.settings().fast_move);
    }

    void attack(core::CreaturePtr enemy) override {
        if (const auto point = find_or_comrade(enemy)) {
            click(*point);
            close_windows();
        }
    }
    void defend() override {
        command("d", "button.defend");
        close_windows();
    }

    void save() override {
        open_menu();
        push("menu.save_tome");
        settle();
        command("Return", "button.save");
        close_windows();
    }
    void load() override {
        if (running_.lobby() == nullptr) {
            open_menu();
        }
        running_.play("wait 1");  // the menu may be new
        push(running_.lobby() == nullptr ? "menu.load_tome" : "menu.saved_tomes");
        settle();
        REQUIRE(dynamic_cast<app::SavesWindow*>(windows().top()) != nullptr);
        command("Return", "button.play");
        REQUIRE(running_.lobby() == nullptr);
        CHECK(windows().empty());
        somebody_lives_ = true;
        running_.play("wait 1");  // a press in the first frame is not for the new windows yet
    }

protected:
    /// Does not play yet.
    MousePlayer(const char* tome, std::uint32_t seed, SDL_Point window_size,
                std::string_view world = {})
        : running_(tome, language_of_player(), seed, size_or(window_size),
                   core::is_community(tome) || core::is_community(world) ? community_data().string()
                                                                         : std::string()) {}

    // ----------------------------------------------- What a player without a mouse does otherwise

    /// The key and the button do the same.
    virtual void command(const char* key, const char* /*button*/) { press(key); }
    virtual void click(SDL_FPoint point) { mouse("click", point); }
    virtual void right_click(SDL_FPoint point) { mouse("right", point); }
    /// Only looks at what is there.
    virtual void point(SDL_FPoint place) { mouse("move", place); }
    virtual void drag(SDL_FPoint from, SDL_FPoint to) {
        running_.play(std::format("drag {} {} {} {}", from.x, from.y, to.x, to.y));
        settle();
    }
    /// A row of a list, they count from 0. The window of a shop has two lists.
    enum class Column { Only, Left, Right };
    virtual void choose_row(int row, Column column = Column::Only) {
        if (column != Column::Only) {
            press(column == Column::Left ? "Left" : "Right");
        }
        press("Home");
        for (int i = 0; i < row; ++i) {
            press("Down");
        }
    }
    virtual void leave_window() { press("Escape"); }
    /// Goes on after a scene or a film.
    virtual void turn_page() { running_.play("key Return"); }
    /// Something may still move although the game waits for the player.
    virtual void come_to_rest() {}
    virtual void answer(const core::Dialog& dialog) {
        const core::Answer answer = answer_to(dialog);
        if (answer.button != dialog.buttons.front()) {
            push(app::button_phrase(answer.button));
            return;
        }
        if (dialog.kind == core::Dialog::Kind::Text && !answer.text.empty()) {
            running_.play("type " + answer.text);
        } else if (answer.reply > 0) {
            running_.play(std::format("key {}", answer.reply + 1));
        }
        running_.play("key Return");
    }

    /// The robot has done nothing else.
    void check_commands(const std::set<std::string>& known) {
        std::set<std::string> commands;
        std::istringstream script(running_.script());
        for (std::string line; std::getline(script, line);) {
            commands.insert(line.substr(0, line.find(' ')));
        }
        for (const std::string& command : commands) {
            CAPTURE(command);
            CHECK(known.contains(command));
        }
    }

    /// The button, a row or something else that has a name, see app::Ui::Target.
    void push(std::string_view name) {
        CAPTURE(name);
        const auto place = running_.place_of(name);
        REQUIRE(place);
        click(*place);
    }

    /// The menu of the game is open.
    void begin_new_tome(const NewTome& order) {
        const auto middle = [](float x, float y) {
            const SDL_FRect area = app::tome_menu::at(x, y, 0, 0);
            return SDL_FPoint{area.x, area.y};
        };
        const auto mark = [&](float x, float step, float y, int number) {
            click(middle(x + step * static_cast<float>(number), y));
        };
        running_.play("wait 1");
        push("menu.new_tome");
        settle();
        while (core::is_community(order.world) && running_.settings().world != order.world) {
            push("button.world");
            settle();
        }
        for (const core::TomeFile& story :
             core::list_stories(files_for(order.world), world_in(order.world))) {
            if (story.tome->name == order.story) {
                break;
            }
            push("wizard.story");
        }
        mark(356, 55, 123, order.wish.party);
        mark(356, 55, 189, order.wish.level);
        mark(344, 60, 303, order.wish.size);
        push("button.play");
        settle();
        push("button.add_ready");
        push("button.play");
        settle();
    }

    /// It would take too much time to look at every die and to listen to the music.
    void choose_fast_battles() {
        running_.play("wait 1");  // a press in the first frame is not for the new windows yet
        open_menu();
        push("menu.options");
        settle();
        push("music");
        choose_row(4);
        for (int i = running_.settings().speed; i < app::Settings::fastest; ++i) {
            push("button.faster");
        }
        push("show_dice");
        close_windows();
        CHECK_FALSE(running_.settings().music);
        CHECK(running_.settings().speed == app::Settings::fastest);
        CHECK_FALSE(running_.settings().show_dice);
    }

    /// Reads and answers everything until the player can act.
    void settle() {
        constexpr int longest = 100'000;
        for (int i = 0; i < longest; ++i) {
            if (running_.lobby() == nullptr) {
                const auto& party = game().tome.creatures;
                somebody_lives_ =
                    std::any_of(party.begin(), party.end(),
                                [](const core::CreaturePtr& member) { return member->is_alive(); });
            }
            const app::Window* const top = windows().top();
            if (const auto* const window = dynamic_cast<const app::DialogWindow*>(top)) {
                answer(window->dialog());
            } else if (dynamic_cast<const app::MovieWindow*>(top) != nullptr ||
                       dynamic_cast<const app::SceneWindow*>(top) != nullptr) {
                turn_page();
            } else if (waits()) {
                come_to_rest();
                return;
            } else {
                running_.play("wait 1");
            }
        }
        FAIL("the game does not wait for the player");
    }

    RunningGame running_;
    bool somebody_lives_ = true;

private:
    using List = core::ItemList;
    static constexpr int places = 5;

    // ------------------------------------------------------------------------------- Windows

    const app::WindowStack& windows() {
        return running_.lobby() != nullptr ? running_.lobby()->windows()
                                           : running_.adventure().windows();
    }
    /// Null if it is not open.
    app::ItemsWindow* items_window() { return dynamic_cast<app::ItemsWindow*>(windows().top()); }

    /// The game does nothing until the player does something.
    bool waits() {
        if (const app::Window* const top = windows().top()) {
            return !top->is_busy();
        }
        if (running_.lobby() != nullptr) {
            return false;  // the party has just died, the menu opens in the next frame
        }
        app::AdventureScreen& screen = running_.adventure().screen();
        return screen.battle_view().is_waiting() && !screen.has_command() && !game().walk.moving;
    }

    /// The game itself opens one after a battle: it shows what lies around. A partner who insists
    /// on the talk stays, the party may have come for that.
    void close_windows() {
        settle();
        for (int i = 0; state() == core::Game::State::Playing && !windows().empty(); ++i) {
            if (has_to_talk()) {
                return;
            }
            REQUIRE(i < 100);
            leave_window();
        }
    }
    /// Before the party does something else.
    void leave_talk() {
        for (int i = 0; state() == core::Game::State::Playing && has_to_talk(); ++i) {
            REQUIRE(i < 100);
            const core::TopicPtr farewell = find_farewell(talk_window()->talk());
            REQUIRE(farewell);
            say(farewell);
            close_windows();
        }
    }

    void press(const std::string& key) {
        running_.play("key " + key);
        settle();
    }
    void mouse(const char* command, SDL_FPoint point) {
        running_.play(std::format("{} {} {}", command, point.x, point.y));
    }

    // ---------------------------------------------------------------------------------- Menu

    void open_menu() {
        leave_talk();
        click({16, 484});
        settle();
        REQUIRE(dynamic_cast<app::MenuWindow*>(windows().top()) != nullptr);
    }
    // --------------------------------------------------------------- The map and the party

    /// The middle of the cell on the screen.
    SDL_FPoint point_of(core::Point cell) {
        const core::Map& map = *game().map;
        const SDL_FPoint corner = app::floor_position({map.left, map.top});
        const SDL_FPoint floor = app::floor_position(cell);
        return {app::MapView::area.x + floor.x - corner.x + app::cell_width / 2,
                app::MapView::area.y + floor.y - corner.y + app::cell_height / 2};
    }
    bool is_in_view(core::Point cell) {
        constexpr SDL_FRect area = app::MapView::area;
        constexpr float margin = 10;
        const SDL_FPoint point = point_of(cell);
        return point.x > area.x + margin && point.x < area.x + area.w - margin &&
               point.y > area.y + margin && point.y < area.y + area.h - margin;
    }

    int number_of(const core::Creature& member) {
        const auto& party = game().tome.creatures;
        const auto found = std::find_if(party.begin(), party.end(),
                                        [&](const auto& one) { return one.get() == &member; });
        return static_cast<int>(found - party.begin());
    }
    /// The portrait. Nothing if the row has to be moved.
    std::optional<SDL_FPoint> place_of(const core::CreaturePtr& member) {
        return running_.place_of(std::format("member {}", number_of(*member)));
    }
    SDL_FPoint arrow_to(const core::Creature& member) {
        const bool is_left = number_of(member) < number_of(*game().active);
        return {is_left ? 95.0F : 705.0F, 542};
    }

    /// Gives the thing to somebody who stands nearer to the receiver and can carry it.
    bool pass_on(const std::string& thing, const core::Creature& receiver) {
        const core::CreaturePtr giver = game().active;
        for (const core::CreaturePtr& member : game().tome.creatures.snapshot()) {
            const int way = std::abs(number_of(*member) - number_of(receiver));
            if (way < places && std::abs(number_of(*member) - number_of(*giver)) < places &&
                member->is_alive() && member != giver) {
                give(thing, member);
                if (find_in_bag(member->items, thing)) {
                    choose(member);
                    return true;
                }
            }
        }
        return false;
    }

    // -------------------------------------------------------------------------------- Battles

    /// Points at the creature. Nothing if others hide it.
    std::optional<SDL_FPoint> find(const core::CreaturePtr& creature) {
        const SDL_FRect cell = app::FieldView::cell_area(core::cell_of(*creature));
        for (float up = 12; up < 100; up += 6) {
            for (const float right : {24.0F, 12.0F, 36.0F, 3.0F, 45.0F}) {
                const SDL_FPoint place{cell.x + right, cell.y + cell.h - up};
                point(place);
                if (field().target() == creature) {
                    return place;
                }
            }
        }
        return std::nullopt;
    }

    /// Others can hide this one completely, then somebody of the same side has to do.
    std::optional<SDL_FPoint> find_or_comrade(const core::CreaturePtr& creature) {
        std::optional<SDL_FPoint> point = find(creature);
        for (const core::Fighter& fighter : game().battle->fighters) {
            const core::CreaturePtr& other = fighter.creature;
            if (!point && other->is_alive() && !core::are_enemies(*creature, *other)) {
                point = find(other);
            }
        }
        return point;
    }

    bool is_fighting() { return state() == core::Game::State::Playing && game().in_combat(); }
    app::BattleView& field() { return running_.adventure().screen().battle_view(); }

    /// The game asks whom something is for.
    bool has_to_choose() {
        return is_fighting() ? field().is_choosing()
                             : dynamic_cast<app::CreatureChoice*>(windows().top()) != nullptr;
    }
    void point_at(const core::CreaturePtr& creature) {
        if (is_fighting()) {
            REQUIRE(field().is_choosing());
            const auto point = find_or_comrade(creature);
            REQUIRE(point);
            for (int i = 0; field().is_waiting(); ++i) {
                REQUIRE(i < 100);  // the first clicks may hide words of creatures in the corner
                click(*point);
            }
            return;
        }
        const auto* const choice = dynamic_cast<app::CreatureChoice*>(windows().top());
        REQUIRE(choice != nullptr);
        for (int row = 0; choice->chosen() != creature; ++row) {
            REQUIRE(row < 100);  // the dead are in the list too
            choose_row(row);
        }
        command("Return", "button.done");
    }

    // --------------------------------------------------------------------------------- Things

    void open_bag() {
        leave_talk();
        command("e", "button.equip");
    }

    /// The window of skills stays open.
    void choose_skill(const std::string& name) {
        leave_talk();
        CAPTURE(name);
        const std::vector<core::Skill> skills = core::skills_of(*game().active);
        const auto found = std::find_if(skills.begin(), skills.end(), [&](const auto& skill) {
            return skill.trigger->name == name;
        });
        REQUIRE(found != skills.end());
        command("k", "button.skills");
        REQUIRE(dynamic_cast<app::SkillsWindow*>(windows().top()) != nullptr);
        choose_row(static_cast<int>(found - skills.begin()));
    }

    /// Null if it is not open.
    const app::TalkWindow* talk_window() {
        return dynamic_cast<const app::TalkWindow*>(windows().top());
    }
    /// A finger may miss the place by some points.
    static bool is_near(SDL_FRect area, SDL_FPoint place) {
        constexpr float margin = 10;
        return place.x > area.x - margin && place.x < area.x + area.w + margin &&
               place.y > area.y - margin && place.y < area.y + area.h + margin;
    }
    bool has_to_talk() { return talk_window() != nullptr && talk_window()->talk().insists; }
    void say(const core::TopicPtr& topic) {
        const std::optional<SDL_FPoint> place = talk_window()->place_of(topic);
        REQUIRE(place);
        // Words of somebody else may lie over it for some seconds.
        for (int i = 0; is_near(running_.adventure().brief().area(), *place); ++i) {
            REQUIRE(i < 5000);
            running_.play("wait 1");
        }
        click(*place);
        settle();
    }
    /// There may be several people in the window, one of them is the partner already.
    void speak_to(const std::string& name) {
        REQUIRE(talk_window() != nullptr);
        const core::Talk& talk = talk_window()->talk();
        if (talk.partner->name == name) {
            return;
        }
        const auto person =
            std::find_if(talk.people.begin(), talk.people.end(),
                         [&](const core::CreaturePtr& one) { return one->name == name; });
        REQUIRE(person != talk.people.end());
        click({225, 105 + 80 * static_cast<float>(person - talk.people.begin())});
        settle();
    }

    /// If a shop is open.
    void trade(const Trader& trader) {
        const auto* const window = dynamic_cast<app::ShopWindow*>(windows().top());
        if (window == nullptr) {
            return;
        }
        while (const std::optional<Deal> deal = trader ? trader(window->shop()) : std::nullopt) {
            choose(deal->member);
            const std::vector<core::ItemPtr> things =
                core::things_for_sale(deal->buy ? *window->shop().goods : deal->member->items);
            const auto thing =
                std::find(things.begin(), things.end(), deal->buy ? deal->buy : deal->sell);
            REQUIRE(thing != things.end());
            choose_row(static_cast<int>(thing - things.begin()),
                       deal->buy ? Column::Left : Column::Right);
            command(deal->buy ? "b" : "s", deal->buy ? "button.buy" : "button.sell");
        }
        leave_window();
    }

    SDL_FPoint middle_of(List list, int cell) {
        const SDL_FPoint corner = items_window()->corner_of(list, cell);
        return {corner.x + 17, corner.y + 17};
    }
    /// Where the thing is. There may be more of them than places in the window.
    SDL_FPoint show(const core::ItemPtr& item, List list) {
        REQUIRE(items_window() != nullptr);
        REQUIRE(item);
        const auto is_shown = [&] {
            const auto& cells = items_window()->cells_of(list).cells;
            return std::find(cells.begin(), cells.end(), item) != cells.end();
        };
        for (int i = 0; i < 20 && !is_shown(); ++i) {
            const SDL_FPoint corner = items_window()->corner_of(list, 1);
            const bool is_bag = list == List::Bag;
            click({corner.x + (is_bag ? 268 + 45 : -1 + 45), corner.y + (is_bag ? 362 : 361) + 10});
            settle();
        }
        REQUIRE(is_shown());
        return middle_of(list, item->inventory_spot);
    }
    SDL_FPoint free_place() {
        const auto& cells = items_window()->cells_of(List::Bag).cells;
        for (std::size_t cell = core::last_bag_cell; cell >= core::first_bag_cell; --cell) {
            if (!cells[cell]) {
                return middle_of(List::Bag, static_cast<int>(cell));
            }
        }
        FAIL("the bag is full");
        return {};
    }

    /// Reads what the chest looks like, does not use it. If it is locked, the first button of the
    /// next question is for force.
    void look_at(const core::ItemPtr& chest, List list) {
        right_click(show(chest, list));
        // By the rules of 2.6.4 a chest opens only if somebody uses it.
        if (items_window() == nullptr && !game().rules.things_have_limits) {
            leave_window();
        }
        settle();
    }
    void open_chest(const core::ItemPtr& chest, List list) {
        look_at(chest, list);
        REQUIRE(items_window() != nullptr);
        REQUIRE(items_window()->container() == chest);
    }

    /// From the ground or out of a chest there into the bag of the active member.
    void take(const std::string& name) {
        for (const core::ItemPtr& item : game().encounter->items.snapshot()) {
            if (is_called(*item, name)) {
                drag(show(item, List::Ground), *place_of(game().active));
                return;
            }
            if (const core::ItemPtr inside = find_thing(item->items, name)) {
                open_chest(item, List::Ground);
                drag(show(inside, List::Container), *place_of(game().active));
                return;
            }
        }
    }

    /// Something that lies in the bag, or in a chest there. The window is open.
    core::ItemPtr take_out(const std::string& name) {
        CAPTURE(name);
        const auto& bag = game().active->items;
        if (const core::ItemPtr item = find_in_bag(bag, name)) {
            return item;
        }
        for (const core::ItemPtr& chest : bag.snapshot()) {
            if (const core::ItemPtr inside = find_thing(chest->items, name)) {
                open_chest(chest, List::Bag);
                drag(show(inside, List::Container), {500, 460});
                leave_window();  // closes the chest
                const core::ItemPtr item = find_in_bag(bag, name);
                REQUIRE(item);
                return item;
            }
        }
        FAIL("there is no such thing");
        return nullptr;
    }
};

}  // namespace ors::tests
