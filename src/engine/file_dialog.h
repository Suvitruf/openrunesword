// The windows of the system where the player chooses files and folders.
#pragma once

#include <SDL3/SDL_dialog.h>
#include <SDL3/SDL_platform_defines.h>
#include <SDL3/SDL_video.h>

#include <memory>
#include <string>
#include <vector>

namespace ors::engine {

class FileDialog {
public:
    /// Phones and browsers do not show their folders.
#if defined(SDL_PLATFORM_ANDROID) || defined(SDL_PLATFORM_IOS) || defined(SDL_PLATFORM_EMSCRIPTEN)
    static constexpr bool has_folders = false;
#else
    static constexpr bool has_folders = true;
#endif
    /// SDL 3.4.22 has no window with files for iOS.
#ifdef SDL_PLATFORM_IOS
    static constexpr bool has_files = false;
#else
    static constexpr bool has_files = true;
#endif

    /// Both are empty if the player has changed their mind.
    struct Answer {
        /// Or one folder, with full names. On Android they are addresses, read_file() knows them.
        std::vector<std::string> files{};
        std::string error{};  // the system cannot show such a window

        /// The only one, or an empty text.
        std::string file() const { return files.empty() ? std::string() : files.front(); }
    };
    /// Which files the player sees.
    struct Filter {
        std::string name{};     // "Pictures"
        std::string endings{};  // "bmp;jpg"
    };

    /// Nothing opens for a robot, the answer has to come from give_answer().
    FileDialog(SDL_Window* window, bool hidden);
    ~FileDialog();
    FileDialog(const FileDialog&) = delete;
    FileDialog& operator=(const FileDialog&) = delete;

    // They return at once. The window begins with this folder, or with any one if it is empty.
    void open_folder(const std::string& title, const std::string& folder);
    void open_files(const std::string& title, const std::string& folder, Filter filter, bool many);
    /// The path is where the file would go. The system asks before a file is replaced.
    void save_file(const std::string& title, const std::string& path, Filter filter);

    bool is_open() const { return question_ != nullptr && !has_answer(); }
    bool has_answer() const;
    /// Only once.
    Answer take_answer();
    void give_answer(Answer answer);

private:
    struct Question;
    static void SDLCALL receive(void* question, const char* const* files, int filter);
    void ask(SDL_FileDialogType type, const std::string& title, const std::string& place,
             Filter filter, bool many);

    SDL_Window* window_;
    bool hidden_;
    std::shared_ptr<Question> question_;  // the system has it too as long as its window is open
};

}  // namespace ors::engine
