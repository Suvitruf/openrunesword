#include "creator/desk.h"

#include <algorithm>
#include <format>
#include <iterator>
#include <set>
#include <utility>

#include "core/game/tomes.h"
#include "core/log.h"
#include "core/text.h"
#include "core/world.h"
#include "creator/needs.h"

namespace ors::creator {
namespace {

/// The tome itself or one of its areas.
bool is_part_of_tome(std::string_view file) {
    const std::string name = core::to_lower(file);
    return name.ends_with(".tom") || name.ends_with(".rsa");
}

}  // namespace

Desk::Desk(const Gui& gui_, core::GameFiles game, core::PlayerFiles& own, Memory& memory_,
           Gallery::Settings settings)
    : gui(gui_), memory(memory_), game_(std::move(game)), own_(own), gallery_(files_, settings) {
    look_around();
}

void Desk::look_around() {
    files_ = game_;
    core::add_own_tomes(files_, own_);
    add_own_library(files_, own_);
    library_ = list_library(files_);
    ++files_version_;
    if (document_) {
        show_brought_files();
    }
    gallery_.forget();
}

void Desk::show_brought_files() {
    std::vector<std::string> names;
    for (const auto& [name, bytes] : brought_) {
        names.push_back(folder() + "/" + name);
    }
    files_.add(names, [this](const std::string& name) -> std::optional<std::string> {
        const auto found = brought_.find(std::string(core::name_of(name)));
        return found == brought_.end() ? std::nullopt : std::optional(found->second);
    });
}

void Desk::bring_files(const Guest& guest) {
    bool has_new = false;
    for (const auto& [name, file] :
         files_to_take(files_, needs_of(guest.object), guest.folder, folder())) {
        if (auto bytes = files_.read(file)) {
            brought_[name] = std::move(*bytes);
            has_new = true;
        }
    }
    if (has_new) {
        show_brought_files();
        ++brought_version_;
        ++files_version_;
        gallery_.forget();
    }
}

void Desk::write_files(const std::string& folder) {
    // An object may have gone again, and the author has never seen its files.
    std::set<std::string> needed;
    for (const Need& need : needs_of(Object(document_->tome()))) {
        for (const std::string& name : core::names_of_asset(need.kind, need.name)) {
            needed.insert(core::to_lower(name));
        }
    }
    std::erase_if(brought_, [&](const auto& file) {
        const bool is_needed =
            needed.contains(core::to_lower(file.first)) || added_.contains(file.first);
        const std::string name = folder + "/" + file.first;
        if (is_needed && !own_.write(name, file.second)) {
            core::log_error("Cannot write {}", name);
            return false;
        }
        return is_needed;
    });
    std::erase_if(added_, [&](const std::string& name) { return !brought_.contains(name); });
}

bool Desk::add_file(const std::string& name, std::string bytes) {
    // The disk may have the same name with other letters.
    remove_file(name);
    bool done = true;
    if (is_own()) {
        done = own_.write(folder() + "/" + name, bytes);
    } else {
        brought_[name] = std::move(bytes);
        added_.insert(name);
        ++brought_version_;
    }
    look_around();
    return done;
}

void Desk::remove_file(const std::string& name) {
    const auto is_it = [&](const std::string& other) {
        return core::equal_ignoring_case(other, name);
    };
    if (std::erase_if(brought_, [&](const auto& file) { return is_it(file.first); }) > 0) {
        std::erase_if(added_, is_it);
        ++brought_version_;
    }
    if (const std::string found = files_.find(folder(), name); !found.empty() && is_own()) {
        own_.remove(found);
    }
    look_around();
}

std::optional<std::string> Desk::take_delivery(const Path& place, std::string_view key) {
    if (!delivery_ || delivery_->place != place || delivery_->key != key) {
        return std::nullopt;
    }
    return std::exchange(delivery_, {})->name;
}

void Desk::put(std::unique_ptr<Document> document, std::string shelf) {
    document_ = std::move(document);
    ++tomes_;
    origin_ = document_->folder().empty() ? std::format("new {}", tomes_)
                                          : document_->folder() + "/" + document_->file();
    document_->set_seed(new_seed());
    shelf_ = std::move(shelf);
    if (!brought_.empty()) {
        brought_.clear();  // the former tome had these guests
        added_.clear();
        look_around();
    }
    work_.clear();
    opened_.clear();
    opened_maps_.clear();
    file_request_.reset();
    delivery_.reset();
    chosen_ = {};
    shown_.reset();
    rules_ = core::rules_for(core::load_worlds(files_), shelf_);
    const auto& areas = document_->tome()->areas;
    area_ = areas.empty() ? 0 : areas[0]->index;
}

bool Desk::put(const UnsavedTome& tome) {
    const auto read = [&](const std::string& name) {
        const auto file = tome.files.find(std::string(core::name_of(name)));
        // An area that this editor could not read is only in the folder of the tome.
        return file == tome.files.end() ? files_.read(name) : std::optional(file->second);
    };
    const bool was_saved = !tome.folder.empty();
    auto document = Document::open(read, was_saved ? tome.folder : tome.shelf + "/", tome.file);
    if (!document) {
        return false;
    }
    document->mark_unsaved(tome.folder, was_saved ? tome.file : "");
    put(std::move(document), tome.shelf);
    std::ranges::copy_if(tome.files, std::inserter(brought_, brought_.end()),
                         [](const auto& file) { return !is_part_of_tome(file.first); });
    added_ = tome.added;
    look_around();
    return true;
}

UnsavedTome Desk::unsaved_tome() const {
    const std::string& name = document_->tome()->name;
    UnsavedTome tome{.name = name,
                     .shelf = shelf_,
                     .folder = document_->folder(),
                     .file = document_->folder().empty() ? core::file_name_for(name) + ".tom"
                                                         : document_->file()};
    tome.files = document_->files_as(tome.file);
    tome.files.insert(brought_.begin(), brought_.end());
    tome.added = added_;
    return tome;
}

void Desk::set_seed(std::uint32_t seed) {
    seed_ = seed;
    document_->set_seed(new_seed());
}

std::string Desk::folder() const {
    return document_->folder().empty() ? shelf_ + "/" : document_->folder();
}

bool Desk::is_own() const {
    return !document_->folder().empty() &&
           own_.read(document_->folder() + "/" + document_->file()).has_value();
}

void Desk::do_work() {
    // The work may leave more work behind.
    for (const auto& work : std::exchange(work_, {})) {
        work();
    }
}

void Desk::go_through_history(bool forward) {
    later([this, forward] {
        if (const auto place = forward ? document_->redo() : document_->undo()) {
            // The object may be gone together with its owner.
            Path nearest = *place;
            while (!document_->find(nearest)) {
                nearest = owner_of(nearest);
            }
            show(nearest);
        }
    });
}

void Desk::show(const Path& place) {
    reveal(place);
    chosen_ = {place};
}

void Desk::reveal(const Path& place) {
    if (!place.empty() && place.front().kind == Kind::Area) {
        area_ = place.front().index;
    }
    shown_ = place;
}

std::optional<Path> Desk::place_for(Kind kind) const {
    if (kind == Kind::Area) {
        return Path{};
    }
    if (kind == Kind::Map) {
        const Path area{{Kind::Area, area_}};
        return document_->can_add(area, kind) ? std::optional(area) : std::nullopt;
    }
    // A creature for a map never goes to the tome itself: it would join the party.
    const bool is_on_map = !chosen_.place.empty() && chosen_.place.front().kind == Kind::Area;
    for (Path place = chosen_.place;; place = owner_of(place)) {
        if (document_->can_add(place, kind)) {
            return place;
        }
        if (place.empty() || (is_on_map && place.size() == 1)) {
            return std::nullopt;
        }
    }
}

void Desk::copy(const Path& place) {
    constexpr std::size_t most = 8;
    if (const Object object = document_->find(place); object && !place.empty()) {
        copies_.push_front({copy_of(object), folder()});
        ++copies_made_;
        if (copies_.size() > most) {
            copies_.pop_back();
        }
    }
}

std::optional<Kind> Desk::copied_kind() const {
    std::optional<Kind> kind;
    if (!copies_.empty()) {
        copies_.front().object.visit([&]<class T>(const T&) { kind = kind_of<T>; });
    }
    return kind;
}

std::optional<Path> Desk::paste(const Path& owner, const Guest& guest,
                                const std::optional<core::Point>& cell) {
    const auto place = document_->paste(owner, guest.object, cell);
    if (place) {
        bring_files(guest);
    }
    return place;
}

std::optional<Path> Desk::insert(const Path& owner, const Guest& guest,
                                 const std::optional<core::Point>& cell, std::optional<int> next) {
    const auto place = document_->insert(owner, guest.object, cell, next);
    if (place) {
        bring_files(guest);
    }
    return place;
}

}  // namespace ors::creator
