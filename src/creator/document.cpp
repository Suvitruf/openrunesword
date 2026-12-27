#include "creator/document.h"

#include <algorithm>
#include <type_traits>
#include <utility>

#include "core/files.h"
#include "core/game/corrections.h"
#include "core/game/place.h"
#include "core/game/themes.h"
#include "core/game/treasure.h"
#include "core/log.h"
#include "core/model/children.h"
#include "core/model/file_format.h"
#include "core/text.h"
#include "creator/generator.h"
#include "creator/script_text.h"

namespace ors::creator {
namespace {

using core::Collection;

constexpr int tome_file = 0;  // its number in the history, areas have their own ones

/// The files where this object is. An area has its name in one and its maps in another.
std::set<int> files_of(const Path& place) {
    if (place.empty() || place.front().kind != Kind::Area) {
        return {tome_file};
    }
    if (place.size() == 1) {
        return {tome_file, place.front().index};
    }
    return {place.front().index};
}

template <class T>
int new_index(const Collection<T>& list) {
    if constexpr (std::is_same_v<T, core::TileSet>) {
        // The first free number instead of the next one. Map.cls:541
        int index = 1;
        while (list.find(index)) {
            ++index;
        }
        return index;
    } else {
        return list.next_index();
    }
}

/// "Wolf 1" if there is a wolf already. Texts stay as they are: the player will read them.
template <class T>
void make_unique(const Collection<T>& list, T& object) {
    if constexpr (requires { object.name; }) {
        const std::string name = object.name;
        const auto is_taken = [&] {
            return std::ranges::any_of(list, [&](const auto& other) {
                return other.get() != &object && other->name == object.name;
            });
        };
        for (int number = 1; is_taken(); ++number) {
            object.name = name + " " + std::to_string(number);
        }
    }
}

// The newest version of maps: with wandering creatures. Map.cls:914
constexpr int newest_map = 260;

void add_empty_map(core::Plot& plot, bool community) {
    const auto map = plot.maps.add();
    map->version = community ? newest_map : 0;
    map->entry_points.add();
}

/// Nothing on the map refers to this part any more. Map.cls:489, Map.cls:502, Map.cls:572
void forget(core::Map& map, const Step& part) {
    const auto clear = [&](int& reference) {
        if (reference == part.index) {
            reference = 0;
        }
    };
    for (int x = 0; x <= map.last_x(); ++x) {
        for (int y = 0; y <= map.last_y(); ++y) {
            core::Cell& cell = map.at(x, y);
            if (part.kind == Kind::Encounter) {
                clear(cell.encounter);
            } else if (part.kind == Kind::Tile) {
                clear(cell.bottom);
                clear(cell.middle);
                clear(cell.top);
            }
        }
    }
    for (const auto& tile : map.tiles) {
        if (part.kind == Kind::Tile) {
            clear(tile->swap_tile);
        } else if (part.kind == Kind::TileSet) {
            clear(tile->tile_set);
        }
    }
    for (const auto& encounter : map.encounters) {
        if (part.kind == Kind::Theme) {
            clear(encounter->parent_theme);  // or they would join the next theme
        }
    }
}

/// The area has got another number, but ways between its maps and its scripts know the former one.
/// The original left them so, and they led to an area of somebody else.
void keep_ways(core::Area& area, int former) {
    if (former == 0) {
        return;  // it is new, and at entry points this number means the end of the adventure
    }
    const auto change = [&](int& number, int first) {
        if (number == former - first) {
            number = area.index - first;
        }
    };
    core::visit_all(area, [&]<class T>(T& part) {
        if constexpr (std::is_same_v<T, core::EntryPoint>) {
            change(part.area_index, 0);
        } else if constexpr (std::is_same_v<T, core::Trigger>) {
            for (core::Statement& statement : part.statements) {
                if (statement.op() == core::Op::MovePartyMapName) {
                    change(statement.b[2], 0);
                } else if (statement.op() == core::Op::TargetEncounterInArea) {
                    change(statement.b[0], 1);  // this one counts from 0
                }
            }
        }
    });
}

std::string join(std::string_view folder, std::string_view file) {
    return std::string(folder) + "/" + std::string(file);
}

}  // namespace

// ------------------------------------------------------------------------------- Files

Document::Document(std::shared_ptr<core::Tome> tome, bool community)
    : tome_(std::move(tome)), community_(community), history_(contents(numbers())) {}

/// Of all files that the tome has.
std::set<int> Document::numbers() const {
    std::set<int> numbers{tome_file};
    for (const auto& area : tome_->areas) {
        numbers.insert(area->index);
    }
    return numbers;
}

std::unique_ptr<Document> Document::create(const ReadFile& read, bool community) {
    const std::string folder =
        (community ? std::string(core::community_folder) + "/" : std::string{}) + "Data/Stock";
    if (auto document = open(read, folder, "default.tom")) {
        document->folder_.clear();
        document->file_.clear();
        return document;
    }
    auto tome = std::make_shared<core::Tome>();
    tome->area_index = tome->map_index = tome->entry_index = 1;
    const auto area = tome->areas.add();
    area->plot = std::make_shared<core::Plot>();
    add_empty_map(*area->plot, community);
    area->plot->maps[0]->encounters.add();
    return std::unique_ptr<Document>(new Document(std::move(tome), community));
}

std::unique_ptr<Document> Document::of(std::shared_ptr<core::Tome> tome, bool community) {
    std::unique_ptr<Document> document(new Document(std::move(tome), community));
    // The library has maps for other rules too.
    document->adapt(Object(document->tome_));
    document->history_ = History(document->contents(document->numbers()));
    document->history_.mark_new();
    return document;
}

std::unique_ptr<Document> Document::open(const ReadFile& read, std::string_view folder,
                                         std::string_view file, bool corrected) {
    const std::string name = join(folder, file);
    auto tome = core::open_file<core::Tome>(name, read(name));
    if (!tome) {
        return nullptr;
    }
    for (const auto& area : tome->areas) {
        const std::string file_of_area = join(folder, area->file_name);
        area->plot = core::open_file<core::Plot>(file_of_area, read(file_of_area));
        if (area->plot && corrected) {
            core::correct_mistakes(*area->plot, tome->name);
        }
    }
    if (corrected) {
        core::correct_mistakes(*tome);
    }
    std::unique_ptr<Document> document(new Document(std::move(tome), core::is_community(folder)));
    document->folder_ = folder;
    document->file_ = file;
    return document;
}

void Document::mark_unsaved(std::string_view folder, std::string_view file) {
    folder_ = folder;
    file_ = file;
    history_.mark_new();
}

std::map<std::string, std::string> Document::files_as(std::string_view file) const {
    const History::Files unfinished = contents(touched_);
    std::map<std::string, std::string> files;
    core::Tome tome = *tome_;
    for (const auto& area : tome.areas) {
        if (!area->plot) {
            continue;
        }
        area->file_name =
            std::string(file.substr(0, file.rfind('.'))) + std::to_string(area->index) + ".rsa";
        const auto now = unfinished.find(area->index);
        files[area->file_name] =
            now == unfinished.end() ? history_.files().at(area->index) : now->second;
    }
    files[std::string(file)] = core::to_bytes(tome);
    return files;
}

bool Document::save(core::PlayerFiles& files, std::string_view folder, std::string_view file) {
    commit();
    const std::map<std::string, std::string> now = files_as(file);
    std::set<std::string> names;
    bool done = true;
    for (const auto& [name, bytes] : now) {
        names.insert(core::to_lower(name));
        // The tome comes last: without its areas it would be worse than the former one.
        done = (name == file || files.write(join(folder, name), bytes)) && done;
    }
    for (const auto& area : tome_->areas) {
        if (!area->plot) {
            names.insert(core::to_lower(area->file_name));
        }
    }
    const std::string name = join(folder, file);
    const auto before = files.read(name);
    if (!done || !files.write(name, now.at(std::string(file)))) {
        core::log_error("Cannot write {}", name);
        return false;
    }
    // Areas that the tome does not have any more.
    if (const auto old = before ? core::from_bytes<core::Tome>(*before).object : nullptr) {
        for (const auto& area : old->areas) {
            const std::string& old_name = area->file_name;
            if (!names.contains(core::to_lower(old_name)) &&
                core::to_lower(old_name).ends_with(".rsa") &&
                core::file_name_for(old_name) == old_name) {
                files.remove(join(folder, old_name));
            }
        }
    }
    folder_ = folder;
    file_ = file;
    history_.mark_saved();
    return true;
}

// ----------------------------------------------------------------------------- Changes

bool Document::knows_everything() const { return contents(numbers()) == history_.files(); }

void Document::touch(const Path& place) {
    touched_.merge(files_of(place));
    place_ = place;
    ++touches_;
}

bool Document::commit() {
    if (touched_.empty()) {
        return false;
    }
    mend_scripts();
    return history_.add(contents(std::exchange(touched_, {})), std::exchange(place_, {}));
}

/// The author may have made something that a line of a script has been waiting for.
void Document::mend_scripts() {
    int file = tome_file;  // areas come after all other parts
    // Scripts of the tome itself run in its area, if there is only one.
    const auto& areas = tome_->areas;
    const core::Area* area = areas.size() == 1 ? areas[0].get() : nullptr;
    core::visit_all(*tome_, [&](auto& object) {
        using Class = std::remove_cvref_t<decltype(object)>;
        if constexpr (std::is_same_v<Class, core::Area>) {
            area = &object;
            file = object.index;
        } else if constexpr (std::is_same_v<Class, core::Trigger>) {
            if (mend({&object, area, tome_.get()}, object.statements)) {
                touched_.insert(file);
            }
        }
    });
}

std::optional<Path> Document::undo() {
    commit();
    return restore(history_.undo());
}

std::optional<Path> Document::redo() {
    commit();
    return restore(history_.redo());
}

History::Files Document::contents(const std::set<int>& numbers) const {
    History::Files files;
    for (const int number : numbers) {
        const auto area = tome_->areas.find(number);
        if (number == tome_file) {
            files[number] = core::to_bytes(*tome_);
        } else if (!area) {
            files[number].clear();
        } else if (area->plot) {
            files[number] = core::to_bytes(*area->plot);
        }
    }
    return files;
}

std::optional<Path> Document::restore(const std::optional<History::Move>& move) {
    if (!move) {
        return std::nullopt;
    }
    const auto is_changed = [&](int number) {
        return std::ranges::find(move->files, number) != move->files.end();
    };
    if (is_changed(tome_file)) {
        const auto old = std::exchange(
            tome_, core::from_bytes<core::Tome>(history_.files().at(tome_file)).object);
        for (const auto& area : tome_->areas) {
            const auto same = old->areas.find(area->index);
            area->plot = same ? same->plot : nullptr;
        }
    }
    for (const auto& area : tome_->areas) {
        if (is_changed(area->index)) {
            area->plot = core::from_bytes<core::Plot>(history_.files().at(area->index)).object;
        }
    }
    return move->place;
}

// ----------------------------------------------------------------------- Whole objects

bool Document::can_add(const Path& owner, Kind kind) const {
    bool possible = false;
    const Object object = find(owner);
    if (community_ || kind != Kind::Creature || !object.as<core::Map>()) {
        // The maps of an area whose file cannot be read are not known.
        with_list(object, kind, [&](const auto&) { possible = true; });
    }
    return possible;
}

std::optional<Path> Document::add(const Path& owner, Kind kind,
                                  const std::optional<core::Point>& cell) {
    if (!can_add(owner, kind)) {
        return std::nullopt;
    }
    Object object;
    with_list(find(owner), kind, [&](auto& list) {
        // Its number is one more than the largest, and its name is made of the kind and the number.
        Collection<PartOf<decltype(list)>> alone;
        object = Object(alone.add_with_index(new_index(list)));
    });
    if (const auto area = object.as<core::Area>()) {
        area->plot = std::make_shared<core::Plot>();
        add_empty_map(*area->plot, community_);
    } else if (const auto map = object.as<core::Map>()) {
        map->version = community_ ? newest_map : 0;
    } else if (const auto creature = object.as<core::Creature>(); creature && community_) {
        creature->record();
        creature->set(core::Creature::RequiredInTome, true);  // Monster.cls:2025
    }
    commit();
    const auto place = put(owner, object, false, cell);
    commit();
    return place;
}

std::optional<Path> Document::paste(const Path& owner, const Object& object,
                                    const std::optional<core::Point>& cell) {
    const Object copy = copy_of(object);
    adapt(copy);
    commit();
    const auto place = put(owner, copy, true, cell);
    commit();
    return place;
}

std::optional<Path> Document::insert(const Path& owner, const Object& object,
                                     const std::optional<core::Point>& cell,
                                     std::optional<int> next) {
    const Object copy = copy_of(object);
    adapt(copy);
    commit();
    const auto place = put(owner, copy, false, cell);
    if (place) {
        arrange(*place, next);
    }
    commit();
    return place;
}

std::optional<Path> Document::move(const Path& place, const Path& owner, std::optional<int> next) {
    const Object object = find(place);
    if (place.empty() || !object || is_inside(owner, place) || !can_add(owner, place.back().kind)) {
        return std::nullopt;
    }
    commit();
    Path result = place;
    if (owner != owner_of(place)) {
        take(place);
        result = *put(owner, object, true);
        if (object.as<core::Map>()) {
            redirect(place, result);
        }
        add_missing(owner_of(place));
    }
    arrange(result, next);
    touch(result);
    commit();
    return result;
}

bool Document::remove(const Path& place) {
    if (place.empty() || !find(place)) {
        return false;
    }
    commit();
    take(place);
    add_missing(owner_of(place));
    place_ = place;
    commit();
    return true;
}

int Document::replace(const std::vector<Path>& places, const Object& object) {
    commit();
    std::vector<Path> done;
    for (const Path& place : places) {
        const bool is_gone =
            std::ranges::any_of(done, [&](const Path& other) { return is_inside(place, other); });
        const Object former = find(place);
        const Object copy = copy_of(object);
        adapt(copy);
        copy.visit([&]<class T>(T& part) {
            const auto now = former.as<T>();
            if constexpr (can_replace(kind_of<T>)) {
                if (is_gone || !now) {
                    return;
                }
                part.index = now->index;
                if constexpr (requires { part.tile_spot; }) {
                    part.map_x = now->map_x;
                    part.map_y = now->map_y;
                    part.tile_spot = now->tile_spot;
                }
                if constexpr (std::is_same_v<T, core::Creature>) {
                    part.facing = now->facing;
                }
                *now = std::move(part);
                done.push_back(place);
            }
        });
    }
    for (const Path& place : done) {
        if (place.back().kind == Kind::Encounter) {
            gather(place);  // the creatures come from other cells
        }
        touch(place);
    }
    commit();
    return static_cast<int>(done.size());
}

/// Gives the object a new number. An area comes with its file, that is why its place is touched.
std::optional<Path> Document::put(const Path& owner, const Object& object, bool with_new_name,
                                  const std::optional<core::Point>& cell) {
    std::optional<Path> place;
    object.visit([&]<class T>(T& part) {
        if constexpr (!std::is_same_v<T, core::Tome>) {
            if (!can_add(owner, kind_of<T>)) {
                return;
            }
            with_list(find(owner), kind_of<T>, [&](auto& list) {
                if constexpr (std::is_same_v<PartOf<decltype(list)>, T>) {
                    [[maybe_unused]] const int former = part.index;
                    part.index = new_index(list);
                    if constexpr (std::is_same_v<T, core::Area>) {
                        keep_ways(part, former);
                    }
                    list.add_as_is(object.as<T>());
                    if (with_new_name) {
                        make_unique(list, part);
                    }
                    place = owner / Step{kind_of<T>, part.index};
                }
            });
        }
    });
    if (place) {
        set_place(owner, object, cell);
        touch(*place);
    }
    return place;
}

/// The part comes in front of another one, or to the end.
void Document::arrange(const Path& place, std::optional<int> next) const {
    const Object object = find(place);
    object.visit([&]<class T>(T&) {
        with_list(find(owner_of(place)), kind_of<T>, [&](auto& list) {
            if constexpr (std::is_same_v<PartOf<decltype(list)>, T>) {
                list.move_before(object.as<T>(), next ? list.find(*next) : nullptr);
            }
        });
    });
}

void Document::take(const Path& place) {
    touch(place);
    const Object object = find(place);
    const Object owner = find(owner_of(place));
    object.visit([&]<class T>(T&) {
        with_list(owner, kind_of<T>, [&](auto& list) {
            if constexpr (std::is_same_v<PartOf<decltype(list)>, T>) {
                list.remove(object.as<T>());
            }
        });
    });
    const Step& part = place.back();
    if (const auto map = owner.as<core::Map>()) {
        forget(*map, part);
    } else if (const auto creature = owner.as<core::Creature>();
               creature && part.kind == Kind::Conversation &&
               creature->current_conversation == part.index) {
        creature->current_conversation = 0;  // Monster.cls:615
    }
}

void Document::add_missing(const Path& owner) {
    if (tome_->areas.empty()) {
        const auto area = tome_->areas.add();
        area->plot = std::make_shared<core::Plot>();
        add_empty_map(*area->plot, community_);
        touch({{Kind::Area, area->index}});
    } else if (const auto area = find(owner).as<core::Area>(); area && area->plot->maps.empty()) {
        add_empty_map(*area->plot, community_);
    }
}

/// Objects come from the library and from other tomes. Rules of 2004 cannot read all that is in the
/// files of 2.6.x.
void Document::adapt(const Object& object) const {
    if (community_) {
        return;
    }
    object.visit([](auto& whole) {
        core::visit_all(whole, []<class T>(T& part) {
            if constexpr (std::is_same_v<T, core::Creature>) {
                part.version = 0;
                part.home.clear();
                part.infos = {};
            } else if constexpr (std::is_same_v<T, core::Map>) {
                part.version = 0;
                part.wandering_creatures.clear();
                part.wander_hazard = part.wander_interval = 0;
            }
        });
    });
}

/// Finds a free spot for something new in an encounter, and drops references of a tile to what is
/// not on this map. A map that gets wandering creatures needs a version with them.
void Document::set_place(const Path& owner, const Object& object,
                         const std::optional<core::Point>& cell) {
    if (const auto map = find(owner).as<core::Map>()) {
        const auto entry = object.as<core::EntryPoint>();
        const auto encounter = object.as<core::Encounter>();
        if (const auto tile = object.as<core::Tile>()) {
            tile->tile_set = map->tile_sets.find(tile->tile_set) ? tile->tile_set : 0;
            tile->swap_tile = map->tiles.find(tile->swap_tile) ? tile->swap_tile : 0;
        } else if (object.as<core::Creature>()) {
            map->version = std::max(map->version, newest_map);
        } else if (cell && entry) {
            entry->map_x = cell->x;
            entry->map_y = cell->y;
        } else if (cell && encounter && map->contains(cell->x, cell->y)) {
            const Owners before(*map);
            map->at(cell->x, cell->y).encounter = encounter->index;
            before.settle(random_, *map);
        }
        return;
    }
    const auto encounter = find(owner).as<core::Encounter>();
    const auto map = find(owner_of(owner)).as<core::Map>();
    if (!encounter || !map) {
        return;
    }
    const auto place = [&](auto& somebody, auto&& anywhere) {
        if (cell && map->contains(cell->x, cell->y) &&
            map->at(cell->x, cell->y).encounter == encounter->index) {
            stand(*encounter, somebody, *cell);
        } else {
            somebody.map_x = somebody.map_y = 0;  // it has stood on another map
            anywhere(random_, *map, *encounter, somebody);
        }
    };
    if (const auto creature = object.as<core::Creature>()) {
        place(*creature, [](auto&... all) { core::place_creature(all...); });
    } else if (const auto item = object.as<core::Item>()) {
        place(*item, [](auto&... all) { core::place_item(all...); });
    }
}

std::optional<Path> Document::owner_on(Kind kind, const Path& map_place, core::Point cell) const {
    const auto map = find(map_place).as<core::Map>();
    if (!map || !map->contains(cell.x, cell.y)) {
        return std::nullopt;
    }
    if (kind == Kind::EntryPoint || kind == Kind::Encounter) {
        return map_place;
    }
    const auto encounter = map->encounter_at(cell.x, cell.y);
    if (!encounter || (kind != Kind::Creature && kind != Kind::Item)) {
        return std::nullopt;
    }
    return map_place / Step{Kind::Encounter, encounter->index};
}

std::optional<Path> Document::owner_on(const Path& place, const Path& map_place,
                                       core::Point cell) const {
    const auto map = find(map_place).as<core::Map>();
    if (place.empty() || !map || !map->contains(cell.x, cell.y)) {
        return std::nullopt;
    }
    const Kind kind = place.back().kind;
    const Path owner = owner_of(place);
    const bool is_here = (kind == Kind::Creature || kind == Kind::Item) && !owner.empty() &&
                         owner.back().kind == Kind::Encounter && owner_of(owner) == map_place;
    const auto found = owner_on(kind, map_place, cell);
    return found || !is_here ? found : std::optional(owner);
}

std::optional<Path> Document::bring(const Path& place, const Path& map_place, core::Point cell,
                                    int spot) {
    const auto owner = owner_on(place, map_place, cell);
    const Object object = find(place);
    if (!owner || !object) {
        return std::nullopt;
    }
    commit();
    const auto map = find(map_place).as<core::Map>();
    const auto encounter = find(*owner).as<core::Encounter>();
    if (encounter) {
        const Owners before(*map);
        map->at(cell.x, cell.y).encounter = encounter->index;
        before.settle(random_, *map);
    }
    std::optional<Path> result = place;
    if (*owner != owner_of(place)) {
        take(place);
        result = put(*owner, object, true, cell);
    } else {
        set_place(*owner, object, cell);
    }
    if (const auto creature = object.as<core::Creature>()) {
        stand(*encounter, *creature, cell, spot);
    } else if (const auto item = object.as<core::Item>()) {
        stand(*encounter, *item, cell, spot);
    }
    touch(map_place);
    commit();
    return result;
}

bool Document::can_make(const Path& place) const {
    const Object object = find(place);
    if (const auto map = object.as<core::Map>()) {
        return can_be_built(*map);
    }
    if (const auto item = object.as<core::Item>()) {
        return core::is_random(*item);
    }
    // Encounters that a theme keeps ready are not on a map.
    const auto map = place.empty() ? nullptr : find(owner_of(place)).as<core::Map>();
    if (const auto theme = object.as<core::Theme>(); theme && map) {
        const Share share = share_of(*map, *theme);
        return share.own + share.free > 0;
    }
    if (const auto encounter = object.as<core::Encounter>(); encounter && map) {
        constexpr int everything = core::Encounter::RegenCreatures | core::Encounter::RegenItems |
                                   core::Encounter::RegenTriggers |
                                   core::Encounter::RegenDescription;
        return core::has_bit(encounter->regen_flags, everything) &&
               map->themes.find(encounter->parent_theme);
    }
    return false;
}

bool Document::make(const Path& place, const core::Ruleset& rules) {
    if (!can_make(place)) {
        return false;
    }
    commit();
    const Object object = find(place);
    if (const auto map = object.as<core::Map>()) {
        make_map(random_, rules, *map);
    } else if (const auto item = object.as<core::Item>()) {
        make_item(random_, rules, *item);
    } else {
        const auto around = find(owner_of(place)).as<core::Map>();
        if (const auto theme = object.as<core::Theme>()) {
            core::spread_theme(random_, rules, *around, *theme);
        } else if (const auto encounter = object.as<core::Encounter>()) {
            refill(random_, rules, *around, *encounter);
        }
    }
    touch(place);
    commit();
    return true;
}

void Document::gather(const Path& place) {
    const auto encounter = find(place).as<core::Encounter>();
    const auto map = find(owner_of(place)).as<core::Map>();
    if (encounter && map) {
        creator::gather(random_, *map, *encounter);
        touch(place);
    }
}

void Document::settle(const Path& place, const Owners& before) {
    if (const auto map = find(place).as<core::Map>()) {
        before.settle(random_, *map);
        touch(place);
    }
}

/// The map has moved to another area. Whatever led to it leads there again.
void Document::redirect(const Path& old_map, const Path& new_map) {
    const auto change = [&](int& area, int& map) {
        const bool found = area == old_map.front().index && map == old_map.back().index;
        if (found) {
            area = new_map.front().index;
            map = new_map.back().index;
        }
        return found;
    };
    if (change(tome_->area_index, tome_->map_index)) {
        touch({});
    }
    for (const auto& area : tome_->areas) {
        if (!area->plot) {
            continue;
        }
        for (const auto& map : area->plot->maps) {
            for (const auto& entry : map->entry_points) {
                if (change(entry->area_index, entry->map_index)) {
                    touch({{Kind::Area, area->index}, {Kind::Map, map->index}});
                }
            }
        }
    }
}

}  // namespace ors::creator
