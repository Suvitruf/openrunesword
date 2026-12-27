// A tome that is being played: its state, the rules that run now and the windows.
#pragma once

#include <string>
#include <string_view>
#include <vector>

#include "app/adventure_screen.h"
#include "app/menu_host.h"
#include "app/windows/items_window.h"
#include "app/windows/talk_window.h"
#include "core/game/game.h"
#include "core/game/tomes.h"

namespace ors::app {

class Adventure : public MenuHost {
public:
    /// The author of a tome who tries it sees only saved games of this tome.
    Adventure(const core::GameFiles& files, core::PlayerFiles& player_files, Ui& ui,
              Settings& settings, std::uint32_t seed, bool is_trial = false);

    /// Begins the tome, or goes on with it if the party is already inside.
    void begin(core::TomeFile file, core::Ruleset rules);

    /// Goes on with the rules and draws everything. Call it once per frame.
    void frame();
    bool is_over() const { return play_.done(); }

    /// The program may be closed now, and next time it goes on from this place. If the rules are
    /// in the middle of something, the last place has to do: it is not older than a minute.
    void remember_place();

    Music::Theme music() const {
        return game_.in_combat() ? Music::Theme::Battle : Music::Theme::Map;
    }

    core::Game& game() { return game_; }
    AdventureScreen& screen() { return screen_; }

    core::Task<core::CreaturePtr> choose_creature(
        std::vector<core::CreaturePtr> creatures) override;
    void show_map() override;
    core::Task<> show_ground() override;
    core::Task<> show_talk(core::Talk& talk) override;
    core::Task<> show_shop(const core::Shop& shop) override;
    core::Task<> show_moment(core::Moment moment) override;
    core::Task<> play_effect(core::Effect effect) override;
    core::Task<> animate(core::CreaturePtr creature, std::string film, int frames) override;
    void show_line(const core::Message& message) override;
    void light_runes(std::vector<int> runes) override;

private:
    bool offers(const core::SavedGame& game) const override;
    void change_settings();
    core::Task<> play();
    /// Real time goes on. True if a script has moved the party.
    core::Task<bool> tick();
    core::Task<> obey(Command command);
    core::Task<> obey_on_map(Command command);
    core::Task<> obey_in_battle(Command command);
    core::Task<> show_menu();
    core::Task<> save_game();
    /// PNG
    std::string take_picture();
    /// The log tells where the party was when something happened.
    void log_progress(std::string_view event) const;
    core::Task<> quit();
    void leave() { game_.state = core::Game::State::LeftTome; }
    core::Task<> wait(double seconds);
    core::Task<> roll_dice(FightPanel::Rolling what, bool many);
    core::Task<> show_items(ItemsWindow::Page page);
    core::Task<> carry_out(ItemsWindow& window, ItemsWindow::Request request);
    core::Task<bool> move(core::ItemMove item);
    core::Task<> show_skills();
    core::Task<> use_quick_skill(core::CreaturePtr target);

    static constexpr double seconds_to_remember = 60;

    const bool is_trial_;
    core::Game game_;
    AdventureScreen screen_;
    double next_step_ = 0;
    double next_tick_ = 0;
    bool waits_ = false;                        // for a command
    double remembered_ = -seconds_to_remember;  // when it was
    core::Task<> play_;                         // the last one: it uses everything above
};

}  // namespace ors::app
