#include "creator/editor.h"

#include <backends/imgui_impl_sdl3.h>
#include <backends/imgui_impl_sdlrenderer3.h>

#include <algorithm>
#include <format>
#include <utility>

#include "app/fatal_error.h"
#include "app/game_folder.h"
#include "app/player_folder.h"
#include "app/settings.h"
#include "app/strings.h"
#include "core/log.h"
#include "engine/storage.h"
#include "engine/video.h"

namespace ors::creator {
namespace {

constexpr const char* strings_folder = "creator/l10n";

void report(const app::Options& options, const std::string& text) {
    core::log_error("{}", text);
    if (!options.plays_by_itself()) {  // nobody would close the dialog
        app::show_fatal_error(text);
    }
}

/// Nothing if the script is wrong or cannot be read.
std::optional<Robot> make_robot(const app::Options& options) {
    std::string script;
    if (options.smoke_test) {
        script = "wait 5\n";
        if (!options.screenshot.empty()) {
            script += "shot \"" + options.screenshot + "\"";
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

std::unique_ptr<Editor> Editor::create(const app::Options& options) {
    std::unique_ptr<core::PlayerFiles> player_files = app::open_player_files(options);
    const app::Settings settings = app::Settings::load(*player_files);
    const Memory memory = Memory::load(*player_files);
    const l10n::Language language = options.language    ? *options.language
                                    : memory.language   ? *memory.language
                                    : settings.language ? *settings.language
                                                        : app::system_language();
    auto strings = app::load_strings(language, strings_folder);
    if (!strings) {
        // The only phrase that is not in the table: there is no table.
        report(options, "The files of the editor are missing or damaged.");
        return nullptr;
    }
    core::GameFiles files = app::open_game_folder(
        options.data_folder,
        options.community_folder.empty() ? settings.community : options.community_folder);
    if (files.empty()) {
        report(options, strings->text("app.no_game_files"));
        return nullptr;
    }
    std::unique_ptr<Editor> editor(
        new Editor(options, std::move(player_files), std::move(*strings)));
    editor->memory_ = editor->saved_memory_ = memory;
    if (options.plays_by_itself()) {
        editor->robot_ = make_robot(options);
        if (!editor->robot_) {
            return nullptr;
        }
    }
    if (!editor->open_window()) {
        report(options, editor->strings_.text("app.start_failed", {{"reason", SDL_GetError()}}));
        return nullptr;
    }
    engine::FileDialog& file_dialog =
        editor->file_dialog_.emplace(editor->window_.get(), options.plays_by_itself());
    if (editor->robot_) {
        editor->robot_->set_file_dialog(file_dialog);
    }
    editor->gui_.emplace(editor->strings_, editor->robot());
    using Output = engine::Audio::Output;
    const Gallery::Settings gallery{
        .renderer = editor->renderer_.get(),
        .output = options.plays_by_itself() ? Output::None : Output::Device};
    editor->workshop_ =
        std::make_unique<Workshop>(*editor->gui_, std::move(files), *editor->player_files_,
                                   editor->memory_, gallery, file_dialog);
    editor->workshop_->desk().set_seed(
        options.seed                ? *options.seed
        : options.plays_by_itself() ? 1
                                    : static_cast<std::uint32_t>(SDL_GetPerformanceCounter()));
    if (!options.plays_by_itself()) {
        editor->workshop_->set_own_folder(app::player_folder(options));
        editor->workshop_->set_folder_viewer([](const std::string& path) {
            if (!SDL_OpenURL(engine::file_address(path).c_str())) {
                core::log_warning("Cannot show {}: {}", path, SDL_GetError());
            }
        });
    }
    editor->workshop_->set_game(
        [whole = editor.get()](const std::string& folder) { return whole->start_game(folder); });
    if (!options.tome.empty() && !editor->workshop_->open(options.tome)) {
        core::log_error("There is no tome {}", options.tome);
        return nullptr;
    }
    editor->workshop_->offer_copies();
    editor->last_event_ = SDL_GetTicksNS();
    return editor;
}

Editor::Editor(app::Options options, std::unique_ptr<core::PlayerFiles> player_files,
               l10n::StringTable strings)
    : options_(std::move(options)),
      player_files_(std::move(player_files)),
      strings_(std::move(strings)) {}

std::vector<std::string> trial_of(const std::string& tome_folder, const app::Options& options) {
    std::vector<std::string> command{engine::path_of_program("openrunesword"), "--tome",
                                     tome_folder, "--trial"};
    const auto add = [&](const char* name, const std::string& value) {
        if (!value.empty()) {
            command.insert(command.end(), {name, value});
        }
    };
    add("--data", options.data_folder);
    add("--community", options.community_folder);
    add("--player", options.player_folder);
    return command;
}

std::string Editor::start_game(const std::string& tome_folder) {
    if (robot_) {
        core::log_info("The game would begin {}", tome_folder);
        return {};
    }
    return game_.start(trial_of(tome_folder, options_)) ? std::string() : SDL_GetError();
}

Editor::~Editor() {
    if (workshop_ && !robot_) {
        ImGui::GetIO().WantSaveIniSettings = true;  // it waits some seconds after every change
        follow_memory();
    }
    workshop_.reset();
    if (ImGui::GetCurrentContext() != nullptr) {
        if (ImGui::GetIO().BackendRendererUserData != nullptr) {
            ImGui_ImplSDLRenderer3_Shutdown();
        }
        if (ImGui::GetIO().BackendPlatformUserData != nullptr) {
            ImGui_ImplSDL3_Shutdown();
        }
        ImGui::DestroyContext();
    }
}

bool Editor::open_window() {
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        return false;
    }
    const float scale = std::max(SDL_GetDisplayContentScale(SDL_GetPrimaryDisplay()), 1.0F);
    SDL_Point size{static_cast<int>(1280 * scale), static_cast<int>(800 * scale)};
    if (options_.window_size.x > 0 && options_.window_size.y > 0) {
        size = options_.window_size;
    } else if (memory_.width > 0 && memory_.height > 0) {
        size = {memory_.width, memory_.height};
    }
    SDL_WindowFlags flags = SDL_WINDOW_RESIZABLE | SDL_WINDOW_HIGH_PIXEL_DENSITY;
    if (options_.plays_by_itself()) {
        flags |= SDL_WINDOW_HIDDEN;
    } else if (memory_.maximized) {
        flags |= SDL_WINDOW_MAXIMIZED;
    }
    window_.reset(SDL_CreateWindow(strings_.text("app.name").c_str(), size.x, size.y, flags));
    if (!window_) {
        return false;
    }
    engine::set_icon(window_.get(), "creator/icon.png");
    renderer_.reset(SDL_CreateRenderer(window_.get(), nullptr));
    if (!renderer_) {
        return false;
    }
    if (!options_.plays_by_itself() && !SDL_SetRenderVSync(renderer_.get(), 1)) {
        core::log_warning("No vertical sync: {}", SDL_GetError());
    }

    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    // Keep Ctrl as shown in the menus and used in scripts. ImGui swaps it with Cmd on macOS.
    io.ConfigMacOSXBehaviors = false;
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard | ImGuiConfigFlags_DockingEnable;
    io.IniFilename = nullptr;  // see follow_memory()
    if (!memory_.layout.empty()) {
        ImGui::LoadIniSettingsFromMemory(memory_.layout.c_str(), memory_.layout.size());
    }
    apply_scale();
    return ImGui_ImplSDL3_InitForSDLRenderer(window_.get(), renderer_.get()) &&
           ImGui_ImplSDLRenderer3_Init(renderer_.get()) && load_fonts();
}

bool Editor::load_fonts() {
    // The first one is for everything, the last one for scripts, see code_font().
    constexpr std::array files{"creator/fonts/PTSans-Regular.ttf",
                               "creator/fonts/PTMono-Regular.ttf"};
    for (std::size_t i = 0; i < files.size(); ++i) {
        auto bytes = engine::read_asset(files.at(i));
        if (!bytes) {
            return false;
        }
        std::string& font = fonts_.at(i) = std::move(*bytes);
        ImFontConfig config;
        config.FontDataOwnedByAtlas = false;
        ImGui::GetIO().Fonts->AddFontFromMemoryTTF(font.data(), static_cast<int>(font.size()), 0,
                                                   &config);
    }
    return true;
}

void Editor::apply_scale() {
    // A robot sees the same on every display.
    const float density = SDL_GetWindowPixelDensity(window_.get());
    const float scale = robot_ ? 1 : SDL_GetWindowDisplayScale(window_.get()) / density;
    ImGuiStyle style;
    ImGui::StyleColorsDark(&style);
    style.Colors[ImGuiCol_PopupBg].w = 1;  // small pictures are hard to see above other things
    style.FontSizeBase = 19;
    style.FrameRounding = 3;
    style.GrabRounding = 3;
    style.TabRounding = 3;
    style.PopupRounding = 3;
    style.FrameBorderSize = 1;
    style.FramePadding = {6, 3};
    style.ScaleAllSizes(std::max(scale, 0.5F));
    style.FontScaleDpi = std::max(scale, 0.5F);
    ImGui::GetStyle() = style;
}

void Editor::follow_memory() {
    if (ImGui::GetIO().WantSaveIniSettings) {
        ImGui::GetIO().WantSaveIniSettings = false;
        memory_.layout = ImGui::SaveIniSettingsToMemory();
    }
    if (memory_ == saved_memory_) {
        return;
    }
    if (memory_.language && *memory_.language != strings_.language()) {
        if (auto strings = app::load_strings(*memory_.language, strings_folder)) {
            strings_ = std::move(*strings);
        }
    }
    saved_memory_ = memory_;
    memory_.save(*player_files_);
}

void Editor::follow_title() {
    std::string title = std::format("{} - {}", workshop_->title(), strings_.text("app.name"));
    if (title != title_) {
        title_ = std::move(title);
        SDL_SetWindowTitle(window_.get(), title_.c_str());
    }
}

SDL_AppResult Editor::handle_event(const SDL_Event& event) {
    last_event_ = SDL_GetTicksNS();
    switch (event.type) {
        case SDL_EVENT_QUIT: workshop_->leave(); return SDL_APP_CONTINUE;
        case SDL_EVENT_WINDOW_DISPLAY_SCALE_CHANGED: apply_scale(); break;
        case SDL_EVENT_RENDER_DEVICE_RESET:  // the graphics chip has lost all letters
            ImGui_ImplSDLRenderer3_DestroyDeviceObjects();
            ImGui_ImplSDLRenderer3_CreateDeviceObjects();
            workshop_->desk().gallery().forget();
            break;
        case SDL_EVENT_WINDOW_FOCUS_GAINED: workshop_->desk().look_around(); break;
        case SDL_EVENT_DROP_FILE: fallen_files_.emplace_back(event.drop.data); break;
        case SDL_EVENT_DROP_COMPLETE:
            workshop_->take_files(std::exchange(fallen_files_, {}));
            break;
        case SDL_EVENT_WINDOW_MAXIMIZED: memory_.maximized = true; break;
        case SDL_EVENT_WINDOW_RESTORED: memory_.maximized = false; break;
        case SDL_EVENT_WINDOW_RESIZED:
            if (!memory_.maximized) {
                memory_.width = event.window.data1;
                memory_.height = event.window.data2;
            }
            break;
        default: break;
    }
    if (!robot_) {
        ImGui_ImplSDL3_ProcessEvent(&event);
    }
    return SDL_APP_CONTINUE;
}

void Editor::rest_or_work() {
    if (robot_) {
        return;
    }
    // Hints appear and cursors blink a while after the last event.
    constexpr Uint64 awake = 3 * Uint64{SDL_NS_PER_SECOND};
    const bool rests = SDL_GetTicksNS() - last_event_ > awake && !workshop_->needs_copy();
    if (rests != rests_) {
        rests_ = rests;
        SDL_SetHint(SDL_HINT_MAIN_CALLBACK_RATE, rests ? "waitevent" : "0");
    }
}

SDL_AppResult Editor::go_on() {
    const Uint64 end = SDL_GetTicksNS() + SDL_NS_PER_SECOND / 60;
    SDL_AppResult result = draw_frame();
    while (robot_ && result == SDL_APP_CONTINUE && SDL_GetTicksNS() < end) {
        result = draw_frame();
    }
    rest_or_work();
    return result;
}

SDL_AppResult Editor::draw_frame() {
    ImGuiIO& io = ImGui::GetIO();
    ImGui_ImplSDLRenderer3_NewFrame();
    ImGui_ImplSDL3_NewFrame();
    std::string screenshot;
    if (robot_) {
        io.DeltaTime = Robot::seconds_per_frame;
        if (!robot_->begin_frame(io)) {
            return robot_->has_failed() ? SDL_APP_FAILURE : SDL_APP_SUCCESS;
        }
        screenshot = robot_->screenshot();
    }
    ImGui::NewFrame();
    workshop_->frame();
    ImGui::Render();
    follow_memory();
    follow_title();

    // Nobody sees the frames of a robot that are not saved.
    if (!robot_ || !screenshot.empty() || options_.smoke_test) {
        // ImGui uses window coordinates. On Retina each point covers several pixels.
        SDL_SetRenderScale(renderer_.get(), io.DisplayFramebufferScale.x,
                           io.DisplayFramebufferScale.y);
        const ImVec4& ground = ImGui::GetStyle().Colors[ImGuiCol_WindowBg];
        SDL_SetRenderDrawColorFloat(renderer_.get(), ground.x, ground.y, ground.z, 1);
        SDL_RenderClear(renderer_.get());
        ImGui_ImplSDLRenderer3_RenderDrawData(ImGui::GetDrawData(), renderer_.get());
        if (!screenshot.empty() && !save_picture(screenshot)) {
            return SDL_APP_FAILURE;
        }
        SDL_RenderPresent(renderer_.get());
    }
    return workshop_->is_over() ? SDL_APP_SUCCESS : SDL_APP_CONTINUE;
}

bool Editor::save_picture(const std::string& file) {
    // It can be read back only before it is shown.
    const engine::SdlPtr<SDL_Surface> frame(SDL_RenderReadPixels(renderer_.get(), nullptr));
    if (!frame || !SDL_SavePNG(frame.get(), file.c_str())) {
        core::log_error("Cannot save {}: {}", file, SDL_GetError());
        return false;
    }
    core::log_info("Saved {}", file);
    return true;
}

}  // namespace ors::creator
