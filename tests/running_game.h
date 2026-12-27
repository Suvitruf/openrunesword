// The whole game in a hidden window: a robot presses keys, and the tests look at the state.
// With ORS_SHOTS=<folder> in the environment the windows are saved there as pictures.
#pragma once

#include <doctest/doctest.h>

#include <algorithm>
#include <cstdint>
#include <format>
#include <memory>
#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include "app/app.h"
#include "app/map/geometry.h"
#include "app/map/map_view.h"
#include "engine/storage.h"

namespace ors::tests {

class RunningGame {
public:
    explicit RunningGame(const char* tome, l10n::Language language = l10n::Language::English,
                         std::uint32_t seed = 1, SDL_Point window_size = {},
                         const std::string& community = {}) {
        app::Options options;
        options.window_size = window_size;
        options.community_folder = community;
        options.language = language;
        options.tome = tome;
        options.seed = seed;
        begin(options);
    }
    explicit RunningGame(const app::Options& options) { begin(options); }
    ~RunningGame() {
        app_.reset();
        SDL_Quit();
    }
    RunningGame(const RunningGame&) = delete;
    RunningGame& operator=(const RunningGame&) = delete;

    void play(const std::string& script) {
        script_ += script + "\n";
        REQUIRE(app_->robot()->add(script));
        while (app_->draw_frame() == SDL_APP_CONTINUE) {
        }
    }

    /// Everything that the robot has done. With the same tome and seed `--script` repeats it.
    const std::string& script() const { return script_; }

    /// Something that a robot cannot do.
    void send(SDL_Event event) { CHECK(app_->handle_event(event) == SDL_APP_CONTINUE); }

    void click_cell(core::Point cell) {
        const core::Map& map = *game().map;
        const SDL_FPoint corner = app::floor_position({map.left, map.top});
        const SDL_FPoint floor = app::floor_position(cell);
        play(std::format("wait 60\nclick {} {}",
                         app::MapView::area.x + floor.x - corner.x + app::cell_width / 2,
                         app::MapView::area.y + floor.y - corner.y + app::cell_height / 2));
    }

    /// Starts a rule that opens a window. The answer is there when the window is closed.
    template <class T>
    core::Task<T> start(core::Task<T> task) {
        task.start();
        play("wait 2");
        REQUIRE(!task.done());
        return task;
    }

    void shot(const std::string& name) {
        if (const char* folder = SDL_getenv("ORS_SHOTS")) {
            play(std::format("shot {}/{}.png", folder, name));
        }
    }

    /// Closes what the tome shows in the beginning.
    void skip_introduction() {
        for (int i = 0; i < 20 && window_is_open(); ++i) {
            play("key Return\nwait 5");
        }
        REQUIRE_FALSE(window_is_open());
    }

    /// The menu, null while a tome goes on.
    app::Lobby* lobby() { return app_->lobby(); }
    core::PlayerFiles& player_files() { return app_->player_files(); }
    app::Settings& settings() { return app_->settings(); }
    const app::Ui& ui() const { return app_->ui(); }
    const app::ScreenKeyboard& keyboard() { return app_->keyboard(); }
    /// Where the pointer of the gamepad is.
    SDL_FPoint pointer() { return app_->gamepad().pointer(); }
    const engine::View& view() { return app_->view(); }
    std::string_view typed_text() { return app_->ui().typed_text(); }
    /// In the language of the player.
    float text_width(app::TextStyle style, std::string_view text) {
        return engine::text_width(app_->ui().fonts.font(style, text), text);
    }
    /// What can be clicked now, see app::Ui::Target.
    const std::vector<app::Ui::Target>& targets() { return app_->ui().targets(); }
    /// The middle of the button or of something else with this name.
    std::optional<SDL_FPoint> place_of(std::string_view name) {
        for (const app::Ui::Target& target : targets()) {
            const SDL_FRect& area = target.area;
            if (target.name == name) {
                return SDL_FPoint{area.x + area.w / 2, area.y + area.h / 2};
            }
        }
        return std::nullopt;
    }
    app::Sounds& sounds() { return app_->sounds(); }
    engine::FileDialog& file_dialog() { return app_->file_dialog(); }
    /// A piece of ours plays now, "menu", "map" or "battle".
    bool plays(const std::string& theme) {
        const auto files = engine::list_assets("music/" + theme);
        return std::find(files.begin(), files.end(), sounds().music().playing().title + ".ogg") !=
               files.end();
    }
    app::Adventure& adventure() {
        REQUIRE(app_->adventure() != nullptr);
        return *app_->adventure();
    }
    core::Game& game() { return adventure().game(); }
    bool window_is_open() { return !adventure().windows().empty(); }

private:
    void begin(app::Options options) {
        options.robot = true;
        app_ = app::App::create(options);
        REQUIRE(app_);
        play("wait 2");
    }

    std::unique_ptr<app::App> app_;
    std::string script_;
};

}  // namespace ors::tests
