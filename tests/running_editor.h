// The editor of tomes in a hidden window: a robot works in it, and the tests look at the tome.
// With ORS_SHOTS=<folder> in the environment the windows are saved there as pictures.
#pragma once

#include <SDL3/SDL.h>
#include <doctest/doctest.h>

#include <format>
#include <memory>
#include <string>
#include <string_view>
#include <vector>

#include "creator/editor.h"

namespace ors::tests {

class RunningEditor {
public:
    explicit RunningEditor(const std::string& tome = {}, const std::string& community = {},
                           l10n::Language language = l10n::Language::English) {
        app::Options options;
        options.tome = tome;
        options.community_folder = community;
        options.language = language;
        begin(options);
    }
    explicit RunningEditor(const app::Options& options) { begin(options); }
    ~RunningEditor() {
        editor_.reset();
        SDL_Quit();
    }
    RunningEditor(const RunningEditor&) = delete;
    RunningEditor& operator=(const RunningEditor&) = delete;

    void play(const std::string& script) {
        INFO(script);
        REQUIRE(editor_->robot()->add(script + "\nwait 2"));
        while (editor_->draw_frame() == SDL_APP_CONTINUE) {
        }
        REQUIRE_FALSE(editor_->robot()->has_failed());
    }
    void send(const SDL_Event& event) { editor_->handle_event(event); }
    /// Files from the disk fall into the window.
    void drop(const std::vector<std::string>& paths) {
        for (const std::string& path : paths) {
            SDL_Event event{};
            event.type = SDL_EVENT_DROP_FILE;
            event.drop.data = path.c_str();
            send(event);
        }
        SDL_Event event{};
        event.type = SDL_EVENT_DROP_COMPLETE;
        send(event);
        play("wait 4");
    }
    void shot(const std::string& name) {
        if (const char* folder = SDL_getenv("ORS_SHOTS")) {
            play(std::format("shot \"{}/{}.png\"", folder, name));
        }
    }

    creator::Workshop& workshop() { return editor_->workshop(); }
    creator::Desk& desk() { return workshop().desk(); }
    creator::Document& document() { return desk().document(); }
    core::Tome& tome() { return *document().tome(); }
    core::PlayerFiles& player_files() { return editor_->player_files(); }
    const creator::Memory& memory() { return editor_->memory(); }

private:
    void begin(app::Options options) {
        options.robot = true;
        editor_ = creator::Editor::create(options);
        REQUIRE(editor_);
        play("wait 3");
    }

    std::unique_ptr<creator::Editor> editor_;
};

}  // namespace ors::tests
