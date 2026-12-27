#include "app/lobby.h"

#include <algorithm>
#include <cstddef>
#include <iterator>
#include <optional>
#include <string>
#include <utility>

#include "app/border.h"
#include "app/date.h"
#include "app/game_folder.h"
#include "app/windows/credits_window.h"
#include "app/windows/gather_window.h"
#include "app/windows/licences_window.h"
#include "app/windows/options_window.h"
#include "core/game/character.h"
#include "core/game/saves.h"
#include "core/game/tome_package.h"
#include "core/log.h"
#include "core/text.h"
#include "engine/storage.h"

namespace ors::app {
namespace {

/// Others know the window as long as it is open.
class Known {
public:
    Known(TomesWindow*& place, TomesWindow& window) : place_(place) { place_ = &window; }
    ~Known() { place_ = nullptr; }
    Known(const Known&) = delete;
    Known& operator=(const Known&) = delete;

private:
    TomesWindow*& place_;
};

}  // namespace

void Lobby::Background::frame(Ui& ui) { draw_border(ui); }

Lobby::Lobby(Catalogue& catalogue, core::PlayerFiles& player_files, Ui& ui,
             engine::FileDialog& file_dialog, Settings& settings, std::uint32_t seed)
    : MenuHost(catalogue.files(), player_files, ui, settings),
      catalogue_(catalogue),
      worlds_(catalogue.worlds()),
      file_dialog_(file_dialog),
      game_(files_, *this, seed),
      run_(run()) {
    windows_.set_background(&background_);
    run_.start();
}

void Lobby::look_around() {
    if (tomes_window_ != nullptr) {
        tomes_window_->request({.kind = TomesWindow::Request::Kind::LookAround});
    }
}

void Lobby::take_file(std::string path) {
    if (tomes_window_ != nullptr) {
        tomes_window_->request(
            {.kind = TomesWindow::Request::Kind::Open, .package = std::move(path)});
    } else if (windows_.top() == &menu_) {
        package_ = std::move(path);
        menu_.choose(MenuItem::NewTome);
    }
}

const core::World* Lobby::world() const {
    const auto chosen =
        std::find_if(worlds_.begin(), worlds_.end(), [&](const core::World& candidate) {
            return core::equal_ignoring_case(candidate.folder, settings_.world);
        });
    return chosen != worlds_.end() ? &*chosen : worlds_.empty() ? nullptr : &worlds_.front();
}

void Lobby::open_next_world() {
    const auto place = static_cast<std::size_t>(world() - worlds_.data());
    settings_.world = worlds_[(place + 1) % worlds_.size()].folder;
}

void Lobby::show_pictures_of(std::string folder) {
    ui_.pictures.set_tome_folder(folder);
    ui_.sounds.set_tome_folder(std::move(folder));
}

core::Task<> Lobby::run() {
    co_await show_menu();
    if (!next_tome_) {
        CreditsWindow credits;
        co_await windows_.run(credits, [&](CreditsWindow::Request /*request*/) -> core::Task<> {
            LicencesWindow licences(engine::read_asset("LICENSES.txt").value_or(""));
            co_await windows_.show(licences);
        });
    }
}

core::Task<> Lobby::show_menu() {
    co_await windows_.run(menu_, [&](MenuItem item) -> core::Task<> {
        co_await obey(item);
        if (item == MenuItem::Quit || next_tome_) {
            menu_.close();
        }
    });
}

// 2004:Dt_Main.frm:5510
core::Task<> Lobby::obey(MenuItem item) {
    switch (item) {
        case MenuItem::NewTome: co_await choose_tome(); break;
        case MenuItem::SavedTomes: co_await load_game(); break;
        case MenuItem::Characters: co_await create_character(); break;
        case MenuItem::Options: co_await show_options(); break;
        default: break;
    }
}

core::Task<> Lobby::show_options() {
    OptionsWindow window(settings_, engine::FileDialog::has_folders ? &worlds_ : nullptr);
    co_await windows_.run(window, [&](OptionsWindow::Request /*request*/) -> core::Task<> {
        co_await choose_community();
    });
}

core::Task<> Lobby::choose_community() {
    file_dialog_.open_folder(ui_.texts.phrase("options.community_folder"), settings_.community);
    co_await scheduler_.until([&] { return file_dialog_.has_answer(); });
    const engine::FileDialog::Answer answer = file_dialog_.take_answer();
    const std::string folder = answer.file();
    if (!answer.error.empty()) {
        co_await say(core::Message::phrase("options.no_folder_window", {{"reason", answer.error}}));
    } else if (has_community_game(folder)) {
        settings_.community = folder;  // App opens the files in the next frame
    } else if (!folder.empty()) {
        co_await say(core::Message::phrase("options.not_community", {{"folder", folder}}));
    }
}

core::Task<> Lobby::choose_tome() {
    TomesWindow::Shelf shelf{.has_files = engine::FileDialog::has_files};
    const auto look_around = [&] {
        catalogue_.look_around();
        ui_.pictures.forget_tome();
        ui_.sounds.forget_tome();
        const core::World* const here = world();
        const std::string folder = here != nullptr ? here->folder : "Roster";
        shelf.world = worlds_.size() > 1 ? here : nullptr;
        if (here != nullptr) {
            shelf.stories = core::list_stories(files_, *here);
        }
        shelf.tomes.clear();
        std::ranges::copy_if(catalogue_.tomes(), std::back_inserter(shelf.tomes),
                             [&](const core::TomeFile& file) {
                                 return core::folder_of_world("Roster", file.folder) == folder;
                             });
        shelf.in_play.clear();
        for (const core::TomeFile& file : shelf.tomes) {
            shelf.in_play.push_back(core::find_copy(player_files_, file) != nullptr);
        }
    };
    look_around();
    TomesWindow window(shelf);
    const Known known(tomes_window_, window);
    if (!package_.empty()) {
        window.request(
            {.kind = TomesWindow::Request::Kind::Open, .package = std::exchange(package_, {})});
    }
    co_await windows_.run(window, [&](TomesWindow::Request request) -> core::Task<> {
        using Kind = TomesWindow::Request::Kind;
        core::TomeFile file = std::move(request.tome);
        switch (request.kind) {
            case Kind::Info: co_await tell_about(file); co_return;
            case Kind::NextWorld:
                open_next_world();
                look_around();
                window.begin_anew();
                co_return;
            case Kind::Delete:
                co_await delete_tome(std::move(file));
                look_around();
                co_return;
            case Kind::LookAround: {
                const std::optional<core::TomeFile> chosen = window.chosen();
                look_around();
                if (chosen) {
                    window.choose(*chosen);
                }
                co_return;
            }
            case Kind::Open:
                if (const auto opened = co_await open_package(std::move(request.package))) {
                    settings_.world = core::folder_of_world("Roster", opened->folder);
                    look_around();
                    window.begin_anew();
                    window.choose(*opened);
                }
                co_return;
            case Kind::Create: {
                auto created = co_await create_tome(std::move(file), request.wish);
                if (!created) {
                    co_return;
                }
                file = std::move(*created);
                look_around();
                window.choose(file);
                break;
            }
            case Kind::Play: break;
        }
        if (request.reset) {
            core::reset_tome(player_files_, file);
        }
        file.tome = core::open_tome(player_files_, file);
        if (file.tome->is(core::Tome::OnAdventure)) {
            next_tome_ = file;
        } else {
            co_await gather(file);
        }
        look_around();
        if (next_tome_) {
            window.close();
        }
    });
}

core::Task<> Lobby::tell_about(core::TomeFile file) {
    if (file.created == 0) {
        co_await say(
            core::Message::phrase("tomes.info", {{"folder", file.folder}, {"file", file.file}}));
    } else {
        co_await say(
            core::Message::phrase("tomes.own_info", {{"date", date_text(ui_.texts, file.created)},
                                                     {"folder", file.folder},
                                                     {"file", file.file}}));
    }
}

core::Task<> Lobby::delete_tome(core::TomeFile file) {
    // Whoever has made a tome in the editor does not get it back.
    const char* const question = file.created != 0 ? "tomes.delete" : "tomes.delete_own";
    if (co_await confirm(core::Message::phrase(question, {{"name", file.tome->name}}))) {
        core::delete_own_tome(player_files_, file);
    }
}

core::Task<std::optional<core::TomeFile>> Lobby::open_package(std::string path) {
    if (path.empty()) {
        file_dialog_.open_files(ui_.texts.phrase("package.title"), {},
                                {ui_.texts.phrase("package.files"), "zip"}, /*many=*/false);
        co_await scheduler_.until([&] { return file_dialog_.has_answer(); });
        const engine::FileDialog::Answer answer = file_dialog_.take_answer();
        if (!answer.error.empty()) {
            co_await say(core::Message::phrase("package.no_window", {{"reason", answer.error}}));
        }
        path = answer.file();
        if (path.empty()) {
            co_return std::nullopt;
        }
    }
    const auto bytes = engine::read_file(path);
    auto package = bytes ? core::read_package(*bytes, files_) : std::nullopt;
    if (!package) {
        core::log_error("There is no tome in {}", path);
        co_await say(core::Message::phrase("package.damaged"));
        co_return std::nullopt;
    }
    if (!core::has_world(files_, package->folder)) {
        const std::string world(core::name_of(core::folder_of(package->folder)));
        co_await say(core::Message::phrase("package.no_world", {{"world", world}}));
        co_return std::nullopt;
    }
    package->folder = core::folder_beside_game(files_, player_files_, package->folder);
    if (core::owner_of_folder(files_, player_files_, package->folder) ==
        core::FolderOwner::Player) {
        const std::string name(core::name_of(package->folder));
        if (!co_await confirm(core::Message::phrase("package.taken", {{"name", name}}))) {
            co_return std::nullopt;
        }
    }
    if (!core::install(*package, player_files_)) {
        co_await say(core::Message::phrase("package.failed"));
        co_return std::nullopt;
    }
    co_return core::TomeFile{.folder = package->folder, .file = package->file};
}

// 2004:Dt_Main.frm:5917
core::Task<std::optional<core::TomeFile>> Lobby::create_tome(core::TomeFile story,
                                                             core::TomeWish wish) {
    const core::World& here = *world();
    const auto tome = core::make_tome(files_, here, game_.random, *story.tome, wish);
    auto file = core::keep_own_tome(player_files_, here.folder, *tome, now());
    if (!file) {
        co_await say(core::Message::phrase("tomes.not_saved"));
    }
    co_return file;
}

core::Task<> Lobby::gather(core::TomeFile file) {
    show_pictures_of(file.folder);
    const core::World* const world = core::find_world(worlds_, file.folder);
    core::Roster roster(player_files_, core::folder_of_world("Roster", file.folder));
    core::Gathering gathering(*file.tome, roster);
    GatherWindow window(gathering);
    co_await windows_.run(window, [&](GatherWindow::Request request) -> core::Task<> {
        using Kind = GatherWindow::Request::Kind;
        switch (request.kind) {
            case Kind::Play:
                if (gathering.can_start()) {
                    next_tome_ = file;
                    window.close();
                } else {
                    co_await say(core::Message::phrase("gather.nobody_obeys"));
                }
                break;
            case Kind::Create:
                if (world == nullptr) {
                    refuse();
                } else if (const core::CreaturePtr created =
                               co_await create_character(roster, *world)) {
                    window.choose(created->name);
                }
                break;
            case Kind::AddReady:
                if (world == nullptr || !gathering.add_ready(*world, game_.random)) {
                    refuse();
                }
                break;
            case Kind::Dismiss:
                co_await dismiss(gathering, roster, std::move(request.character));
                break;
        }
    });
}

// 2004:Dt_Main.frm:5607
core::Task<> Lobby::dismiss(core::Gathering& gathering, core::Roster& roster,
                            core::CreaturePtr character) {
    if (character->on_adventure()) {
        if (co_await confirm(
                core::Message::phrase("gather.release", {{"name", character->name}}))) {
            core::release(roster, character->name);
        }
    } else if (co_await confirm(
                   core::Message::phrase("gather.delete", {{"name", character->name}}))) {
        gathering.dismiss(std::move(character));
    }
}

core::Task<> Lobby::create_character() {
    if (world() == nullptr) {
        refuse();
        co_return;
    }
    const auto show_pictures = [&] {
        show_pictures_of(core::folder_of_world("Tomes", world()->folder));
    };
    show_pictures();
    CharacterWindow window(*world(), game_.random, worlds_.size() > 1);
    co_await windows_.run(window, [&](CharacterWindow::Request request) -> core::Task<> {
        if (request.kingdom == nullptr) {
            open_next_world();
            show_pictures();
            window.show_world(*world());
            co_return;
        }
        core::Roster roster(player_files_, world()->folder);
        game_.rules = world()->rules;
        if (co_await keep_character(roster, std::move(request))) {
            window.close();
        }
    });
}

core::Task<core::CreaturePtr> Lobby::create_character(core::Roster& roster,
                                                      const core::World& world) {
    core::CreaturePtr created;
    game_.rules = world.rules;
    CharacterWindow window(world, game_.random, false);
    co_await windows_.run(window, [&](CharacterWindow::Request request) -> core::Task<> {
        created = co_await keep_character(roster, std::move(request));
        if (created) {
            window.close();
        }
    });
    co_return created;
}

core::Task<core::CreaturePtr> Lobby::keep_character(core::Roster& roster,
                                                    CharacterWindow::Request request) {
    // The original wrote over the old character with this name.
    if (roster.find(request.character.name)) {
        co_await say(
            core::Message::phrase("create.name_taken", {{"name", request.character.name}}));
        co_return nullptr;
    }
    const core::CreaturePtr character =
        co_await core::create_character(game_, *request.kingdom, std::move(request.character));
    if (!roster.save(*character)) {
        co_await say(core::Message::phrase("roster.not_saved"));
        co_return nullptr;
    }
    co_return character;
}

}  // namespace ors::app
