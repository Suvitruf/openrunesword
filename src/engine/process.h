// Another program that this one starts: the editor of tomes opens the game.
#pragma once

#include <string>
#include <vector>

struct SDL_Process;

namespace ors::engine {

class Process {
public:
    Process() = default;
    /// The program goes on without this one.
    ~Process();
    Process(const Process&) = delete;
    Process& operator=(const Process&) = delete;

    /// The first word is the file of the program. If the former program still runs, it is closed.
    /// On failure returns false, SDL_GetError() has the reason.
    bool start(const std::vector<std::string>& command);

    bool is_running();
    /// What the last program has returned after its end, 0 if everything was well.
    int result() const { return result_; }

private:
    void forget();

    SDL_Process* process_ = nullptr;
    int result_ = 0;
};

/// The path of another program of the port. All of them lie in the same folder.
std::string path_of_program(const std::string& name);

}  // namespace ors::engine
