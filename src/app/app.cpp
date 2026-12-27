#include "app/app.h"

#include <algorithm>
#include <format>
#include <iterator>
#include <memory>
#include <optional>
#include <string>
#include <utility>
#include <vector>

#include "app/fatal_error.h"
#include "app/game_folder.h"
#include "app/player_folder.h"
#include "app/screen.h"
#include "app/strings.h"
#include "core/game/character.h"
#include "core/game/roster.h"
#include "core/game/saves.h"
#include "core/log.h"
#include "core/text.h"
#include "core/world.h"
#include "engine/platform.h"
#include "engine/storage.h"

namespace ors::app {
namespace {

/// Translations with these names, the first one that knows a text counts. English needs none.
l10n::Dictionary read_dictionary(l10n::Language language, const std::vector<std::string>& files) {
    l10n::Dictionary result;
    if (language == l10n::Language::English) {
        return result;
    }
    for (const std::string& file : files) {
        const std::string name =
            std::format("l10n/{}/{}.json", l10n::language_code(language), file);
        const auto json = engine::read_asset(name);
        if (!json) {
            core::log_debug("No translation {}", name);
            continue;
        }
        std::string error;
        if (auto dictionary = l10n::Dictionary::parse(*json, error)) {
            result.add(std::move(*dictionary));
        } else {
            core::log_error("Mistake in {}: {}", name, error);
        }
    }
    return result;
}

/// Texts of the tome are translated in a file with the same name. "The Land Beyond (modded by
/// Titi).tom" from 2.6.2 has nearly the same texts as the tome of 2004.
std::string dictionary_of(const std::string& tome_file) {
    return tome_file.substr(0, std::min(tome_file.rfind('.'), tome_file.find(" (")));
}

void report(const Options& options, const std::string& text) {
    core::log_error("{}", text);
    if (!options.plays_by_itself()) {  // nobody would close the dialog
        show_fatal_error(text);
    }
}

/// Nothing if the script is wrong or cannot be read.
std::optional<Robot> make_robot(const Options& options) {
    std::string script;
    if (options.smoke_test) {
        script = "wait 5\n";
        if (!options.screenshot.empty()) {
            script += "shot " + options.screenshot;
        }
    } else if (!options.script.empty()) {
        auto text = engine::read_file(options.script);
        if (!text) {
            core::log_error("Cannot read {}: {}", options.script, SDL_GetError());
            return std::nullopt;
        }
        script = std::move(*text);
    }
    Robot robot;
    return robot.add(script) ? std::optional(std::move(robot)) : std::nullopt;
}

}  // namespace

std::unique_ptr<App> App::create(const Options& options) {
    std::unique_ptr<core::PlayerFiles> player_files = open_player_files(options);
    Settings settings = Settings::load(*player_files);
    if (options.language && options.language != settings.language) {
        settings.language = options.language;  // asked once, remembered for the next time
        settings.save(*player_files);
    }
    auto strings = load_strings(settings.language.value_or(system_language()));
    if (!strings) {
        // The only phrase that is not in the table: there is no table.
        report(options, "The game files are missing or damaged.");
        return nullptr;
    }
    core::GameFiles files = open_game_folder(options.data_folder, options.community_folder.empty()
                                                                      ? settings.community
                                                                      : options.community_folder);
    if (files.empty()) {
        report(options, strings->text("app.no_game_files"));
        return nullptr;
    }
    // A finger is not a mouse, see ui/fingers.h.
    SDL_SetHint(SDL_HINT_TOUCH_MOUSE_EVENTS, "0");
    SDL_SetHint(SDL_HINT_MOUSE_TOUCH_EVENTS, "0");
    SDL_SetHint(SDL_HINT_ORIENTATIONS, "LandscapeLeft LandscapeRight");
    SDL_SetHint(SDL_HINT_ANDROID_TRAP_BACK_BUTTON, "1");  // it does what Escape does
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        report(options, strings->text("app.start_failed", {{"reason", SDL_GetError()}}));
        return nullptr;
    }
    // The devices of this computer do not disturb a robot. The game can do without gamepads.
    if (!options.plays_by_itself() && !SDL_InitSubSystem(SDL_INIT_GAMEPAD)) {
        core::log_warning("There will be no gamepads: {}", SDL_GetError());
    }
    const std::string title = strings->text(options.trial ? "app.trial_title" : "app.window_title");
    auto video = engine::Video::create({.title = title,
                                        .screen_size = {screen_width, screen_height},
                                        .window_size = options.window_size,
                                        .icon = "icon.png",
                                        .hidden = options.plays_by_itself()});
    if (!video) {
        report(options, strings->text("app.start_failed", {{"reason", SDL_GetError()}}));
        return nullptr;
    }
    std::unique_ptr<App> app(new App(options, std::move(player_files), std::move(settings),
                                     Texts(std::move(*strings)), std::move(files),
                                     std::move(*video)));
    if (options.plays_by_itself()) {
        app->robot_ = make_robot(options);
        if (!app->robot_) {
            return nullptr;
        }
    }
    return app->begin() ? std::move(app) : nullptr;
}

App::App(Options options, std::unique_ptr<core::PlayerFiles> player_files, Settings settings,
         Texts texts, core::GameFiles files, engine::Video video)
    : options_(std::move(options)),
      player_files_(std::move(player_files)),
      settings_(std::move(settings)),
      texts_(std::move(texts)),
      catalogue_(std::move(files), *player_files_),
      video_(std::move(video)),
      file_dialog_(video_.window(), options_.plays_by_itself()),
      pictures_(video_.renderer(), catalogue_.files()),
      fonts_(video_.renderer(), texts_.language()),
      sounds_(
          catalogue_.files(), settings_,
          options_.plays_by_itself() ? engine::Audio::Output::None : engine::Audio::Output::Device,
          new_seed()),
      ui_(pictures_, fonts_, texts_, sounds_),
      input_(options_.touch || (engine::is_phone && !options_.plays_by_itself()) ? Device::Finger
                                                                                 : Device::Mouse),
      fingers_(video_.view(), input_),
      gamepad_(input_) {
    fonts_.set_letters(pictures_.window_picture("Fonts"));
    apply_settings();
}

void App::follow_settings() {
    if (settings_ == applied_settings_) {
        return;
    }
    if (settings_.community != applied_settings_.community) {
        change_files();
    }
    apply_settings();
    settings_.save(*player_files_);
}

void App::change_files() {
    catalogue_.open(open_game_folder(options_.data_folder, settings_.community));
    load_dictionary();
    pictures_.forget_tome();
    sounds_.forget_tome();
}

void App::apply_settings() {
    apply_language();

    // Files of the player may have gone, and letters in their names may be of another case.
    const auto known = [](const std::vector<std::string>& names, const std::string& wanted,
                          const std::string& usual) {
        const auto found = std::find_if(names.begin(), names.end(), [&](const std::string& name) {
            return core::equal_ignoring_case(name, wanted);
        });
        return found != names.end() ? *found : usual;
    };
    settings_.skin = known(pictures_.skins(), settings_.skin, Settings{}.skin);
    settings_.dice = known(pictures_.dice_sets(), settings_.dice, Settings{}.dice);
    if (settings_.skin != pictures_.skin()) {
        pictures_.set_skin(settings_.skin);
        fonts_.set_letters(pictures_.window_picture("Fonts"));
    }
    pictures_.set_dice(settings_.dice);
    sounds_.follow_settings();
    video_.set_full_screen(settings_.full_screen);
    applied_settings_ = settings_;
}

void App::apply_language() {
    const l10n::Language language = settings_.language.value_or(texts_.language());
    if (language == texts_.language()) {
        return;
    }
    if (auto strings = load_strings(language)) {
        texts_ = Texts(std::move(*strings));
        fonts_.set_language(language);
        load_dictionary();
    } else {
        settings_.language = texts_.language();
    }
}

/// Even with a seed the player has other luck after a saved game is loaded.
std::uint32_t App::new_seed() const {
    return options_.seed ? *options_.seed + adventures_
                         : static_cast<std::uint32_t>(SDL_GetPerformanceCounter());
}

/// Opens the menu, or begins the tome from the command line with a ready party.
bool App::begin() {
    // The program may have been closed in the middle of a tome.
    auto interrupted = core::return_to_place(*player_files_);
    if (options_.tome.empty()) {
        if (interrupted && core::is_at_hand(catalogue_.files(), *interrupted)) {
            begin_tome(std::move(*interrupted));
        } else {
            open_menu();
        }
        return true;
    }
    // The folder tells apart tomes with the same name.
    const std::vector<core::TomeFile>& tomes = catalogue_.tomes();
    auto found = std::ranges::find(tomes, options_.tome, &core::TomeFile::folder);
    if (found == tomes.end()) {
        found = std::ranges::find(tomes, options_.tome,
                                  [](const core::TomeFile& file) { return file.tome->name; });
    }
    if (found == tomes.end()) {
        for (const core::TomeFile& file : tomes) {
            core::log_info("{}", file.tome->name);
        }
        report(options_, texts_.phrase("app.no_tome", {{"tome", options_.tome}}));
        return false;
    }
    core::TomeFile file{found->folder, found->file, std::make_shared<core::Tome>(*found->tome)};
    core::vb::Random random(new_seed());
    const core::Roster roster(*player_files_, core::folder_of_world("Roster", file.folder));
    std::vector<std::string> taken;
    for (const core::CreaturePtr& character : roster.characters()) {
        taken.push_back(character->name);
    }
    if (const core::World* const world = core::find_world(catalogue_.worlds(), file.folder)) {
        core::add_ready_characters(*file.tome, *world, taken, random);
    }
    core::reset_tome(*player_files_, file);
    begin_tome(std::move(file));
    return true;
}

void App::load_dictionary() {
    std::vector<std::string> names;
    if (!tome_file_.empty()) {
        names = {dictionary_of(tome_file_), "common", "rules", "people"};
    }
    // The list of saved games has the names of all tomes.
    for (const core::TomeFile& file : catalogue_.tomes()) {
        if (file.file != tome_file_) {
            names.push_back(dictionary_of(file.file));
        }
    }
    if (tome_file_.empty()) {
        names.insert(names.end(), {"common", "rules", "people"});
    }
    texts_.set_dictionary(read_dictionary(texts_.language(), names));
}

void App::open_menu() {
    core::forget_place(*player_files_);
    tome_file_.clear();
    load_dictionary();
    pictures_.set_tome_folder({});
    sounds_.set_tome_folder({});
    adventure_.reset();
    lobby_ = std::make_unique<Lobby>(catalogue_, *player_files_, ui_, file_dialog_, settings_,
                                     new_seed());
}

void App::begin_tome(core::TomeFile file) {
    core::forget_place(*player_files_);
    tome_file_ = file.file;
    load_dictionary();
    lobby_.reset();
    adventure_ = std::make_unique<Adventure>(catalogue_.files(), *player_files_, ui_, settings_,
                                             new_seed(), options_.trial);
    ++adventures_;
    core::Ruleset rules = core::rules_for(catalogue_.worlds(), file.folder);
    adventure_->begin(std::move(file), std::move(rules));
}

bool App::play_frame() {
    if (adventure_) {
        adventure_->frame();
        if (adventure_->is_over()) {
            if (auto next = adventure_->take_next_tome()) {
                begin_tome(std::move(*next));
            } else if (options_.trial) {
                return false;  // the author goes back to the editor
            } else {
                open_menu();
            }
        }
        return true;
    }
    lobby_->frame();
    if (auto next = lobby_->take_next_tome()) {
        begin_tome(std::move(*next));
        return true;
    }
    return !lobby_->is_over();
}

void App::put_aside() {
    if (adventure_) {
        adventure_->remember_place();
    }
}

SDL_AppResult App::handle_event(SDL_Event& event) {
    switch (event.type) {
        case SDL_EVENT_QUIT: put_aside(); return SDL_APP_SUCCESS;
        case SDL_EVENT_WILL_ENTER_BACKGROUND:
        case SDL_EVENT_TERMINATING: put_aside(); break;
        // The player can do it with a key of the system or of the browser too.
        case SDL_EVENT_WINDOW_ENTER_FULLSCREEN: settings_.full_screen = true; break;
        case SDL_EVENT_WINDOW_LEAVE_FULLSCREEN: settings_.full_screen = false; break;
        case SDL_EVENT_WINDOW_FOCUS_GAINED:
            if (lobby_) {
                lobby_->look_around();  // the player comes back from the editor
            }
            break;
        case SDL_EVENT_DROP_FILE:
            if (lobby_ && event.drop.data != nullptr) {
                lobby_->take_file(event.drop.data);
            }
            return SDL_APP_CONTINUE;
        case SDL_EVENT_WINDOW_FOCUS_LOST:
            fingers_.forget();
            gamepad_.forget();
            break;
        case SDL_EVENT_FINGER_DOWN:
        case SDL_EVENT_FINGER_MOTION:
        case SDL_EVENT_FINGER_UP:
        case SDL_EVENT_FINGER_CANCELED: fingers_.add(event.tfinger); return SDL_APP_CONTINUE;
        case SDL_EVENT_GAMEPAD_ADDED:
        case SDL_EVENT_GAMEPAD_REMOVED:
        case SDL_EVENT_GAMEPAD_BUTTON_DOWN:
        case SDL_EVENT_GAMEPAD_BUTTON_UP:
        case SDL_EVENT_GAMEPAD_AXIS_MOTION: gamepad_.add(event); return SDL_APP_CONTINUE;
        case SDL_EVENT_KEY_DOWN:
            if (event.key.key == SDLK_AC_BACK && lobby_ && lobby_->windows().size() == 1) {
                SDL_MinimizeWindow(video_.window());  // out of the main menu, but not for good
                return SDL_APP_CONTINUE;
            }
            if (event.key.key == SDLK_RETURN && (event.key.mod & SDL_KMOD_ALT) != 0) {
                if (!event.key.repeat) {
                    settings_.full_screen = !settings_.full_screen;
                }
                return SDL_APP_CONTINUE;
            }
            break;
        default: break;
    }
    video_.to_screen(event);
    input_.add(event);
    return SDL_APP_CONTINUE;
}

double App::seconds_since_last_frame() {
    const Uint64 now = SDL_GetTicksNS();
    const Uint64 passed = last_frame_ == 0 ? 0 : now - last_frame_;
    last_frame_ = now;
    // After a pause, for example in a hidden page of the browser, the game just goes on.
    constexpr double longest = 0.1;
    return std::min(static_cast<double>(passed) / SDL_NS_PER_SECOND, longest);
}

SDL_AppResult App::go_on() {
    const Uint64 end = SDL_GetTicksNS() + SDL_NS_PER_SECOND / 60;
    SDL_AppResult result = draw_frame();
    while (robot_ && result == SDL_APP_CONTINUE && SDL_GetTicksNS() < end) {
        result = draw_frame();
    }
    return result;
}

Input App::next_input(Robot::Frame* robot, double seconds) {
    if (robot != nullptr && !robot->input.by_gamepad()) {
        return std::move(robot->input);
    }
    if (robot != nullptr) {
        for (const SDL_Event& event : robot->pad) {
            gamepad_.add(event);
        }
    }
    using Place = Gamepad::Place;
    const bool has_window = lobby_ || !adventure_->windows().empty();
    const Place place = has_window                       ? Place::Window
                        : adventure_->game().in_combat() ? Place::Battle
                                                         : Place::Map;
    gamepad_.frame(ui_, place, video_.view().visible(), seconds);
    Input input = input_.next_frame();
    if (robot != nullptr) {
        std::move(robot->input.keys.begin(), robot->input.keys.end(),
                  std::back_inserter(input.keys));
        input.text += robot->input.text;
    }
    return input;
}

SDL_AppResult App::draw_frame() {
    follow_settings();
    std::optional<Robot::Frame> robot;
    double seconds = Robot::seconds_per_frame;
    if (robot_) {
        robot = robot_->next();
        if (!robot) {
            return SDL_APP_SUCCESS;
        }
        if (robot->pinch != 1) {
            const SDL_FPoint between_fingers = video_.view().to_window(robot->input.mouse);
            video_.view().pinch(between_fingers, between_fingers, robot->pinch);
        }
        sounds_.audio().pass(seconds);
    } else {
        seconds = seconds_since_last_frame();
    }
    const std::string screenshot = robot ? robot->screenshot : std::string();
    Input input = next_input(robot ? &*robot : nullptr, seconds);

    lead_view();
    video_.view().glide(seconds);
    // The robot is in a hurry, and nobody sees the frames that are not saved.
    const bool blind = robot_ && screenshot.empty() && !options_.smoke_test;
    engine::Canvas canvas = video_.begin_frame(blind);
    fonts_.set_pixels_per_unit(canvas.pixels_per_unit());
    ui_.begin_frame(canvas, std::move(input), seconds, display());
    keyboard_.read_input(ui_);
    const bool goes_on = play_frame();
    keyboard_.draw(ui_);
    gamepad_.draw(ui_);
    sounds_.music().frame(adventure_ ? adventure_->music() : Music::Theme::Menu);
    if (!robot_) {
        video_.set_text_field(ui_.text_field(), ui_.field_is_clicked());
        video_.show_cursor(!ui_.by_gamepad());
    }
    if (!goes_on) {
        return SDL_APP_SUCCESS;
    }

    // The frame can be read back only before it is shown.
    if (!screenshot.empty() && !save_picture(screenshot)) {
        return SDL_APP_FAILURE;
    }
    if (blind) {
        return SDL_APP_CONTINUE;
    }
    video_.end_frame();
    if (std::exchange(first_frame_, false)) {
        // The browser test waits for this line, see tests/web_smoke.py.
        core::log_info("First frame: {}, {}, language {}", SDL_GetCurrentVideoDriver(),
                       SDL_GetRendererName(video_.renderer()),
                       l10n::language_code(texts_.language()));
    }
    return SDL_APP_CONTINUE;
}

/// A robot does the same on every display.
float App::points_per_unit() const {
    return robot_ ? video_.view().scale() : video_.points_per_unit();
}

Ui::Display App::display() const {
    constexpr float comfortable = 1.2F;
    const engine::View& view = video_.view();
    const float points = points_per_unit();
    const float all_together = points * view.smallest_scale() / view.scale();
    // A window on a desk is as large as the player wants.
    const bool may_come_closer = ui_.device() != Device::Mouse;
    return {.points_per_unit = points,
            .is_small = may_come_closer && all_together < comfortable,
            .whole = view.whole()};
}

void App::lead_view() {
    const std::optional<SDL_FRect>& field = ui_.text_field();
    const bool has_no_keys = ui_.device() != Device::Mouse;
    keyboard_.set_open(field && has_no_keys && !SDL_HasScreenKeyboardSupport());
    std::optional<SDL_FRect> goal;
    if (keyboard_.is_open()) {
        constexpr float above = 100;  // the question is there
        constexpr float below = 40;   // and the buttons are here
        const SDL_FRect window = ui_.focus().value_or(*field);
        const float bottom = std::min(field->y + field->h + below, window.y + window.h);
        const float top = std::max(field->y - above, window.y);
        goal = {window.x, top, window.w, bottom - top};
    } else if (ui_.display().is_small) {
        goal = ui_.focus();
    }
    const bool is_same = goal.has_value() == looks_at_.has_value() &&
                         (!goal || SDL_RectsEqualFloat(&*goal, &*looks_at_));
    if (is_same) {
        return;  // the player may have moved the view with two fingers
    }
    looks_at_ = goal;
    engine::View& view = video_.view();
    const float height = view.window().y / view.scale() * points_per_unit();
    view.cover_below(keyboard_.is_open() ? ScreenKeyboard::part_of(height) : 0);
    if (goal) {
        constexpr float largest = 1.5F;  // points per unit
        view.look_at(*goal, largest * view.scale() / points_per_unit());
    } else {
        view.look_at_all();
    }
}

bool App::save_picture(const std::string& file) {
    const engine::SdlPtr<SDL_Surface> frame = video_.read_frame();
    if (!frame || !SDL_SavePNG(frame.get(), file.c_str())) {
        core::log_error("Cannot save {}: {}", file, SDL_GetError());
        return false;
    }
    return true;
}

}  // namespace ors::app
