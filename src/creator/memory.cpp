#include "creator/memory.h"

#include <algorithm>

#include "core/json.h"
#include "core/log.h"

namespace ors::creator {
namespace {

constexpr const char* file_name = "creator.json";
constexpr std::size_t most_tomes = 8;

}  // namespace

void Memory::remember_tome(const std::string& name) {
    forget_tome(name);
    recent.insert(recent.begin(), name);
    recent.resize(std::min(recent.size(), most_tomes));
}

void Memory::forget_tome(const std::string& name) { std::erase(recent, name); }

Memory Memory::from_json(std::string_view text) {
    Memory memory;
    const core::Json json = core::parse_json(text);
    if (!json.is_object()) {
        core::log_warning("The memory of the editor is damaged");
        return memory;
    }
    std::string language;
    core::read(json, "language", language);
    memory.language = l10n::find_language(language);
    if (const auto tomes = json.find("recent"); tomes != json.end() && tomes->is_array()) {
        for (const core::Json& tome : *tomes) {
            if (tome.is_string() && memory.recent.size() < most_tomes) {
                memory.recent.push_back(tome.get<std::string>());
            }
        }
    }
    core::read(json, "sorted", memory.sorted);
    core::read(json, "library", memory.library);
    core::read(json, "width", memory.width);
    core::read(json, "height", memory.height);
    core::read(json, "maximized", memory.maximized);
    core::read(json, "folder", memory.folder);
    core::read(json, "layout", memory.layout);
    return memory;
}

std::string Memory::to_json() const {
    core::Json json;
    if (language) {
        json["language"] = l10n::language_code(*language);
    }
    json["recent"] = recent;
    json["sorted"] = sorted;
    json["library"] = library;
    json["width"] = width;
    json["height"] = height;
    json["maximized"] = maximized;
    json["folder"] = folder;
    json["layout"] = layout;
    return core::to_text(json);
}

Memory Memory::load(const core::PlayerFiles& files) {
    const auto json = files.read(file_name);
    return json ? from_json(*json) : Memory{};
}

bool Memory::save(core::PlayerFiles& files) const { return files.write(file_name, to_json()); }

}  // namespace ors::creator
