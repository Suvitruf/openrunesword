#include "engine/process.h"

#include <SDL3/SDL.h>

#include "engine/storage.h"

namespace ors::engine {

Process::~Process() { forget(); }

void Process::forget() {
    if (process_ != nullptr) {
        SDL_DestroyProcess(process_);
        process_ = nullptr;
    }
}

bool Process::start(const std::vector<std::string>& command) {
    if (is_running()) {
        SDL_KillProcess(process_, /*force=*/false);
    }
    forget();
    std::vector<const char*> words;
    words.reserve(command.size() + 1);
    for (const std::string& word : command) {
        words.push_back(word.c_str());
    }
    words.push_back(nullptr);
    process_ = SDL_CreateProcess(words.data(), /*pipe_stdio=*/false);
    return process_ != nullptr;
}

bool Process::is_running() {
    if (process_ != nullptr && SDL_WaitProcess(process_, /*block=*/false, &result_)) {
        forget();
    }
    return process_ != nullptr;
}

std::string path_of_program(const std::string& name) {
#ifdef SDL_PLATFORM_WINDOWS
    return program_folder() + name + ".exe";
#elif defined(SDL_PLATFORM_MACOS)
    // In a bundle SDL returns Contents/Resources, but helpers live in Contents/MacOS.
    const std::string folder = program_folder();
    return folder.ends_with(".app/Contents/Resources/") ? folder + "../MacOS/" + name
                                                        : folder + name;
#else
    return program_folder() + name;
#endif
}

}  // namespace ors::engine
