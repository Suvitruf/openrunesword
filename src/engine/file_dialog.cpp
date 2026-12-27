#include "engine/file_dialog.h"

#include <SDL3/SDL.h>

#include <cstdlib>
#include <mutex>
#include <optional>
#include <utility>

#ifdef SDL_PLATFORM_EMSCRIPTEN
#include <emscripten/em_js.h>
#include <emscripten/emscripten.h>

// Defined by web/files.js.
EM_JS_DEPS(file_dialog, "$stringToNewUTF8");
EM_JS(void, choose_files_on_page,
      (SDL_DialogFileCallback callback, void* question, const char* endings, bool many),
      { Module.chooseFiles(callback, question, UTF8ToString(endings), many); });

/// The page calls it: a path in every line, or what has gone wrong. The text is ours now.
extern "C" EMSCRIPTEN_KEEPALIVE void ors_files_chosen(SDL_DialogFileCallback callback,
                                                      void* question, char* text, bool failed) {
    const std::unique_ptr<char, decltype(&std::free)> owned(text, std::free);
    if (failed) {
        SDL_SetError("%s", text);
        callback(question, nullptr, -1);
        return;
    }
    std::vector<const char*> files;
    char* rest = nullptr;
    for (char* file = SDL_strtok_r(text, "\n", &rest); file != nullptr;
         file = SDL_strtok_r(nullptr, "\n", &rest)) {
        files.push_back(file);
    }
    files.push_back(nullptr);
    callback(question, files.data(), -1);
}
#endif

namespace ors::engine {
namespace {

#ifdef SDL_PLATFORM_EMSCRIPTEN
/// SDL has no such window for browsers.
void show_window(SDL_FileDialogType type, SDL_DialogFileCallback callback, void* question,
                 SDL_PropertiesID properties) {
    if (type != SDL_FILEDIALOG_OPENFILE) {
        SDL_Unsupported();
        callback(question, nullptr, -1);
        return;
    }
    const auto* const filter = static_cast<const SDL_DialogFileFilter*>(
        SDL_GetPointerProperty(properties, SDL_PROP_FILE_DIALOG_FILTERS_POINTER, nullptr));
    choose_files_on_page(
        callback, question, filter != nullptr ? filter->pattern : "",
        SDL_GetBooleanProperty(properties, SDL_PROP_FILE_DIALOG_MANY_BOOLEAN, false));
}
#else
constexpr auto* show_window = SDL_ShowFileDialogWithProperties;
#endif

}  // namespace

/// The system may answer from another thread.
struct FileDialog::Question {
    std::mutex mutex;
    std::optional<Answer> answer;
    // The system reads them until it answers.
    Filter filter;
    SDL_DialogFileFilter filter_for_system{};

    void set(Answer value) {
        const std::lock_guard lock(mutex);
        answer = std::move(value);
    }
};

FileDialog::FileDialog(SDL_Window* window, bool hidden) : window_(window), hidden_(hidden) {}
FileDialog::~FileDialog() = default;

void SDLCALL FileDialog::receive(void* question, const char* const* files, int /*filter*/) {
    const std::unique_ptr<std::shared_ptr<Question>> owned(
        static_cast<std::shared_ptr<Question>*>(question));
    Answer answer;
    if (files == nullptr) {
        answer.error = SDL_GetError();
    } else {
        for (; *files != nullptr; ++files) {
            answer.files.emplace_back(*files);
        }
    }
    (*owned)->set(std::move(answer));
    // The program may be asleep until the next event.
    SDL_Event event{};
    event.type = SDL_EVENT_USER;
    SDL_PushEvent(&event);
}

void FileDialog::open_folder(const std::string& title, const std::string& folder) {
    ask(SDL_FILEDIALOG_OPENFOLDER, title, folder, {}, false);
}

void FileDialog::open_files(const std::string& title, const std::string& folder, Filter filter,
                            bool many) {
    // Without the slash the last folder would be the name of a file.
    const bool needs_slash = !folder.empty() && !folder.ends_with('/') && !folder.ends_with('\\');
    ask(SDL_FILEDIALOG_OPENFILE, title, needs_slash ? folder + "/" : folder, std::move(filter),
        many);
}

void FileDialog::save_file(const std::string& title, const std::string& path, Filter filter) {
    ask(SDL_FILEDIALOG_SAVEFILE, title, path, std::move(filter), false);
}

void FileDialog::ask(SDL_FileDialogType type, const std::string& title, const std::string& place,
                     Filter filter, bool many) {
    question_ = std::make_shared<Question>();
    question_->filter = std::move(filter);
    if (hidden_) {
        return;
    }
    const SDL_PropertiesID properties = SDL_CreateProperties();
    SDL_SetPointerProperty(properties, SDL_PROP_FILE_DIALOG_WINDOW_POINTER, window_);
    SDL_SetStringProperty(properties, SDL_PROP_FILE_DIALOG_TITLE_STRING, title.c_str());
    if (!place.empty()) {
        SDL_SetStringProperty(properties, SDL_PROP_FILE_DIALOG_LOCATION_STRING, place.c_str());
    }
    if (const Filter& kept = question_->filter; !kept.endings.empty()) {
        question_->filter_for_system = {kept.name.c_str(), kept.endings.c_str()};
        SDL_SetPointerProperty(properties, SDL_PROP_FILE_DIALOG_FILTERS_POINTER,
                               &question_->filter_for_system);
        SDL_SetNumberProperty(properties, SDL_PROP_FILE_DIALOG_NFILTERS_NUMBER, 1);
    }
    SDL_SetBooleanProperty(properties, SDL_PROP_FILE_DIALOG_MANY_BOOLEAN, many);
    // receive() takes it back, and it is always called.
    auto* const question = new std::shared_ptr<Question>(question_);
    show_window(type, receive, question, properties);
    SDL_DestroyProperties(properties);
}

bool FileDialog::has_answer() const {
    if (!question_) {
        return false;
    }
    const std::lock_guard lock(question_->mutex);
    return question_->answer.has_value();
}

FileDialog::Answer FileDialog::take_answer() {
    if (!has_answer()) {
        return {};
    }
    return *std::exchange(question_, nullptr)->answer;
}

void FileDialog::give_answer(Answer answer) {
    if (question_) {
        question_->set(std::move(answer));
    }
}

}  // namespace ors::engine
