#include "engine/storage.h"

#include <SDL3/SDL.h>

#include <algorithm>
#include <format>

#ifndef SDL_PLATFORM_WINDOWS
#include <sys/file.h>

#include <cerrno>
#endif

namespace ors::engine {
namespace {

std::string with_forward_slashes(std::string path) {
    std::replace(path.begin(), path.end(), '\\', '/');
    return path;
}

bool create_folder_for(const std::string& file) {
    const auto slash = file.rfind('/');
    return slash == std::string::npos || SDL_CreateDirectory(file.substr(0, slash).c_str());
}

/// The system likes to keep new files in its memory for a while. This one is on the disk at once,
/// so it is not lost if the power fails.
bool write_through(const std::string& path, std::string_view bytes) {
    SDL_IOStream* const file = SDL_IOFromFile(path.c_str(), "wb");
    if (file == nullptr) {
        return false;
    }
    const bool is_written =
        SDL_WriteIO(file, bytes.data(), bytes.size()) == bytes.size() && SDL_FlushIO(file);
    return SDL_CloseIO(file) && is_written;
}

}  // namespace

std::vector<std::string> list_files(const std::string& folder) {
    std::vector<std::string> names;
    int count = 0;
    char** found = SDL_GlobDirectory(folder.c_str(), nullptr, 0, &count);
    if (found != nullptr) {
        for (int i = 0; i < count; ++i) {
            names.push_back(with_forward_slashes(found[i]));
        }
        SDL_free(found);
    }
    return names;
}

std::vector<std::string> list_folder(const std::string& folder) {
    std::vector<std::string> names;
    const auto add = [](void* list, const char* /*folder*/, const char* name) {
        static_cast<std::vector<std::string>*>(list)->emplace_back(name);
        return SDL_ENUM_CONTINUE;
    };
    SDL_EnumerateDirectory(folder.c_str(), add, &names);
    return names;
}

std::optional<std::string> read_file(const std::string& path) {
    std::size_t size = 0;
    void* data = SDL_LoadFile(path.c_str(), &size);
    if (data == nullptr) {
        return std::nullopt;
    }
    std::string content(static_cast<const char*>(data), size);
    SDL_free(data);
    return content;
}

bool write_file(const std::string& path, std::string_view bytes) {
    const std::string temporary = path + ".tmp";
    return create_folder_for(path) && write_through(temporary, bytes) &&
           SDL_RenamePath(temporary.c_str(), path.c_str());
}

bool remove_file(const std::string& path) { return SDL_RemovePath(path.c_str()); }

std::shared_ptr<void> hold_file(const std::string& path) {
    // In Windows this is enough: SDL shares a file with nobody while it is open for writing.
    SDL_IOStream* const file =
        create_folder_for(path) ? SDL_IOFromFile(path.c_str(), "wb") : nullptr;
    if (file == nullptr) {
        return nullptr;
    }
    std::shared_ptr<void> hold(
        file, [](void* stream) { SDL_CloseIO(static_cast<SDL_IOStream*>(stream)); });
#ifndef SDL_PLATFORM_WINDOWS
    const auto number = SDL_GetNumberProperty(SDL_GetIOProperties(file),
                                              SDL_PROP_IOSTREAM_FILE_DESCRIPTOR_NUMBER, -1);
    // A disk that knows nothing about this is better than no copy at all.
    if (flock(static_cast<int>(number), LOCK_EX | LOCK_NB) != 0 && errno == EWOULDBLOCK) {
        SDL_SetError("Another program holds %s", path.c_str());
        return nullptr;
    }
#endif
    return hold;
}

std::string player_folder() {
    char* folder = SDL_GetPrefPath(nullptr, "OpenRuneSword");
    if (folder == nullptr) {
        return {};
    }
    std::string result = with_forward_slashes(folder);
    SDL_free(folder);
    return result;
}

std::string program_folder() {
    const char* folder = SDL_GetBasePath();
    return folder != nullptr ? with_forward_slashes(folder) : std::string{};
}

std::optional<std::string> read_asset(std::string_view name) {
    return read_file(program_folder().append("assets/").append(name));
}

std::string file_address(std::string_view path) {
    std::string address = path.starts_with('/') ? "file://" : "file:///";
    for (const char sign : path) {
        const bool is_plain = (sign >= 'a' && sign <= 'z') || (sign >= 'A' && sign <= 'Z') ||
                              (sign >= '0' && sign <= '9') ||
                              std::string_view("/:-._~").find(sign) != std::string_view::npos;
        if (is_plain) {
            address += sign;
        } else {
            address += std::format("%{:02X}", static_cast<unsigned char>(sign));
        }
    }
    return address;
}

std::vector<std::string> list_assets(std::string_view folder) {
    std::vector<std::string> names = list_files(program_folder().append("assets/").append(folder));
    std::sort(names.begin(), names.end());
    return names;
}

}  // namespace ors::engine
