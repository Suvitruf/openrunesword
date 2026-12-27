#include "creator/wizard_dialog.h"

#include <imgui.h>
#include <misc/cpp/imgui_stdlib.h>

#include <algorithm>
#include <format>
#include <set>
#include <string_view>
#include <utility>

#include "core/game/map_layout.h"
#include "core/text.h"
#include "creator/fields.h"
#include "creator/labels.h"
#include "creator/library.h"
#include "creator/tome_dialogs.h"

namespace ors::creator {
namespace {

constexpr int by_dice = -1;

ImVec2 page_size() { return {ImGui::GetFontSize() * 54, ImGui::GetFontSize() * 30}; }

/// The preview changes nothing.
template <class T>
Object to_look_at(const std::shared_ptr<const T>& object) {
    return Object(std::const_pointer_cast<T>(object));
}

/// Names of the objects. If several have the same one, the place of the file follows: "Level 1
/// Creatures (Calm Village/Level 1 Creatures)".
template <class T>
std::vector<std::string> names_of(const Gui& gui, const std::vector<core::FromLibrary<T>>& files) {
    std::vector<std::string> names;
    for (const auto& [file, object] : files) {
        const auto has_name = [&](const auto& other) { return other.object->name == object->name; };
        if (std::ranges::count_if(files, has_name) == 1) {
            names.push_back(object->name);
            continue;
        }
        const std::string path = file.substr(0, file.rfind('.'));
        const std::size_t folder = path.rfind('/', path.rfind('/') - 1);
        names.push_back(std::format("{} ({})", object->name,
                                    path.starts_with(own_library)
                                        ? gui.text("library.own") + path.substr(own_library.size())
                                        : path.substr(folder + 1)));
    }
    return names;
}

/// A phrase and a list to choose from.
bool choose(const Gui& gui, std::string_view key, int& value, const Choices& choices) {
    ImGui::AlignTextToFramePadding();
    ImGui::TextUnformatted(gui.text(key).c_str());
    ImGui::SameLine(ImGui::GetFontSize() * 9);
    ImGui::SetNextItemWidth(ImGui::GetFontSize() * 15);
    const auto now = std::ranges::find(choices, value, &Choice::value);
    const bool is_open = ImGui::BeginCombo(("##" + std::string(key)).c_str(),
                                           now == choices.end() ? "?" : now->name.c_str());
    gui.note(key);
    gui.explain(key);
    if (!is_open) {
        return false;
    }
    bool is_changed = false;
    for (const Choice& choice : choices) {
        if (ImGui::Selectable(choice.name.c_str(), choice.value == value)) {
            value = choice.value;
            is_changed = true;
        }
        gui.note("choice " + choice.name);
    }
    ImGui::EndCombo();
    return is_changed;
}

/// The same, and the first line means that the dice decide.
void choose(const Gui& gui, std::string_view key, std::optional<int>& value, Choices choices) {
    choices.insert(choices.begin(), {by_dice, gui.text("wizard.by_dice")});
    int number = value.value_or(by_dice);
    if (choose(gui, key, number, choices)) {
        value = number == by_dice ? std::nullopt : std::optional(number);
    }
}

/// How many maps of this kind the author wants.
bool draw_count(const Gui& gui, const std::string& name, int& count) {
    constexpr int most = 9;
    const int before = count;
    const ImVec2 size{ImGui::GetFrameHeight(), 0};
    ImGui::BeginDisabled(count == 0);
    count -= ImGui::Button("−", size) ? 1 : 0;
    gui.note("less " + name);
    ImGui::EndDisabled();
    ImGui::SameLine();
    ImGui::AlignTextToFramePadding();
    ImGui::Text("%d", count);
    ImGui::SameLine();
    ImGui::BeginDisabled(count == most);
    count += ImGui::Button("+", size) ? 1 : 0;
    gui.note("more " + name);
    ImGui::EndDisabled();
    return count != before;
}

/// The list on the left. The right half is for what is chosen there.
bool begin_list(const char* name, float height) {
    return ImGui::BeginChild(name, {page_size().x * 0.42F, height}, ImGuiChildFlags_Borders);
}

bool begin_details(float height) {
    ImGui::SameLine();
    return ImGui::BeginChild("details", {0, height});
}

}  // namespace

WizardDialog::WizardDialog(const Gui& gui, const core::GameFiles& files, Gallery::Settings settings)
    : Dialog("wizard.title"),
      gui_(gui),
      files_(files),
      gallery_(files, settings),
      preview_(gui, gallery_),
      worlds_(core::load_worlds(files)) {
    look_at_world();
}

void WizardDialog::open_again() {
    Dialog::open_again();
    confirmed_ = false;
}

void WizardDialog::look_at_world() {
    beginnings_.clear();
    materials_ = {};
    if (!worlds_.empty()) {
        const core::World& world = worlds_[world_];
        for (core::TomeFile& file : core::list_stories(files_, world, own_library)) {
            beginnings_.push_back({.file = file.folder + "/" + file.file,
                                   .name = file.tome->name,
                                   .story = std::move(file.tome),
                                   .map = nullptr});
        }
        materials_ = core::list_materials(files_, world, own_library);
    }
    map_names_ = names_of(gui_, materials_.maps);
    theme_names_ = names_of(gui_, materials_.themes);
    for (std::size_t i = 0; i < materials_.maps.size(); ++i) {
        const auto& [file, map] = materials_.maps[i];
        if (auto story = core::story_of(*map)) {
            beginnings_.push_back(
                {.file = file, .name = map_names_[i], .story = std::move(story), .map = map});
        }
    }
    drafts_.assign(materials_.maps.size(), {});
    stories_.assign(materials_.themes.size(), false);
    begin_with(0);
}

void WizardDialog::begin_with(std::size_t number) {
    beginning_ = number;
    map_.reset();
    plan_.first = {};
    name_ = gui_.text("wizard.default_name");
    comments_.clear();
    if (number < beginnings_.size() && !beginnings_[number].map) {
        const core::Tome& story = *beginnings_[number].story;
        name_ = story.name;
        comments_ = story.comments;
        const int size = plan_.wish.size;
        plan_.wish = core::usual_wish(story);
        plan_.wish.size = size;
    }
}

core::MadeTome WizardDialog::make(core::vb::Random& random) const {
    core::TomePlan plan = plan_;
    if (!dice_choose_maps_) {
        plan.maps.emplace();
        for (std::size_t i = 0; i < drafts_.size(); ++i) {
            for (int copy = 0; copy < drafts_[i].count; ++copy) {
                plan.maps->push_back({materials_.maps[i].object, drafts_[i].wish});
            }
        }
    }
    if (!dice_choose_stories_) {
        plan.story_themes.emplace();
        for (std::size_t i = 0; i < stories_.size(); ++i) {
            if (stories_[i]) {
                plan.story_themes->push_back(materials_.themes[i].object);
            }
        }
    }
    core::MadeTome made =
        core::make_tome(materials_, worlds_[world_], random, *beginnings_[beginning_].story, plan);
    made.tome->name = name_;
    made.tome->comments = comments_;
    return made;
}

std::vector<std::string> WizardDialog::own_folders() const {
    std::set<std::string> folders;
    const auto add = [&](const std::string& file) {
        if (file.starts_with(own_library)) {
            folders.emplace(core::folder_of(file));
        }
    };
    add(beginnings_[beginning_].file);
    for (const auto& map : materials_.maps) {
        add(map.file);
    }
    for (const auto& theme : materials_.themes) {
        add(theme.file);
    }
    return {folders.begin(), folders.end()};
}

// ------------------------------------------------------------------------------- Pages

void WizardDialog::frame(const Gui& /*gui*/) {
    gallery_.begin_frame(folder_);
    const auto page = [&](std::string_view key, auto draw) {
        if (gui_.begin_tab(key)) {
            if (ImGui::BeginChild("page", page_size())) {
                draw();
            }
            ImGui::EndChild();
            ImGui::EndTabItem();
        }
    };
    const bool has_beginning = beginning_ < beginnings_.size();
    if (ImGui::BeginTabBar("pages")) {
        page("wizard.beginning", [&] { draw_beginnings(); });
        if (has_beginning) {
            page("wizard.tome", [&] { draw_tome(); });
            page("wizard.maps", [&] { draw_maps(); });
            page("wizard.stories", [&] { draw_stories(); });
        }
        ImGui::EndTabBar();
    }
    ImGui::TextDisabled("%s", gui_.text("wizard.rest").c_str());
    ImGui::BeginDisabled(!has_beginning);
    if (gui_.button("button.create")) {
        confirmed_ = true;
        close();
    }
    ImGui::EndDisabled();
    ImGui::SameLine();
    if (gui_.button("button.cancel")) {
        close();
    }
}

void WizardDialog::show(const Object& object, const std::string& file) {
    folder_ = core::folder_of(file);
    preview_.show(object);
    preview_.draw();
}

/// Uber Wizard.frm:480
void WizardDialog::draw_beginnings() {
    if (worlds_.size() > 1) {
        Choices worlds;
        for (const core::World& world : worlds_) {
            const std::string name = world_of(world.folder);
            worlds.push_back({static_cast<int>(worlds.size()),
                              name.empty() ? gui_.text("open.game")
                                           : gui_.text("open.world", {{"world", name}})});
        }
        if (int number = static_cast<int>(world_); choose(gui_, "wizard.world", number, worlds)) {
            world_ = static_cast<std::size_t>(number);
            look_at_world();
        }
    }
    if (beginnings_.empty()) {
        ImGui::TextWrapped("%s", gui_.text("wizard.no_beginning").c_str());
        return;
    }
    ImGui::TextWrapped("%s", gui_.text("wizard.choose_beginning").c_str());
    const float height = ImGui::GetContentRegionAvail().y;
    std::optional<std::size_t> chosen;
    if (begin_list("beginnings", height)) {
        for (const bool is_map : {false, true}) {
            bool has_title = false;
            for (std::size_t i = 0; i < beginnings_.size(); ++i) {
                const Beginning& beginning = beginnings_[i];
                if ((beginning.map != nullptr) != is_map) {
                    continue;
                }
                if (!std::exchange(has_title, true)) {
                    gui_.title(is_map ? "wizard.single_maps" : "wizard.ready_stories");
                }
                ImGui::PushID(static_cast<int>(i));
                if (ImGui::Selectable(beginning.name.c_str(), i == beginning_,
                                      ImGuiSelectableFlags_NoAutoClosePopups)) {
                    chosen = i;
                }
                gui_.note("beginning " + beginning.name);
                ImGui::PopID();
            }
        }
    }
    ImGui::EndChild();
    if (chosen) {
        begin_with(*chosen);
    }
    const Beginning& beginning = beginnings_[beginning_];
    if (begin_details(height)) {
        show(beginning.map ? to_look_at(beginning.map) : Object(beginning.story), beginning.file);
    }
    ImGui::EndChild();
}

/// Uber Wizard.frm:374
void WizardDialog::draw_tome() {
    ImGui::TextUnformatted(gui_.text("field.name").c_str());
    ImGui::SetNextItemWidth(-1);
    ImGui::InputText("##name", &name_);
    gui_.note("field.name");
    ImGui::TextUnformatted(gui_.text("tome.comments").c_str());
    ImGui::InputTextMultiline("##comments", &comments_, {-1, ImGui::GetFontSize() * 9},
                              ImGuiInputTextFlags_WordWrap);
    gui_.note("tome.comments");
    gui_.explain("tome.comments");
    choose(gui_, "challenge.party", plan_.wish.party, terms(gui_, "party", 4));
    choose(gui_, "challenge.level", plan_.wish.level, terms(gui_, "level", 4));
    choose(gui_, "wizard.size", plan_.wish.size, terms(gui_, "tome_size", 4));
}

/// Uber Wizard.frm:289
void WizardDialog::draw_maps() {
    gui_.checkbox("wizard.dice_choose_maps", dice_choose_maps_);
    const float height = ImGui::GetContentRegionAvail().y;
    const auto first = core::first_map_of(*beginnings_[beginning_].story);
    if (dice_choose_maps_) {
        map_.reset();
    }
    if (begin_list("maps", height)) {
        const std::string name = gui_.text("wizard.first_map", {{"map", first->name}});
        const float indent = ImGui::GetFontSize() * 6;
        ImGui::SetCursorPosX(indent);
        if (ImGui::Selectable(name.c_str(), !map_, ImGuiSelectableFlags_NoAutoClosePopups)) {
            map_.reset();
        }
        gui_.note("wizard.first_map");
        ImGui::BeginDisabled(dice_choose_maps_);
        for (std::size_t i = 0; i < drafts_.size(); ++i) {
            const std::string& map = map_names_[i];
            ImGui::PushID(static_cast<int>(i));
            if (draw_count(gui_, map, drafts_[i].count)) {
                map_ = i;
            }
            ImGui::SameLine(indent);
            if (ImGui::Selectable(map.c_str(), map_ == i, ImGuiSelectableFlags_NoAutoClosePopups)) {
                map_ = i;
            }
            gui_.note("map " + map);
            ImGui::PopID();
        }
        ImGui::EndDisabled();
    }
    ImGui::EndChild();
    if (begin_details(height)) {
        const auto map = map_ ? materials_.maps[*map_].object : first;
        draw_wish(*map, map_ ? drafts_[*map_].wish : plan_.first);
        show(to_look_at(map), map_ ? materials_.maps[*map_].file : beginnings_[beginning_].file);
    }
    ImGui::EndChild();
}

/// How the generator makes the map, and who lives there. Uber Wizard.frm:241
void WizardDialog::draw_wish(const core::Map& map, core::MapWish& wish) const {
    const bool has_layout =
        core::is_made_up(map) && map.default_style != static_cast<int>(core::MapStyle::None);
    if (has_layout) {
        choose(gui_, "wizard.map_size", wish.size, terms(gui_, "map_size", 4));
        Choices rooms;
        for (const core::Limits& limits : core::rooms_of_maps) {
            rooms.push_back({static_cast<int>(rooms.size()),
                             std::format("{}\u2013{}", limits.least, limits.most)});
        }
        choose(gui_, "wizard.rooms", wish.rooms, std::move(rooms));
    }
    if (!core::needs_theme(map)) {
        ImGui::TextWrapped("%s", gui_.text("wizard.finished_map").c_str());
        return;
    }
    gui_.title("wizard.themes");
    ImGui::TextWrapped("%s", gui_.text("wizard.themes_by_dice").c_str());
    if (ImGui::BeginChild("themes", {0, ImGui::GetFontSize() * 11}, ImGuiChildFlags_Borders)) {
        for (std::size_t i = 0; i < theme_names_.size(); ++i) {
            const auto& theme = materials_.themes[i].object;
            const std::string& name = theme_names_[i];
            if (core::is_story_theme(*theme)) {
                continue;
            }
            const auto place = std::ranges::find(wish.themes, theme);
            bool is_chosen = place != wish.themes.end();
            if (ImGui::Checkbox(name.c_str(), &is_chosen)) {
                if (is_chosen) {
                    wish.themes.push_back(theme);
                } else {
                    wish.themes.erase(place);
                }
            }
            gui_.note("theme " + name);
            if (!core::trim(theme->comments).empty()) {
                gui_.hint(theme->comments);
            }
        }
    }
    ImGui::EndChild();
}

/// Uber Wizard.frm:584
void WizardDialog::draw_stories() {
    ImGui::TextWrapped("%s", gui_.text("wizard.about_stories").c_str());
    gui_.checkbox("wizard.dice_choose_stories", dice_choose_stories_);
    const float height = ImGui::GetContentRegionAvail().y;
    std::optional<std::size_t> shown;
    if (begin_list("stories", height)) {
        ImGui::BeginDisabled(dice_choose_stories_);
        for (std::size_t i = 0; i < stories_.size(); ++i) {
            const std::string& name = theme_names_[i];
            if (!core::is_story_theme(*materials_.themes[i].object)) {
                continue;
            }
            if (!shown || i == story_) {
                shown = i;
            }
            ImGui::PushID(static_cast<int>(i));
            bool is_chosen = stories_[i];
            if (ImGui::Checkbox("##chosen", &is_chosen)) {
                stories_[i] = is_chosen;
                story_ = i;
            }
            gui_.note("story " + name);
            ImGui::SameLine();
            if (ImGui::Selectable(name.c_str(), i == story_,
                                  ImGuiSelectableFlags_NoAutoClosePopups)) {
                story_ = i;
            }
            gui_.note("about " + name);
            ImGui::PopID();
        }
        ImGui::EndDisabled();
    }
    ImGui::EndChild();
    if (begin_details(height) && shown) {
        const auto& [file, theme] = materials_.themes[*shown];
        show(to_look_at(theme), file);
    }
    ImGui::EndChild();
}

}  // namespace ors::creator
