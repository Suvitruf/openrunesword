#include "app/window_host.h"

#include <utility>

#include "app/windows/choice_window.h"
#include "app/windows/dialog_window.h"
#include "app/windows/movie_window.h"
#include "app/windows/scene_window.h"
#include "app/windows/trace_window.h"

namespace ors::app {

WindowHost::WindowHost(Ui& ui, Settings& settings)
    : ui_(ui), settings_(settings), windows_(scheduler_) {}

void WindowHost::draw_frame() {
    clock_ += ui_.seconds();
    scheduler_.update();
    brief_.read_input(ui_);
    windows_.frame(ui_);
    brief_.draw(ui_);
}

core::Task<core::Answer> WindowHost::show(core::Dialog dialog) {
    DialogWindow window(std::move(dialog));
    co_await windows_.show(window);
    core::Answer answer = window.answer();
    answer.text = ui_.texts.answer(answer.text);
    co_return answer;
}

core::Task<> WindowHost::show_scene(core::Scene scene) {
    SceneWindow window(std::move(scene));
    co_await windows_.show(window);
}

core::Task<core::CreaturePtr> WindowHost::choose_creature(
    std::vector<core::CreaturePtr> creatures) {
    CreatureChoice window(std::move(creatures));
    co_await windows_.show(window);
    co_return window.answer();
}

core::Task<core::ItemPtr> WindowHost::choose_item(std::vector<core::ItemPtr> items) {
    ItemChoice window(std::move(items));
    co_await windows_.show(window);
    co_return window.answer();
}

void WindowHost::show_brief(core::CreaturePtr speaker, core::Message text) {
    brief_.add(std::move(speaker), std::move(text));
}

void WindowHost::refuse() { ui_.sounds.signal("pass"); }

// 2004:Dt.bas:176
core::Task<> WindowHost::play_sound(std::string name, bool wait) {
    constexpr double longest = 5;
    const int number = ui_.sounds.play(name);
    const double end = clock_ + longest;
    if (wait && number != 0) {
        co_await scheduler_.until([&] { return !ui_.sounds.is_playing(number) || clock_ >= end; });
    }
}

void WindowHost::play_music(std::string name) { ui_.sounds.play_music(name); }

core::Task<> WindowHost::play_video(std::string name) {
    // The original waited for ever if there was no such file.
    if (auto movie = ui_.pictures.movie(name)) {
        MovieWindow window(std::move(movie), ui_.sounds);
        co_await windows_.show(window);
    }
}

core::Task<bool> WindowHost::show_trace(std::string title, std::vector<std::string> lines) {
    TraceWindow window(std::move(title), std::move(lines));
    co_await windows_.show(window);
    settings_.debug = settings_.debug && !window.halted();
    co_return settings_.debug;
}

}  // namespace ors::app
