#include "creator/workshop.h"

#include <imgui_internal.h>

#include <algorithm>
#include <array>
#include <set>
#include <utility>

#include "core/game/corrections.h"
#include "core/game/saves.h"
#include "core/game/tome_package.h"
#include "core/game/tomes.h"
#include "core/log.h"
#include "core/text.h"
#include "core/world.h"
#include "creator/commands.h"
#include "creator/library_dialog.h"
#include "creator/needs.h"
#include "creator/tome_dialogs.h"

namespace ors::creator {
namespace {

/// Shelves of all worlds that are there.
std::vector<std::string> shelves_of_worlds(const core::GameFiles& files) {
    std::vector<std::string> shelves;
    for (const core::World& world : core::load_worlds(files)) {
        shelves.push_back(core::folder_of_world("Tomes", world.folder));
    }
    if (shelves.empty()) {
        shelves.emplace_back("Tomes");
    }
    return shelves;
}

/// The one for a tome from this folder. Tomes lie on it, and a few of them are in the library.
std::string shelf_of(const core::GameFiles& files, const std::string& folder) {
    const std::string shelf = core::folder_of_world("Tomes", folder);
    const std::vector<std::string> shelves = shelves_of_worlds(files);
    if (std::ranges::find(shelves, shelf) != shelves.end() || !core::is_community(folder)) {
        return shelf;
    }
    // No world has it. Any one will do, the tome cannot be saved there without a question.
    const auto first = std::ranges::find_if(
        shelves, [](const std::string& name) { return core::is_community(name); });
    return first == shelves.end() ? shelf : *first;
}

}  // namespace

Workshop::Workshop(const Gui& gui, core::GameFiles game, core::PlayerFiles& own, Memory& memory,
                   Gallery::Settings settings, engine::FileDialog& file_dialog)
    : gui_(gui),
      memory_(memory),
      settings_(settings),
      desk_(gui, std::move(game), own, memory, settings),
      trees_(desk_),
      sheets_(desk_),
      library_(desk_, settings),
      search_(desk_),
      files_(desk_),
      file_dialog_(file_dialog),
      shelves_(shelves_of_worlds(desk_.files())),
      copies_(own),
      dialogs_(scheduler_) {
    const auto read = [this](const std::string& name) { return desk_.files().read(name); };
    desk_.put(Document::create(read, false), "Tomes");
}

std::string Workshop::title() const {
    return desk_.document().tome()->name + (desk_.is_saved() ? "" : "*");
}

// ------------------------------------------------------------------------------ Frames

void Workshop::frame() {
    scheduler_.update();
    desk_.gallery().begin_frame(desk_.folder(), ImGui::GetIO().DeltaTime);
    library_.begin_frame();
    draw_menu_bar();
    const ImGuiID middle = arrange_windows();
    trees_.frame();
    sheets_.frame(middle);
    library_.frame();
    search_.frame();
    files_.frame(middle);
    fulfil_wishes();
    dialogs_.frame(gui_);
    if (dialogs_.empty()) {
        take_global_keys();
    }
    desk_.do_work();
    if (!ImGui::IsAnyItemActive()) {
        desk_.document().commit();  // the author has left the field or has let the button go
    }
    follow_changes();
}

void Workshop::fulfil_wishes() {
    if (const auto place = desk_.take_kept()) {
        run(save_to_library(*place));
    }
    if (const auto wish = library_.take_wish()) {
        using Wish = LibraryWindow::Wish::Kind;
        run(wish->kind == Wish::OpenTome ? open_known(wish->file.path())
            : wish->kind == Wish::Add    ? fill_library({})
                                         : remove_from_library(wish->file));
    }
    if (const auto wish = files_.take_wish()) {
        run(wish->kind == FilesWindow::Wish::Kind::Pack ? pack_tome() : remove_file(wish->file));
    }
    if (auto request = desk_.take_file_request()) {
        run(add_files(std::move(*request), {}));
    }
}

/// The trees are on the right like in the original, Am_mdi.Frm:3753. The library and the search are
/// on the left, all other windows are tabs in the middle.
ImGuiID Workshop::arrange_windows() {
    constexpr ImGuiID space = 1;
    // An author who has moved the windows finds them at the same places next time.
    if (std::exchange(forgets_layout_, false) || ImGui::DockBuilderGetNode(space) == nullptr) {
        ImGui::DockBuilderRemoveNode(space);
        ImGui::DockBuilderAddNode(space, ImGuiDockNodeFlags_DockSpace);
        ImGui::DockBuilderSetNodeSize(space, ImGui::GetMainViewport()->WorkSize);
        ImGuiID middle = 0;
        ImGuiID above = 0;
        ImGuiID below = 0;
        const ImGuiID right =
            ImGui::DockBuilderSplitNode(space, ImGuiDir_Right, 0.28F, nullptr, &middle);
        const ImGuiID left =
            ImGui::DockBuilderSplitNode(middle, ImGuiDir_Left, 0.33F, nullptr, &middle);
        ImGui::DockBuilderSplitNode(right, ImGuiDir_Up, 0.4F, &above, &below);
        ImGui::DockBuilderDockWindow(LibraryWindow::window, left);
        ImGui::DockBuilderDockWindow(SearchWindow::window, left);
        ImGui::DockBuilderDockWindow(FilesWindow::window, middle);
        ImGui::DockBuilderDockWindow(Trees::tome_window, above);
        ImGui::DockBuilderDockWindow(Trees::area_window, below);
        ImGui::DockBuilderFinish(space);
    }
    ImGui::DockSpaceOverViewport(space);
    return ImGui::DockBuilderGetCentralNode(space)->ID;
}

void Workshop::draw_menu_bar() {
    if (!ImGui::BeginMainMenuBar()) {
        return;
    }
    if (gui_.begin_menu("menu.file")) {
        draw_file_menu();
        ImGui::EndMenu();
    }
    if (gui_.begin_menu("menu.edit")) {
        draw_edit_menu();
        ImGui::EndMenu();
    }
    if (gui_.begin_menu("menu.search")) {
        draw_search_menu();
        ImGui::EndMenu();
    }
    if (gui_.begin_menu("menu.options")) {
        draw_options_menu();
        ImGui::EndMenu();
    }
    if (gui_.begin_menu("menu.windows")) {
        if (gui_.menu_item("menu.library", "Ctrl+L", true, library_.is_open())) {
            library_.open(!library_.is_open());
        }
        if (gui_.menu_item("menu.files", "Ctrl+Shift+F", true, files_.is_open())) {
            files_.open(!files_.is_open());
        }
        sheets_.draw_menu();
        ImGui::EndMenu();
    }
    if (gui_.begin_menu("menu.help")) {
        if (gui_.menu_item("menu.about")) {
            run(show_about());
        }
        ImGui::EndMenu();
    }
    if (start_game_) {
        if (gui_.menu_item("menu.play")) {
            run(play_tome());
        }
        gui_.explain("menu.play");
    }
    ImGui::EndMainMenuBar();
}

void Workshop::draw_file_menu() {
    if (gui_.menu_item("menu.new", "Ctrl+N")) {
        run(make_tome());
    }
    if (gui_.menu_item("menu.wizard")) {
        run(make_tome_with_wizard());
    }
    if (gui_.menu_item("menu.open", "Ctrl+O")) {
        run(choose_tome());
    }
    if (ImGui::IsWindowAppearing()) {
        has_found_copies_ = !copies_.find().empty();
    }
    if (gui_.menu_item("menu.unsaved", nullptr, has_found_copies_)) {
        run(open_copy());
    }
    if (gui_.begin_menu("menu.recent", !memory_.recent.empty())) {
        for (const std::string& name : std::vector(memory_.recent)) {
            if (ImGui::MenuItem(name.c_str())) {
                run(open_known(name));
            }
            gui_.note("recent " + name);
        }
        ImGui::EndMenu();
    }
    ImGui::Separator();
    if (gui_.menu_item("menu.save", "Ctrl+S")) {
        run(save_tome(false));
    }
    if (gui_.menu_item("menu.save_as", "Ctrl+Shift+S")) {
        run(save_tome(true));
    }
    if (view_folder_ && gui_.menu_item("menu.show_folder", nullptr, desk_.is_own())) {
        view_folder_(own_folder_ + desk_.document().folder());
    }
    ImGui::Separator();
    if (gui_.menu_item("menu.pack")) {
        run(pack_tome());
    }
    if (gui_.menu_item("menu.open_package")) {
        run(open_package({}));
    }
    ImGui::Separator();
    if (gui_.menu_item("menu.exit", "Alt+F4")) {
        leave();
    }
}

void Workshop::draw_edit_menu() {
    if (gui_.menu_item("menu.undo", "Ctrl+Z", desk_.document().can_undo())) {
        desk_.go_through_history(false);
    }
    if (gui_.menu_item("menu.redo", "Ctrl+Y", desk_.document().can_redo())) {
        desk_.go_through_history(true);
    }
    ImGui::Separator();
    draw_commands(desk_, desk_.chosen());
}

void Workshop::draw_search_menu() {
    if (gui_.menu_item("menu.find", "Ctrl+F")) {
        search_.open(true);
    }
    if (gui_.menu_item("menu.find_next", "F3")) {
        search_.go_on(1);
    }
    if (gui_.menu_item("menu.find_previous", "Shift+F3")) {
        search_.go_on(-1);
    }
    if (gui_.menu_item("menu.replace", "Ctrl+H")) {
        search_.open(true, true);
    }
}

void Workshop::draw_options_menu() {
    if (gui_.menu_item("menu.sorted", nullptr, true, memory_.sorted)) {
        memory_.sorted = !memory_.sorted;
    }
    if (gui_.menu_item("menu.usual_layout")) {
        forgets_layout_ = true;
    }
    if (gui_.begin_menu("menu.language")) {
        constexpr std::array names{"English", "Русский"};
        for (const l10n::Language language : l10n::all_languages) {
            const char* const name = names.at(static_cast<std::size_t>(language));
            if (ImGui::MenuItem(name, nullptr, gui_.language() == language)) {
                memory_.language = language;
            }
            gui_.note("language " + std::string(l10n::language_code(language)));
        }
        ImGui::EndMenu();
    }
}

void Workshop::take_global_keys() {
    // A field that is active now keeps its own Ctrl+Z.
    const auto pressed = [](ImGuiKeyChord keys) {
        return ImGui::Shortcut(keys, ImGuiInputFlags_RouteGlobal);
    };
    if (pressed(ImGuiMod_Ctrl | ImGuiKey_N)) {
        run(make_tome());
    }
    if (pressed(ImGuiMod_Ctrl | ImGuiKey_O)) {
        run(choose_tome());
    }
    if (pressed(ImGuiMod_Ctrl | ImGuiKey_S)) {
        run(save_tome(false));
    }
    if (pressed(ImGuiMod_Ctrl | ImGuiMod_Shift | ImGuiKey_S)) {
        run(save_tome(true));
    }
    if (start_game_ && pressed(ImGuiKey_F5)) {
        run(play_tome());
    }
    if (pressed(ImGuiMod_Ctrl | ImGuiKey_L)) {
        library_.open(!library_.is_open());
    }
    if (pressed(ImGuiMod_Ctrl | ImGuiMod_Shift | ImGuiKey_F)) {
        files_.open(!files_.is_open());
    }
    if (pressed(ImGuiMod_Ctrl | ImGuiKey_F)) {
        search_.open(true);
    }
    if (pressed(ImGuiMod_Ctrl | ImGuiKey_H)) {
        search_.open(true, true);
    }
    if (pressed(ImGuiKey_F3)) {
        search_.go_on(1);
    }
    if (pressed(ImGuiMod_Shift | ImGuiKey_F3)) {
        search_.go_on(-1);
    }
    if (pressed(ImGuiMod_Ctrl | ImGuiKey_Z)) {
        desk_.go_through_history(false);
    }
    if (pressed(ImGuiMod_Ctrl | ImGuiKey_Y) ||
        pressed(ImGuiMod_Ctrl | ImGuiMod_Shift | ImGuiKey_Z)) {
        desk_.go_through_history(true);
    }
}

// ------------------------------------------------------------------------------- Rules

void Workshop::run(core::Task<> rule) {
    if (rule_.done()) {
        rule_ = std::move(rule);
        rule_.start();
    }
}

void Workshop::leave() {
    if (needs_copy()) {
        write_copy();  // the system may not wait for the answer
    }
    run(finish());
}

core::Task<> Workshop::finish() {
    is_over_ = co_await may_leave();
    if (is_over_) {
        copies_.forget();
    }
}

core::Task<> Workshop::say(std::string text) {
    Question question("message.title", std::move(text), {"button.ok"});
    co_await dialogs_.show(question);
}

core::Task<> Workshop::show_about() { co_await say(gui_.text("about.text")); }

core::Task<bool> Workshop::may_leave() {
    desk_.document().commit();
    if (desk_.is_saved()) {
        co_return true;
    }
    Question question("unsaved.title",
                      gui_.text("unsaved.question", {{"tome", desk_.document().tome()->name}}),
                      {"button.save", "button.forget", "button.cancel"});
    co_await dialogs_.show(question);
    if (question.answer() == "button.save") {
        co_return co_await save(false);
    }
    co_return question.answer() == "button.forget";
}

core::Task<> Workshop::make_tome() {
    if (!co_await may_leave()) {
        co_return;
    }
    std::string shelf = shelves_.front();
    if (shelves_.size() > 1) {
        NewDialog dialog(shelves_);
        co_await dialogs_.show(dialog);
        if (!dialog.choice()) {
            co_return;
        }
        shelf = *dialog.choice();
    }
    const auto read = [this](const std::string& name) { return desk_.files().read(name); };
    desk_.put(Document::create(read, core::is_community(shelf)), shelf);
    sheets_.close_all();
}

/// Uber Wizard.frm:480
core::Task<> Workshop::make_tome_with_wizard() {
    if (!co_await may_leave()) {
        co_return;
    }
    if (wizard_ && wizard_library_ == desk_.library()) {
        wizard_->open_again();
    } else {
        wizard_ = std::make_unique<WizardDialog>(gui_, desk_.files(), settings_);
        wizard_library_ = desk_.library();
    }
    co_await dialogs_.show(*wizard_);
    if (!wizard_->is_confirmed()) {
        co_return;
    }
    core::vb::Random random(desk_.new_seed());
    core::MadeTome made = wizard_->make(random);
    desk_.put(Document::of(std::move(made.tome), core::is_community(wizard_->world())),
              core::folder_of_world("Tomes", wizard_->world()));
    sheets_.close_all();
    const core::Tome& tome = *desk_.document().tome();
    desk_.open_map({{Kind::Area, tome.area_index}, {Kind::Map, tome.map_index}});
    for (const std::string& folder : wizard_->own_folders()) {
        desk_.bring_files({Object(desk_.document().tome()), folder});
    }
    std::string names;
    for (const std::string& name : std::set(made.left_out.begin(), made.left_out.end())) {
        names += (names.empty() ? "" : ", ") + name;
    }
    if (!names.empty()) {
        co_await say(gui_.text("wizard.left_out", {{"names", names}}));
    }
}

core::Task<> Workshop::choose_tome() {
    if (!co_await may_leave()) {
        co_return;
    }
    desk_.look_around();
    OpenDialog dialog(list_tomes_on_shelves(desk_.files(), desk_.own_files()));
    co_await dialogs_.show(dialog);
    if (dialog.choice() && !open_file(dialog.choice()->folder, dialog.choice()->file)) {
        co_await say(gui_.text("open.failed", {{"file", dialog.choice()->file}}));
    }
}

core::Task<> Workshop::open_known(std::string name) {
    if (!co_await may_leave()) {
        co_return;
    }
    desk_.look_around();
    if (!open_file(std::string(core::folder_of(name)), std::string(core::name_of(name)))) {
        memory_.forget_tome(name);
        co_await say(gui_.text("open.failed", {{"file", name}}));
    }
}

bool Workshop::open_file(const std::string& folder, const std::string& file) {
    const auto read = [this](const std::string& name) { return desk_.files().read(name); };
    // A copy of a tome of the game has to be as good as the tome itself.
    const bool is_of_game =
        core::owner_of_folder(desk_.files(), desk_.own_files(), folder) == core::FolderOwner::Game;
    auto document = Document::open(read, folder, file, is_of_game && core::has_corrections(folder));
    if (!document) {
        return false;
    }
    desk_.put(std::move(document), shelf_of(desk_.files(), folder));
    sheets_.close_all();
    memory_.remember_tome(folder + "/" + file);
    return true;
}

bool Workshop::open(const std::string& name) {
    const std::vector<TomeOnShelf> tomes = list_tomes_on_shelves(desk_.files(), desk_.own_files());
    const auto found = std::ranges::find_if(tomes, [&](const TomeOnShelf& tome) {
        return core::equal_ignoring_case(tome.name, name) ||
               core::equal_ignoring_case(tome.folder, name) ||
               core::equal_ignoring_case(tome.folder + "/" + tome.file, name);
    });
    return found != tomes.end() && open_file(found->folder, found->file);
}

core::Task<> Workshop::save_tome(bool as_new) { co_await save(as_new); }

core::Task<bool> Workshop::put_on_disk() {
    desk_.document().commit();
    const bool is_there = !desk_.document().folder().empty() && desk_.is_saved();
    co_return is_there || co_await save(false);
}

/// The original opened only the game, and the author had to look for the tome. Am_mdi.Frm:3219
core::Task<> Workshop::play_tome() {
    if (!co_await put_on_disk()) {
        co_return;
    }
    const std::string reason = start_game_(desk_.document().folder());
    if (!reason.empty()) {
        co_await say(gui_.text("play.failed", {{"reason", reason}}));
    }
}

core::Task<bool> Workshop::save(bool as_new) {
    Document& document = desk_.document();
    const std::string old_folder = document.folder();
    std::string folder = old_folder;
    std::string file = document.file();
    if (as_new || !desk_.is_own()) {
        desk_.look_around();
        const std::string name = old_folder.empty() ? core::file_name_for(document.tome()->name)
                                                    : file.substr(0, file.rfind('.'));
        SaveDialog dialog(desk_.files(), desk_.own_files(), desk_.shelf(), name);
        co_await dialogs_.show(dialog);
        if (dialog.choice().empty()) {
            co_return false;
        }
        folder = desk_.shelf() + "/" + dialog.choice();
        file = dialog.choice() + ".tom";
    }
    if (folder != old_folder && !old_folder.empty()) {
        // Pictures and sounds of the tome belong to it, and areas that the editor cannot read.
        const auto& areas = document.tome()->areas;
        for (const std::string& name : desk_.files().files_in(old_folder)) {
            const std::string lower = core::to_lower(name);
            const bool is_closed_area = std::ranges::any_of(areas, [&](const auto& area) {
                return !area->plot && core::to_lower(area->file_name) == lower;
            });
            if (lower.ends_with(".tom") || (lower.ends_with(".rsa") && !is_closed_area) ||
                desk_.is_brought(name)) {
                continue;
            }
            if (const auto bytes = desk_.files().read(old_folder + "/" + name)) {
                desk_.own_files().write(folder + "/" + name, *bytes);
            }
        }
    }
    desk_.write_files(folder);
    if (!document.save(desk_.own_files(), folder, file)) {
        co_await say(gui_.text("save.failed", {{"file", file}}));
        co_return false;
    }
    core::renew_tome(desk_.own_files(), {.folder = folder, .file = file});
    desk_.look_around();
    memory_.remember_tome(folder + "/" + file);
    co_return true;
}

// ----------------------------------------------------------------------------- Library

/// Am_mdi.Frm:1847
core::Task<> Workshop::save_to_library(Path place) {
    const Object object = desk_.document().find(place);
    if (!object) {
        co_return;
    }
    std::string name;
    object.visit([&](const auto& part) {
        if constexpr (requires { part.name; }) {
            name = part.name;
        }
    });
    KeepDialog dialog(
        desk_.library(),
        {.folder = library_folder_, .name = std::move(name), .kind = place.back().kind});
    co_await dialogs_.show(dialog);
    if (!dialog.choice()) {
        co_return;
    }
    const LibraryFile& file = *dialog.choice();
    library_folder_ = file.folder;
    wizard_.reset();  // it has read the former file
    bool done = write_library(desk_.own_files(), file, object);
    // Another tome would not find what is in the folder of this one, and a tome of 2004 nothing of
    // 2.6.x.
    const std::string folder(core::folder_of(own_path(file)));
    for (const auto& [short_name, source] :
         files_to_take(desk_.files(), needs_of(object), desk_.folder(), file.place())) {
        const auto bytes = desk_.files().read(source);
        done = bytes && desk_.own_files().write(folder + "/" + short_name, *bytes) && done;
    }
    desk_.look_around();
    if (!done) {
        co_await say(gui_.text("keep.failed", {{"file", own_path(file)}}));
    }
}

core::Task<> Workshop::remove_from_library(LibraryFile file) {
    Question question("library.remove",
                      gui_.text("library.really_remove", {{"file", own_path(file)}}),
                      {"button.delete", "button.cancel"});
    co_await dialogs_.show(question);
    if (question.answer() == "button.delete") {
        desk_.own_files().remove(own_path(file));
        desk_.look_around();
    }
}

}  // namespace ors::creator
