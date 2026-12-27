// What the author does with files outside of the editor: pictures and sounds for the tome, objects
// for the library, and packages with whole tomes.
#include <SDL3/SDL_error.h>
#include <imgui.h>

#include <algorithm>
#include <array>
#include <format>
#include <iterator>
#include <set>
#include <utility>

#include "core/archive.h"
#include "core/game/tome_package.h"
#include "core/log.h"
#include "core/text.h"
#include "creator/tome_files.h"
#include "creator/workshop.h"
#include "engine/storage.h"

namespace ors::creator {
namespace {

using core::Asset;

constexpr std::array all_kinds{Asset::Creature, Asset::CutScene, Asset::Sound, Asset::Music,
                               Asset::Video};

/// Objects for the library and archives with them, for the window of the system.
constexpr const char* endings_of_objects = "rsa;rsc;rse;rsi;rsm;rsq;rsr;rst;zip";

/// Windows has "\" between folders.
std::size_t beginning_of_name(std::string_view path) {
    const std::size_t slash = path.find_last_of("/\\");
    return slash == std::string_view::npos ? 0 : slash + 1;
}

std::string folder_on_disk(std::string_view path) {
    const std::size_t name = beginning_of_name(path);
    return std::string(path.substr(0, name == 0 ? 0 : name - 1));
}

bool ends_with(std::string_view name, std::string_view ending) {
    return core::to_lower(name).ends_with(ending);
}

/// "bmp;jpg;gif" for the window of the system. If the tome lacks a certain file, only those can
/// take its place that the tome will find.
std::string endings_for(const FileRequest& request) {
    std::set<std::string_view> endings;
    if (!request.kind) {
        endings.insert("txt");  // "Read me"
    }
    for (const Asset one : all_kinds) {
        const Need need{request.kind.value_or(one), request.name};
        for (const std::string_view ending : core::endings_of(need.kind)) {
            if (need.name.empty() || !name_for(need, ending).empty()) {
                endings.insert(ending.substr(1));
            }
        }
    }
    std::string line;
    for (const std::string_view ending : endings) {
        line += (line.empty() ? "" : ";") + std::string(ending);
    }
    return line;
}

bool is_film(std::string_view name) {
    constexpr std::array<std::string_view, 10> endings{".avi", ".m4v",  ".mkv", ".mov",  ".mp4",
                                                       ".mpg", ".mpeg", ".ogv", ".webm", ".wmv"};
    return std::ranges::any_of(endings,
                               [&](std::string_view ending) { return ends_with(name, ending); });
}

/// Makes a film that the game can show, with the free program ffmpeg. MPEG-1 knows only a few
/// speeds of pictures and of sound.
std::string command_for_film(const std::string& path) {
    const std::size_t ending = path.rfind('.');
    // The file may come from a stranger, and a command line obeys these signs even in a name.
    const bool is_plain = path.find_first_of("\"$`%!\r\n") == std::string::npos;
    const std::string stem = is_plain ? path.substr(0, ending) : "film";
    return std::format(
        "ffmpeg -i \"{}{}\" -vf \"scale=640:-2\" -r 25 -c:v mpeg1video -q:v 4 -c:a mp2 -ar 44100 "
        "-ac 2 -f mpeg \"{}.mpg\"",
        stem, path.substr(ending), ends_with(path, ".mpg") ? stem + " 2" : stem);
}

/// Names one after another.
void add_name(std::string& names, std::string_view name) {
    names += (names.empty() ? "" : ", ") + std::string(name);
}

/// "C:/Downloads/RSII Library.zip" -> "RSII Library"
std::string_view title_of(std::string_view path) {
    path.remove_prefix(beginning_of_name(path));
    return path.substr(0, path.rfind('.'));
}

}  // namespace

void Workshop::take_files(std::vector<std::string> paths) {
    const auto is_for_library = [](const std::string& path) {
        return ends_with(path, ".zip") || is_library_object(path);
    };
    if (std::ranges::any_of(paths, is_for_library)) {
        run(fill_library(std::move(paths)));
    } else if (!paths.empty()) {
        run(add_files({}, std::move(paths)));
    }
}

core::Task<std::vector<std::string>> Workshop::choose_files(std::string title,
                                                            engine::FileDialog::Filter filter,
                                                            bool many) {
    file_dialog_.open_files(title, memory_.folder, std::move(filter), many);
    co_await scheduler_.until([this] { return file_dialog_.has_answer(); });
    engine::FileDialog::Answer answer = file_dialog_.take_answer();
    if (!answer.error.empty()) {
        co_await say(gui_.text("files.no_window", {{"reason", answer.error}}));
    } else if (!answer.files.empty()) {
        memory_.folder = folder_on_disk(answer.file());
    }
    co_return std::move(answer.files);
}

// ----------------------------------------------------------------- Files of the tome

core::Task<std::string> Workshop::choose_name(Asset kind, std::string name, std::string bytes) {
    const std::string folder = desk_.folder();
    const auto is_same = [&](const std::string& file) { return desk_.files().read(file) == bytes; };
    if (const std::string found = core::find_asset(desk_.files(), kind, folder, name);
        !found.empty() && is_same(found)) {
        co_return name;  // the tome has it already
    }
    const std::string first = name;
    for (int number = 2; is_hidden(desk_.files(), kind, folder, name); ++number) {
        const std::size_t dot = first.rfind('.');
        name = first.substr(0, dot) + " " + std::to_string(number) + first.substr(dot);
    }
    const std::string own = desk_.files().find(folder, name);
    if (!own.empty() && !is_same(own)) {
        Question question("files.title", gui_.text("files.really_replace", {{"file", name}}),
                          {"button.replace", "button.cancel"});
        co_await dialogs_.show(question);
        if (question.answer() != "button.replace") {
            co_return std::string();
        }
    }
    co_return name;
}

core::Task<> Workshop::add_files(FileRequest request, std::vector<std::string> paths) {
    const bool is_for_one = !request.name.empty() || !request.key.empty();
    if (paths.empty()) {
        const std::string kinds = gui_.text(is_for_one ? "files.of_kind" : "files.of_all_kinds");
        paths = co_await choose_files(gui_.text("files.add"), {kinds, endings_for(request)},
                                      !is_for_one);
    }
    std::string wrong;
    std::string film;
    std::string failed;
    std::string last;
    for (const std::string& path : paths) {
        const std::string short_name = path.substr(beginning_of_name(path));
        const std::string ending =
            short_name.substr(std::min(short_name.rfind('.'), short_name.size()));
        const bool is_text = !is_for_one && ends_with(short_name, ".txt");
        const auto known = request.kind ? request.kind : kind_of_file(short_name);
        const Asset kind = known.value_or(Asset::Creature);
        // Something in the tome may know the file by another name.
        std::string name = request.name.empty() ? core::file_name_for(short_name)
                                                : name_for({kind, request.name}, ending);
        const bool fits =
            is_text || (known && core::is_readable(kind, short_name) && !name.empty());
        auto bytes = fits ? engine::read_file(path) : std::nullopt;
        if (fits && !bytes) {
            core::log_error("Cannot read {}: {}", path, SDL_GetError());
            add_name(failed, short_name);
            continue;
        }
        if (!fits || (!is_text && !is_good_file(kind, *bytes))) {
            if (film.empty() && is_film(short_name) && (!known || kind == Asset::Video)) {
                film = path;
            } else {
                add_name(wrong, short_name);
            }
            continue;
        }
        name = co_await choose_name(kind, std::move(name), *bytes);
        if (name.empty()) {
            continue;
        }
        const std::string found = core::find_asset(desk_.files(), kind, desk_.folder(), name);
        if ((found.empty() || desk_.files().read(found) != bytes) &&
            !desk_.add_file(name, std::move(*bytes))) {
            add_name(failed, short_name);
            continue;
        }
        last = name;
    }
    if (!last.empty() && !request.key.empty()) {
        request.name = last;
        desk_.deliver(std::move(request));
    } else if (!last.empty()) {
        files_.open(true);
    }
    if (!film.empty()) {
        co_await explain_films(std::move(film));
    }
    if (!wrong.empty()) {
        co_await say(gui_.text("files.wrong_kind", {{"files", wrong}}));
    }
    if (!failed.empty()) {
        co_await say(gui_.text("files.failed", {{"files", failed}}));
    }
}

core::Task<> Workshop::explain_films(std::string path) {
    const std::string command = command_for_film(path);
    const std::string name = path.substr(beginning_of_name(path));
    Question question("files.title",
                      gui_.text("files.wrong_film", {{"file", name}, {"command", command}}),
                      {"button.copy_command", "button.ok"});
    co_await dialogs_.show(question);
    if (question.answer() == "button.copy_command") {
        ImGui::SetClipboardText(command.c_str());
    }
}

core::Task<> Workshop::remove_file(FileOfTome file) {
    Question question("files.remove",
                      gui_.text(file.uses.empty() ? "files.really_remove" : "files.is_used",
                                {{"file", file.name}}),
                      {"button.delete", "button.cancel"});
    co_await dialogs_.show(question);
    if (question.answer() == "button.delete") {
        desk_.remove_file(std::string(core::name_of(file.path)));
    }
}

// --------------------------------------------------------------- Files for the library

core::Task<> Workshop::fill_library(std::vector<std::string> paths) {
    if (paths.empty()) {
        paths = co_await choose_files(gui_.text("library.add_title"),
                                      {gui_.text("library.files"), endings_of_objects}, true);
    }
    std::vector<core::ArchivedFile> files;
    std::string failed;
    for (const std::string& path : paths) {
        const std::string name = path.substr(beginning_of_name(path));
        if (ends_with(name, ".zip")) {
            co_await open_package(path);
        } else if (auto bytes = engine::read_file(path)) {
            files.push_back({name, std::move(*bytes)});
        } else {
            core::log_error("Cannot read {}: {}", path, SDL_GetError());
            add_name(failed, name);
        }
    }
    Parcel parcel = parcel_of(files, {});
    // Pictures come along if they lie beside the objects.
    std::set<std::string> folders;
    for (const std::string& path : paths) {
        folders.insert(path.substr(0, beginning_of_name(path)));
    }
    for (const std::string& folder : folders) {
        for (const std::string& name : parcel.missing) {
            if (auto bytes = engine::read_file(folder + name)) {
                files.push_back({name, std::move(*bytes)});
            }
        }
    }
    parcel = parcel_of(files, {});
    std::vector<std::string> others;
    std::ranges::copy_if(paths, std::back_inserter(others), [&](const std::string& path) {
        return std::ranges::find(parcel.others, path.substr(beginning_of_name(path))) !=
               parcel.others.end();
    });
    if (!parcel.objects.empty() || !parcel.damaged.empty()) {
        co_await put_into_library(std::move(parcel));
    }
    if (!failed.empty()) {
        co_await say(gui_.text("files.failed", {{"files", failed}}));
    }
    if (!others.empty()) {
        co_await add_files({}, std::move(others));  // no object needs them, maybe the tome does
    }
}

core::Task<> Workshop::put_into_library(Parcel parcel) {
    core::PlayerFiles& own = desk_.own_files();
    const auto is_other = [&own](const auto& file) {
        const auto now = own.read(file.first);
        return now && *now != file.second;
    };
    if (const auto count = std::ranges::count_if(parcel.files, is_other); count > 0) {
        Question question("library.add_title",
                          gui_.text("library.taken", {{"count", static_cast<int>(count)}}),
                          {"button.replace", "button.keep", "button.cancel"});
        co_await dialogs_.show(question);
        if (question.answer() == "button.keep") {
            std::erase_if(parcel.files, is_other);
        } else if (question.answer() != "button.replace") {
            co_return;
        }
    }
    std::string failed;
    for (const auto& [name, bytes] : parcel.files) {
        if (!own.write(name, bytes)) {
            add_name(failed, core::name_of(name));
        }
    }
    wizard_.reset();  // it has read the former files
    desk_.look_around();
    const auto first = std::ranges::find_if(parcel.objects, [&](const LibraryFile& file) {
        return std::ranges::find(desk_.library(), file) != desk_.library().end();
    });
    if (first != parcel.objects.end()) {
        library_.show(*first);
    }
    std::string damaged;
    for (const std::string& name : parcel.damaged) {
        add_name(damaged, name);
    }
    if (!damaged.empty()) {
        co_await say(gui_.text("library.damaged_files", {{"files", damaged}}));
    }
    if (!failed.empty()) {
        co_await say(gui_.text("files.failed", {{"files", failed}}));
    }
}

// --------------------------------------------------------------------------- Packages

core::Task<std::string> Workshop::write_package(std::string name, std::string bytes) {
    file_dialog_.save_file(gui_.text("pack.title"),
                           memory_.folder.empty() ? name : memory_.folder + "/" + name,
                           {gui_.text("pack.files"), "zip"});
    co_await scheduler_.until([this] { return file_dialog_.has_answer(); });
    const engine::FileDialog::Answer answer = file_dialog_.take_answer();
    if (!answer.error.empty()) {
        // The system has no such window, but the folder of the author is always there.
        const std::string file = "Packages/" + name;
        const bool done = desk_.own_files().write(file, bytes);
        co_return done ? own_folder_ + file : std::string();
    }
    std::string path = answer.file();
    if (path.empty()) {
        co_return path;
    }
    if (!ends_with(path, ".zip")) {
        path += ".zip";  // the system knows nothing about this file yet
        if (engine::read_file(path)) {
            Question question("pack.title", gui_.text("pack.really_replace", {{"file", path}}),
                              {"button.replace", "button.cancel"});
            co_await dialogs_.show(question);
            if (question.answer() != "button.replace") {
                co_return std::string();
            }
        }
    }
    memory_.folder = folder_on_disk(path);
    if (!engine::write_file(path, bytes)) {
        core::log_error("Cannot write {}: {}", path, SDL_GetError());
        co_await say(gui_.text("pack.failed", {{"file", path}}));
        co_return std::string();
    }
    co_return path;
}

/// Am_mdi.Frm:4986
core::Task<> Workshop::pack_tome() {
    if (!co_await put_on_disk()) {
        co_return;
    }
    desk_.look_around();
    std::string missing;
    for (const FileOfTome& file :
         files_of_tome(desk_.files(), desk_.document(), desk_.document().folder())) {
        if (file.is_missing()) {
            add_name(missing, file.name);
        }
    }
    if (!missing.empty()) {
        Question question("pack.title", gui_.text("pack.missing", {{"files", missing}}),
                          {"button.pack", "button.show_files", "button.cancel"});
        co_await dialogs_.show(question);
        if (question.answer() == "button.show_files") {
            files_.open(FilesWindow::Show::Troubles);
        }
        if (question.answer() != "button.pack") {
            co_return;
        }
    }
    const core::TomePackage package = creator::pack_tome(desk_.files(), desk_.document());
    const int count = static_cast<int>(package.files.size());
    const std::string file = co_await write_package(
        std::string(core::name_of(package.folder)) + ".zip", core::write_package(package));
    if (!file.empty()) {
        co_await say(gui_.text("pack.done", {{"file", file}, {"count", count}}));
    }
}

core::Task<> Workshop::open_package(std::string path) {
    if (path.empty()) {
        const std::vector<std::string> files = co_await choose_files(
            gui_.text("package.title"), {gui_.text("pack.files"), "zip"}, false);
        if (files.empty()) {
            co_return;
        }
        path = files.front();
    }
    desk_.look_around();
    const std::string name = path.substr(beginning_of_name(path));
    const auto bytes = engine::read_file(path);
    auto package = bytes ? core::read_package(*bytes, desk_.files()) : std::nullopt;
    if (!package) {
        const auto archive = bytes ? core::read_archive(*bytes) : std::nullopt;
        Parcel parcel = archive ? parcel_of(*archive, title_of(name)) : Parcel{};
        if (parcel.objects.empty() && parcel.damaged.empty()) {
            co_await say(gui_.text("package.damaged", {{"file", name}}));
        } else {
            co_await put_into_library(std::move(parcel));  // no tome, but a whole library
        }
        co_return;
    }
    if (!core::has_world(desk_.files(), package->folder)) {
        const std::string world(core::name_of(core::folder_of(package->folder)));
        co_await say(gui_.text("package.no_world", {{"world", world}}));
        co_return;
    }
    if (!co_await may_leave()) {
        co_return;
    }
    core::PlayerFiles& own = desk_.own_files();
    package->folder = core::folder_beside_game(desk_.files(), own, package->folder);
    const std::string& folder = package->folder;
    if (core::owner_of_folder(desk_.files(), own, folder) == core::FolderOwner::Player) {
        const std::string tome(core::name_of(folder));
        Question question("package.title", gui_.text("package.taken", {{"name", tome}}),
                          {"button.replace", "button.cancel"});
        co_await dialogs_.show(question);
        if (question.answer() != "button.replace") {
            co_return;
        }
    }
    const bool is_written = core::install(*package, own);
    desk_.look_around();
    if (!is_written || !open_file(folder, package->file)) {
        co_await say(gui_.text("package.failed", {{"file", name}}));
    }
}

}  // namespace ors::creator
