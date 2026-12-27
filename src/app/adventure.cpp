#include "app/adventure.h"

#include <format>
#include <memory>
#include <utility>

#include "app/date.h"
#include "app/windows/menu_window.h"
#include "app/windows/saves_window.h"
#include "app/windows/shop_window.h"
#include "app/windows/skills_window.h"
#include "core/game/battle.h"
#include "core/game/combat.h"
#include "core/game/dialog.h"
#include "core/game/doors.h"
#include "core/game/examine.h"
#include "core/game/items.h"
#include "core/game/rest.h"
#include "core/game/saves.h"
#include "core/game/search.h"
#include "core/game/skills.h"
#include "core/game/status.h"
#include "core/game/talk.h"
#include "core/game/travel.h"
#include "core/game/turn.h"
#include "core/log.h"

namespace ors::app {
namespace {

// The party goes over a cell in up to three steps. The original made them as fast as it could.
constexpr double step_seconds = 0.05;
constexpr double tick_seconds = 0.1;  // 2004:Dt_Main.frm:23

/// The player chooses how fast battles go. A pause gets shorter from 6.7 times this number of
/// seconds to a third of it. 2004:Dt_Main.frm:4412
double pace(const Settings& settings) { return (Settings::fastest + 1 - settings.speed) / 3.0; }

}  // namespace

Adventure::Adventure(const core::GameFiles& files, core::PlayerFiles& player_files, Ui& ui,
                     Settings& settings, std::uint32_t seed, bool is_trial)
    : MenuHost(files, player_files, ui, settings),
      is_trial_(is_trial),
      game_(files, *this, seed),
      screen_(game_) {
    game_.player_files = &player_files;
    windows_.set_background(&screen_);
}

bool Adventure::offers(const core::SavedGame& game) const {
    return !is_trial_ || core::is_same_tome({.folder = game.tome_folder, .file = game.tome_file},
                                            {.folder = game_.tome_folder, .file = game_.tome_file});
}

void Adventure::begin(core::TomeFile file, core::Ruleset rules) {
    ui_.pictures.set_tome_folder(file.folder);
    ui_.sounds.set_tome_folder(file.folder);
    game_.rules = std::move(rules);
    game_.tome = std::move(*file.tome);
    game_.tome_folder = std::move(file.folder);
    game_.tome_file = std::move(file.file);
    play_ = play();
    play_.start();
}

void Adventure::frame() {
    change_settings();
    game_.options.fast_move = settings_.fast_move;
    game_.options.overswing = settings_.overswing;
    game_.options.auto_end_turn = settings_.auto_end_turn;
    game_.options.trace = settings_.debug;
    draw_frame();
}

/// The keys of the settings, 2004:Dt_Main.frm:4420 and 4886.
void Adventure::change_settings() {
    const auto say_whether = [this](bool is_on, const char* yes, const char* no) {
        core::show_line(game_, core::Message::phrase(is_on ? yes : no));
    };
    for (const Key& key : ui_.input().keys) {
        switch (key.repeat ? Action::None : action_for(key)) {
            case Action::Music:
                settings_.music = !settings_.music;
                say_whether(settings_.music, "options.music_is_on", "options.music_is_off");
                break;
            case Action::Sound:
                settings_.sound = !settings_.sound;
                say_whether(settings_.sound, "options.sound_is_on", "options.sound_is_off");
                break;
            case Action::Speed:
                settings_.speed = settings_.speed % Settings::fastest + 1;
                core::show_line(
                    game_, core::Message::phrase("options.speed_is", {{"speed", settings_.speed}}));
                break;
            case Action::Debug: settings_.debug = true; break;
            default: break;
        }
    }
}

core::Task<> Adventure::play() {
    co_await core::start_tome(game_);
    log_progress("is in");
    screen_.map_view().follow(game_);
    std::shared_ptr<core::Area> kept;
    while (game_.state == core::Game::State::Playing) {
        // The original did it while a script was still running, just before the party left the
        // previous area. 2004:Dt_Main.frm:11875
        if (game_.area != kept && !game_.in_combat()) {
            kept = game_.area;
            core::keep_copy(game_);
        }
        if (game_.in_combat() && !game_.active->is_alive()) {
            co_await core::next_turn(game_);  // a script has killed it in its own turn
            continue;
        }
        // The party that has fled from a battle goes away when the battle is over.
        const auto walks = [this] { return game_.walk.moving && !game_.in_combat(); };
        if (game_.in_combat()) {
            screen_.forget_commands();  // they came while others had their turns
        }
        screen_.battle_view().let_act(true);
        waits_ = true;
        co_await scheduler_.until([&] {
            return screen_.has_command() || (walks() && clock_ >= next_step_) ||
                   clock_ >= next_tick_ || game_.state != core::Game::State::Playing;
        });
        screen_.battle_view().let_act(false);
        const auto command = screen_.take_command();
        if (command && clock_ >= remembered_ + seconds_to_remember) {
            remember_place();
        }
        waits_ = false;
        if (command) {
            co_await obey(*command);
        } else if (walks() && clock_ >= next_step_) {
            next_step_ = clock_ + step_seconds;
            co_await core::take_step(game_);
        } else if (game_.state == core::Game::State::Playing) {
            const bool has_moved = co_await tick();
            if (!has_moved) {
                continue;  // the player may look at another part of the map meanwhile
            }
        }
        screen_.map_view().follow(game_);
    }
    log_progress(game_.state == core::Game::State::PartyDied ? "has died in" : "has left");
}

core::Task<bool> Adventure::tick() {
    const bool is_in_time = clock_ < next_tick_ + tick_seconds;  // no window was open
    next_tick_ = (is_in_time ? next_tick_ : clock_) + tick_seconds;
    const auto map = game_.map;
    const core::Point place = game_.position();
    co_await core::pass_real_time(game_);
    co_return game_.map != map || game_.position() != place;
}

void Adventure::remember_place() {
    if (waits_ && game_.state == core::Game::State::Playing && core::remember_place(game_)) {
        remembered_ = clock_;
    }
}

void Adventure::log_progress(std::string_view event) const {
    const core::Tome& tome = game_.tome;
    std::string health;
    for (const core::CreaturePtr& member : tome.creatures) {
        health += std::format(" {}/{}", member->hp, member->hp_max);
    }
    core::log_info("The party {} {}: day {}, turn {}, health{}", event, tome.name, tome.cycle,
                   tome.turn, health);
}

core::Task<> Adventure::obey(Command command) {
    switch (command.action) {
        case Action::QuickSkill:
            if (settings_.skills_on_right_click) {
                co_await use_quick_skill(std::move(command.member));
            }
            break;
        case Action::Equip: co_await show_items(ItemsWindow::Page::Items); break;
        case Action::Status: co_await show_items(ItemsWindow::Page::Status); break;
        case Action::Skills: co_await show_skills(); break;
        case Action::Talk:
            core::stop_walking(game_);
            co_await core::talk(game_);
            break;
        case Action::Menu: co_await show_menu(); break;
        case Action::Save: co_await save_game(); break;
        case Action::Load: co_await load_game(); break;
        case Action::Quit: co_await quit(); break;
        default:
            co_await (game_.in_combat() ? obey_in_battle(std::move(command))
                                        : obey_on_map(std::move(command)));
    }
    if (next_tome_) {
        leave();
    }
}

core::Task<> Adventure::obey_on_map(Command command) {
    if (command.cell) {
        core::go_to_cell(game_, *command.cell);
        co_return;
    }
    if (command.member) {
        game_.active = std::move(command.member);
        co_return;
    }
    switch (command.action) {
        // The keys go along the rows of cells, 2004:Dt_Main.frm:8939
        case Action::StepUp: core::go_to_side(game_, 0); break;
        case Action::StepRight: core::go_to_side(game_, 1); break;
        case Action::StepLeft: core::go_to_side(game_, 2); break;
        case Action::StepDown: core::go_to_side(game_, 3); break;
        case Action::Search:
            core::stop_walking(game_);
            co_await core::search_here(game_);
            co_await core::finish_action(game_);
            break;
        case Action::Listen: co_await core::listen(game_); break;
        case Action::Open: co_await core::open_door(game_); break;
        case Action::Camp: co_await core::camp(game_); break;
        default: break;
    }
}

core::Task<> Adventure::obey_in_battle(Command command) {
    if (command.cell) {
        co_await core::go_over_field(game_, *command.cell);
        co_return;
    }
    if (command.member) {
        co_await core::attack(game_, std::move(command.member));
        co_return;
    }
    switch (command.action) {
        case Action::Defend: co_await core::defend(game_); break;
        case Action::Guard: co_await core::guard(game_); break;
        case Action::Wait: co_await core::wait_in_battle(game_); break;
        case Action::Flee: co_await core::run_away(game_); break;
        default: break;  // the rest belongs to the map
    }
}

// 2004:Dt_Main.frm:8274
core::Task<> Adventure::show_menu() {
    MenuWindow menu(MenuWindow::Kind::Game);
    co_await windows_.run(menu, [&](MenuItem item) -> core::Task<> {
        switch (item) {
            case MenuItem::Resume: menu.close(); break;
            case MenuItem::LoadTome: co_await load_game(); break;
            case MenuItem::SaveTome: co_await save_game(); break;
            case MenuItem::Options: co_await show_options(); break;
            case MenuItem::MainMenu: co_await quit(); break;
            default: break;
        }
        if (next_tome_ || game_.state != core::Game::State::Playing) {
            menu.close();
        }
    });
}

/// In a battle too, as in the original.
core::Task<> Adventure::save_game() {
    if (!game_.in_combat()) {
        core::stop_walking(game_);
    }
    std::vector<core::SavedGame> games = list_saved_games();
    const std::string tome = ui_.texts.name(game_.tome.name);
    const core::SavedGame current{
        .name = ui_.texts.phrase(
            "saves.new_name", {{"tome", tome}, {"number", core::new_saved_number(player_files_)}}),
        .time = now(),
        .tome = game_.tome.name};
    const std::string picture = take_picture();
    SavesWindow window(player_files_, games, current, picture);
    co_await windows_.run(window, [&](SavesWindow::Request request) -> core::Task<> {
        using Kind = SavesWindow::Request::Kind;
        if (request.kind == Kind::Delete) {
            co_await delete_saved_game(games, std::move(request.game));
            co_return;
        }
        const core::SavedGame* const old = request.kind == Kind::Replace ? &request.game : nullptr;
        if (core::save_game(game_, request.name, now(), picture, old)) {
            remembered_ = -seconds_to_remember;  // that place is older than the saved game
            log_progress("is saved in");
            window.close();
            co_await say(core::Message::phrase("saves.saved"));
        } else {
            co_await say(core::Message::phrase("saves.not_saved"));
        }
    });
}

/// The middle of the map or of the field without the windows above.
std::string Adventure::take_picture() {
    constexpr SDL_FRect area = MapView::area;
    constexpr float width = static_cast<int>(area.h * 4 / 3);
    const engine::Picture picture =
        ui_.picture_of({area.x + (area.w - width) / 2, area.y, width, area.h}, [this] {
            if (game_.in_combat()) {
                screen_.battle_view().draw_field(ui_);
            } else {
                screen_.map_view().draw(ui_, game_);
            }
        });
    return engine::to_png(engine::shrunk(picture, 440, 330));  // twice the place in the window
}

// 2004:Dt_Main.frm:9274
core::Task<> Adventure::quit() {
    if (co_await confirm(core::Message::phrase("menu.confirm_quit"))) {
        leave();
    }
}

core::Task<> Adventure::wait(double seconds) {
    const double end = clock_ + seconds;
    co_await scheduler_.until([this, end] { return clock_ >= end; });
}

core::Task<> Adventure::show_moment(core::Moment moment) {
    const double whole = pace(settings_);
    switch (moment) {
        case core::Moment::TurnEnds: co_await wait(whole / 5); break;
        case core::Moment::TurnBegins:
            ui_.sounds.signal(game_.active->is(core::Creature::DmControlled) ? "next2" : "next");
            break;
        case core::Moment::Step: co_await wait(whole / 10); break;
        case core::Moment::CannotAct: co_await wait(whole / 2); break;
        case core::Moment::AttackDie:
            co_await roll_dice(FightPanel::Rolling::Attack, /*many=*/false);
            break;
        case core::Moment::DamageDice:
            co_await roll_dice(FightPanel::Rolling::Damage, game_.battle->dice.damage.size() > 1);
            break;
        case core::Moment::BattleEnds: forget_brief(); break;
        case core::Moment::RunesTaken:
            co_await scheduler_.until([this] { return !screen_.has_lit_runes(); });
            break;
    }
}

/// The dice fly, fall and lie for a moment, at least as long as they can be heard.
/// 2004:Dt_Main.frm:5089
core::Task<> Adventure::roll_dice(FightPanel::Rolling what, bool many) {
    if (!settings_.show_dice) {
        co_return;
    }
    const int sound = ui_.sounds.play(many ? "manydice" : "diceroll");
    screen_.battle_view().roll(what);
    co_await wait(0.3);
    screen_.battle_view().roll(FightPanel::Rolling::Nothing);
    const double end = clock_ + 0.3;
    co_await scheduler_.until(
        [this, end, sound] { return clock_ >= end && !ui_.sounds.is_playing(sound); });
}

core::Task<> Adventure::play_effect(core::Effect effect) {
    BattleView& view = screen_.battle_view();
    view.play(ui_, effect, pace(settings_) / 3);
    co_await scheduler_.until([&view] { return !view.is_playing(); });
}

core::Task<> Adventure::animate(core::CreaturePtr creature, std::string film, int frames) {
    BattleView& view = screen_.battle_view();
    view.animate(ui_, std::move(creature), film, frames);
    co_await scheduler_.until([&view] { return !view.is_playing(); });
}

/// In a battle the player points at the field.
core::Task<core::CreaturePtr> Adventure::choose_creature(std::vector<core::CreaturePtr> creatures) {
    if (!game_.in_combat()) {
        co_return co_await WindowHost::choose_creature(std::move(creatures));
    }
    show_map();
    BattleView& view = screen_.battle_view();
    view.begin_choice(std::move(creatures));
    co_await scheduler_.until([&view] { return view.has_chosen(); });
    co_return view.end_choice();
}

core::Task<> Adventure::show_items(ItemsWindow::Page page) {
    core::stop_walking(game_);
    ItemsWindow window(game_, screen_, page);
    co_await windows_.run(window, [&](ItemsWindow::Request request) {
        return carry_out(window, std::move(request));
    });
}

core::Task<> Adventure::carry_out(ItemsWindow& window, ItemsWindow::Request request) {
    using Kind = ItemsWindow::Request::Kind;
    const core::ItemPtr item = request.move.item;
    const core::ItemList inside = core::ItemList::Container;
    switch (request.kind) {
        case Kind::Move: co_await move(std::move(request.move)); break;
        case Kind::Drop:
            if (co_await core::drop_item(game_, request.move.owner, item)) {
                ui_.sounds.click(Sounds::Click::Drop);
            }
            break;
        case Kind::Examine:
            if (co_await core::examine_item(game_, item, !window.searching())) {
                window.open_container(item);
            }
            break;
        case Kind::TakeAll:
            for (const core::ItemPtr& thing : game_.encounter->items.snapshot()) {
                co_await move({.item = thing,
                               .from = core::ItemList::Ground,
                               .to = core::ItemList::Bag,
                               .owner = game_.active,
                               .receiver = game_.active,
                               .container = window.container(),
                               .searching = true});
            }
            if (game_.encounter->items.empty()) {
                window.close();
            }
            break;
        case Kind::Empty: {
            const core::ItemPtr container = window.container();
            for (const core::ItemPtr& thing : container->items.snapshot()) {
                co_await move(
                    {.item = thing,
                     .from = inside,
                     .to = window.searching() ? core::ItemList::Ground : core::ItemList::Bag,
                     .owner = game_.active,
                     .receiver = game_.active,
                     .container = container,
                     .searching = window.searching()});
            }
            if (container->items.empty()) {
                window.open_container(nullptr);
            }
            break;
        }
        case Kind::UpdateStatus: co_await core::update_status(game_); break;
    }
}

core::Task<bool> Adventure::move(core::ItemMove item) {
    const bool moved = co_await core::move_item(game_, std::move(item));
    if (moved) {
        ui_.sounds.click(Sounds::Click::Drop);
    }
    co_return moved;
}

core::Task<> Adventure::show_skills() {
    core::stop_walking(game_);
    if (!game_.active->is_alive()) {
        co_await core::tell(game_,
                            core::Message::phrase("skills.dead", {{"name", game_.active->name}}));
        co_return;
    }
    core::begin_raising(*game_.active);
    SkillsWindow window(game_, screen_.party_panel());
    co_await windows_.run(window, [this](SkillsWindow::Request request) -> core::Task<> {
        using Kind = SkillsWindow::Request::Kind;
        switch (request.kind) {
            case Kind::Raise: co_await core::raise_skill(game_, game_.active, request.skill); break;
            case Kind::Lower: core::lower_skill(*game_.active, *request.skill); break;
            case Kind::ChooseMember:
                co_await core::finish_raising(game_, game_.active);
                game_.active = request.member;
                core::begin_raising(*game_.active);
                break;
        }
    });
    co_await core::finish_raising(game_, game_.active);
    if (window.used()) {
        co_await core::use_skill(game_, *window.used());
    }
}

/// The original used the skill that the player had looked at last, and asked for no target.
core::Task<> Adventure::use_quick_skill(core::CreaturePtr target) {
    if (const auto skill = core::quick_skill(*game_.active)) {
        co_await core::use_skill(game_, *skill, std::move(target));
    } else {
        co_await core::tell(game_, core::Message::phrase("skills.none_chosen"));
    }
}

core::Task<> Adventure::show_ground() { co_await show_items(ItemsWindow::Page::Ground); }

core::Task<> Adventure::show_talk(core::Talk& talk) {
    TalkWindow window(talk, screen_.party_panel());
    co_await windows_.run(window, [&](TalkWindow::Request request) -> core::Task<> {
        if (request.member) {
            game_.active = std::move(request.member);
        } else if (request.partner) {
            co_await core::speak_to(game_, talk, std::move(request.partner));
        } else {
            co_await core::say(game_, talk, std::move(request.topic));
        }
        if (talk.over) {
            window.close();
        }
    });
}

core::Task<> Adventure::show_shop(const core::Shop& shop) {
    ShopWindow window(game_, shop, screen_.party_panel());
    co_await windows_.run(window, [&](ShopWindow::Request request) {
        return request.buy ? core::buy(game_, shop, std::move(request.buy))
                           : core::sell(game_, shop, std::move(request.sell));
    });
}

void Adventure::show_map() { windows_.close_all(); }

void Adventure::show_line(const core::Message& message) {
    screen_.show_line(ui_.texts.show(message));
}

void Adventure::light_runes(std::vector<int> runes) { screen_.light_runes(std::move(runes)); }

}  // namespace ors::app
