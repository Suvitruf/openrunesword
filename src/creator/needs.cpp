#include "creator/needs.h"

#include <algorithm>
#include <utility>

#include "core/script/variables.h"
#include "core/text.h"

namespace ors::creator {
namespace {

using core::Asset;

class Collector {
public:
    std::vector<FileUse> files;

    void look(const auto& /*nothing*/) {}
    void look(const core::Map& map) { add(Asset::Tiles, map.picture, "map.picture"); }
    void look(const core::TileSet& set) { add(Asset::Wallpaper, set.picture, "tile_set.picture"); }
    void look(const core::Encounter& encounter) {
        add(Asset::Wallpaper, encounter.picture(), "encounter.wallpaper");
    }
    void look(const core::Item& item) { add(Asset::Item, item.picture, "item.picture"); }
    void look(const core::Creature& creature) {
        add(Asset::Creature, creature.picture(), "creature.picture");
        add(Asset::Creature, creature.portrait(), "creature.portrait");
        add(Asset::Creature, creature.corpse(), "creature.corpse");
        add(Asset::Sound, creature.move_sound, "sound.move");
        add(Asset::Sound, creature.hit_sound, "sound.hit");
        add(Asset::Sound, creature.die_sound, "sound.die");
        add(Asset::Sound, creature.attack_sound, "sound.attack");
    }
    void look(const core::Trigger& trigger) {
        for (const core::Statement& statement : trigger.statements) {
            ++line_;
            read(statement);
        }
    }

private:
    void read(const core::Statement& statement) {
        const std::string& text = statement.text;
        switch (statement.op()) {
            case core::Op::PlaySound: add(Asset::Sound, text); break;
            case core::Op::PlayMusic: add(Asset::Music, text); break;
            case core::Op::PlayVideo: add(Asset::Video, text); break;
            case core::Op::PlaySFX:
            case core::Op::CombatAnimation: add(Asset::Effect, text); break;
            case core::Op::CutScene: add(Asset::CutScene, core::part_of(text, 2)); break;
            case core::Op::CopyText:
                // CopyText "wolf.bmp" Into CreatureNow.PictureFile
                if (core::to_lower(core::trim(text)).ends_with(".bmp")) {
                    add(kind_for(statement.b[0]), text);
                }
                break;
            default: break;
        }
    }

    /// The picture goes into a property of something.
    static Asset kind_for(int context) {
        using namespace core::script;
        if (context == MapContext) {
            return Asset::Tiles;
        }
        if (context >= EncounterContext && context < CreatureContext) {
            return Asset::Wallpaper;
        }
        return context >= ItemContext && context < TriggerContext ? Asset::Item : Asset::Creature;
    }

    void add(Asset kind, std::string_view name, std::string_view key = "page.script") {
        name = core::trim(name);
        if (!name.empty()) {
            files.push_back({{kind, std::string(name)}, key, line_});
        }
    }

    int line_ = -1;
};

}  // namespace

std::string name_for(const Need& need, std::string_view ending) {
    const std::vector<std::string> names = core::names_of_asset(need.kind, need.name);
    const auto found = std::ranges::find_if(names, [&](const std::string& name) {
        return core::to_lower(name).ends_with(core::to_lower(ending));
    });
    return found == names.end() ? std::string() : *found;
}

std::vector<FileUse> files_of(const Object& object) {
    Collector collector;
    object.visit([&](const auto& part) { collector.look(part); });
    return std::move(collector.files);
}

std::set<Need> needs_of(const Object& object) {
    std::set<Need> needs;
    visit_places(object, {}, [&](const Path& /*place*/, const Object& part) {
        for (FileUse& file : files_of(part)) {
            needs.insert(std::move(file.need));
        }
    });
    return needs;
}

std::map<std::string, std::string> files_to_take(const core::GameFiles& files,
                                                 const std::set<Need>& needs, std::string_view from,
                                                 std::string_view to) {
    std::map<std::string, std::string> taken;
    for (const Need& need : needs) {
        if (need.name.find_first_of("/\\") != std::string::npos ||
            !core::find_asset(files, need.kind, to, need.name).empty()) {
            continue;
        }
        const std::string file = core::find_asset(files, need.kind, from, need.name);
        if (!file.empty()) {
            // The file may have another name: 2.6.x finds "old key.bmp" for "old_key.bmp".
            taken.emplace(name_for(need, file.substr(file.rfind('.'))), file);
        }
    }
    return taken;
}

}  // namespace ors::creator
