#include "creator/search_window.h"

#include <imgui.h>
#include <misc/cpp/imgui_stdlib.h>

#include <algorithm>
#include <array>
#include <cfloat>
#include <format>
#include <string_view>

#include "creator/labels.h"

namespace ors::creator {
namespace {

using Where = Query::Where;

constexpr std::array fields_to_search{
    std::pair(Where::Everywhere, "search.everywhere"), std::pair(Where::Names, "search.names"),
    std::pair(Where::Texts, "search.texts"), std::pair(Where::Scripts, "search.scripts"),
    std::pair(Where::Files, "search.files")};

/// In the order of the list.
constexpr std::array kinds{Kind::Creature,     Kind::Item,  Kind::Encounter,  Kind::Trigger,
                           Kind::Conversation, Kind::Topic, Kind::Factoid,    Kind::Journal,
                           Kind::Theme,        Kind::Map,   Kind::EntryPoint, Kind::Tile,
                           Kind::TileSet,      Kind::Area};

std::string name_of(Kind kind) { return "folder." + std::string(key_of(kind)); }

float width_of(std::string_view text) {
    return ImGui::CalcTextSize(text.data(), text.data() + text.size()).x;
}

/// The end of a text, as much of it as there is room for.
std::string end_of(std::string_view text, float room) {
    if (width_of(text) <= room) {
        return std::string(text);
    }
    constexpr std::string_view dots = "\u2026";
    room -= width_of(dots);
    while (!text.empty() && width_of(text) > room) {
        do {
            text.remove_prefix(1);
        } while (!text.empty() && (static_cast<unsigned char>(text.front()) & 0xC0) == 0x80);
    }
    return std::string(dots).append(text);
}

/// "Trapper Jungle / Boorish Boars", without the object itself. If there is no room for all of its
/// owners, the nearest ones stay.
std::string way_to(const Gui& gui, const Document& document, const Path& place, float room) {
    std::string way;
    for (Path owner = owner_of(place); !owner.empty(); owner = owner_of(owner)) {
        const std::string name = short_label_of(gui, document.find(owner));
        const std::string longer = way.empty() ? name : name + " / " + way;
        if (width_of(longer) > room) {
            constexpr std::string_view rest = "\u2026 / ";
            return way.empty() ? end_of(name, room) : std::string(rest).append(way);
        }
        way = longer;
    }
    return way;
}

bool is_same_place(const Found& a, const Found& b) {
    return a.place == b.place && a.key == b.key && a.line == b.line;
}

}  // namespace

void SearchWindow::open(bool on, bool to_replace) {
    is_open_ = on;
    comes_forward_ = wants_keyboard_ = on;
    opens_replacing_ = on && to_replace;
}

void SearchWindow::look() {
    const auto state = desk_.state();
    if (query_ == answered_ && state_ == state) {
        return;
    }
    if (query_ != answered_) {
        replaced_.reset();
        chosen_.reset();
    }
    const std::optional<Found> before =
        chosen_ && *chosen_ < found_.size() ? std::optional(found_[*chosen_]) : std::nullopt;
    answered_ = query_;
    state_ = state;
    found_ = search(desk_.document(), desk_.area(), query_);
    if (before) {
        // What came after it has its number now if it is not there any more.
        const auto now = std::ranges::find_if(
            found_, [&](const Found& found) { return is_same_place(found, *before); });
        if (now != found_.end()) {
            chosen_ = static_cast<std::size_t>(now - found_.begin());
        } else if (*chosen_ >= found_.size()) {
            chosen_.reset();
        }
    }
    rows_.clear();
    for (std::size_t i = 0; i < found_.size(); ++i) {
        if (i == 0 || found_[i].place != found_[i - 1].place) {
            rows_.push_back({i, true});
        }
        rows_.push_back({i, false});
    }
}

void SearchWindow::choose(std::size_t number) {
    chosen_ = number;
    desk_.show(found_[number].place);
}

void SearchWindow::go_on(int step) {
    look();
    if (found_.empty()) {
        open(true);
        return;
    }
    const std::size_t count = found_.size();
    const std::size_t next = !chosen_   ? (step > 0 ? 0 : count - 1)
                             : step > 0 ? (*chosen_ + 1) % count
                                        : (*chosen_ + count - 1) % count;
    choose(next);
    follows_chosen_ = true;
}

// ------------------------------------------------------------------------------ Window

void SearchWindow::frame() {
    if (!is_open_) {
        return;
    }
    const float letter = ImGui::GetFontSize();
    ImGui::SetNextWindowSize({letter * 24, letter * 40}, ImGuiCond_FirstUseEver);
    if (std::exchange(comes_forward_, false)) {
        ImGui::SetNextWindowFocus();
    }
    const std::string title = desk_.gui.text("search.title") + window;
    if (ImGui::Begin(title.c_str(), &is_open_)) {
        if (ImGui::Shortcut(ImGuiMod_Ctrl | ImGuiKey_W)) {
            is_open_ = false;
        }
        draw_query();
        look();
        draw_replacing();
        draw_list();
    }
    ImGui::End();
}

void SearchWindow::draw_query() {
    const Gui& gui = desk_.gui;
    if (std::exchange(wants_keyboard_, false)) {
        ImGui::SetKeyboardFocusHere();
    }
    ImGui::SetNextItemWidth(-1);
    const bool entered = ImGui::InputTextWithHint(
        "##text", gui.text("search.text").c_str(), &query_.text,
        ImGuiInputTextFlags_EnterReturnsTrue | ImGuiInputTextFlags_AutoSelectAll);
    gui.note("search.text");
    if (entered) {
        go_on(1);
        wants_keyboard_ = true;  // and Enter once more
    }

    const float space = ImGui::GetStyle().ItemInnerSpacing.x;
    const float half = (ImGui::GetContentRegionAvail().x - space) / 2;
    const auto now =
        std::ranges::find(fields_to_search, query_.where, &std::pair<Where, const char*>::first);
    ImGui::SetNextItemWidth(half);
    if (ImGui::BeginCombo("##where", gui.text(now->second).c_str())) {
        for (const auto& [where, key] : fields_to_search) {
            if (ImGui::Selectable(gui.text(key).c_str(), where == query_.where)) {
                query_.where = where;
            }
            gui.note(key);
        }
        ImGui::EndCombo();
    } else {
        gui.note("search.where");
    }
    ImGui::SameLine(0, space);
    ImGui::SetNextItemWidth(-1);
    draw_kinds();

    gui.checkbox("search.case", query_.matches_case);
    const std::string words = gui.text("search.words");
    const float width = ImGui::GetFrameHeight() + space + width_of(words);
    ImGui::SameLine();
    if (ImGui::GetContentRegionAvail().x < width) {
        ImGui::NewLine();
    }
    gui.checkbox("search.words", query_.whole_words);
}

void SearchWindow::draw_kinds() {
    const Gui& gui = desk_.gui;
    const std::string shown = query_.kind ? name_of(*query_.kind) : "search.all_kinds";
    if (!ImGui::BeginCombo("##kind", gui.text(shown).c_str(), ImGuiComboFlags_HeightLargest)) {
        gui.note("search.kind");
        return;
    }
    const auto offer = [&](const std::string& key, std::optional<Kind> kind) {
        if (ImGui::Selectable(gui.text(key).c_str(), kind == query_.kind)) {
            query_.kind = kind;
        }
        gui.note(key);
    };
    offer("search.all_kinds", {});
    for (const Kind kind : kinds) {
        offer(name_of(kind), kind);
    }
    ImGui::EndCombo();
}

// ---------------------------------------------------------------------------- Replacing

std::vector<Path> SearchWindow::places_of(Kind kind) const {
    std::vector<Path> all;
    for (const Found& found : found_) {
        if (!found.place.empty() && found.place.back().kind == kind &&
            (all.empty() || all.back() != found.place)) {
            all.push_back(found.place);
        }
    }
    return all;
}

void SearchWindow::replace(std::vector<Path> places) {
    desk_.later([this, places = std::move(places), copy = desk_.copies()[copy_]] {
        replaced_ = desk_.document().replace(places, copy.object);
        desk_.bring_files(copy);
        state_.reset();
    });
}

/// Am_mdi.Frm:1518
void SearchWindow::draw_replacing() {
    const Gui& gui = desk_.gui;
    if (std::exchange(opens_replacing_, false)) {
        ImGui::SetNextItemOpen(true);
    }
    const bool is_open = ImGui::CollapsingHeader(gui.label("search.replacing").c_str());
    gui.note("search.replacing");
    if (!is_open) {
        return;
    }
    if (copies_ != desk_.copies_made()) {
        copies_ = desk_.copies_made();
        copy_ = 0;  // the author has just made it
    }
    const auto& copies = desk_.copies();
    const auto kind_of_copy = [&](std::size_t number) {
        std::optional<Kind> kind;
        copies[number].object.visit([&]<class T>(const T&) { kind = kind_of<T>; });
        return kind && Document::can_replace(*kind) ? kind : std::nullopt;
    };
    while (copy_ < copies.size() && !kind_of_copy(copy_)) {
        ++copy_;
    }
    if (copy_ >= copies.size()) {
        ImGui::TextWrapped("%s", gui.text("search.no_copies").c_str());
        return;
    }
    const auto title_of = [&](std::size_t number) {
        const std::string kind = gui.text("kind." + std::string(key_of(*kind_of_copy(number))));
        return std::format("{}: {}", kind, short_label_of(gui, copies[number].object));
    };
    ImGui::SetNextItemWidth(-1);
    if (ImGui::BeginCombo("##copy", title_of(copy_).c_str())) {
        for (std::size_t i = 0; i < copies.size(); ++i) {
            if (!kind_of_copy(i)) {
                continue;
            }
            ImGui::PushID(static_cast<int>(i));
            if (ImGui::Selectable(title_of(i).c_str(), i == copy_)) {
                copy_ = i;
            }
            gui.note("copy " + short_label_of(gui, copies[i].object));
            ImGui::PopID();
        }
        ImGui::EndCombo();
    } else {
        gui.note("search.copy");
    }

    const std::vector<Path> all = places_of(*kind_of_copy(copy_));
    const std::optional<Path> now =
        chosen_ && std::ranges::find(all, found_[*chosen_].place) != all.end()
            ? std::optional(found_[*chosen_].place)
            : std::nullopt;
    ImGui::BeginDisabled(!now);
    if (gui.button("search.replace")) {
        replace({*now});
    }
    ImGui::EndDisabled();
    ImGui::SameLine();
    ImGui::BeginDisabled(all.empty());
    const std::string label =
        gui.text("search.replace_all", {{"count", static_cast<int>(all.size())}});
    if (ImGui::Button(Gui::named(label, "search.replace_all").c_str())) {
        replace(all);
    }
    gui.note("search.replace_all");
    ImGui::EndDisabled();
    if (replaced_) {
        ImGui::TextWrapped("%s", gui.text("search.replaced", {{"count", *replaced_}}).c_str());
    }
}

// -------------------------------------------------------------------------------- List

void SearchWindow::draw_list() {
    const Gui& gui = desk_.gui;
    if (query_.text.empty()) {
        ImGui::TextWrapped("%s", gui.text("search.nothing_to_find").c_str());
        return;
    }
    if (found_.empty()) {
        ImGui::TextUnformatted(gui.text("library.not_found").c_str());
        return;
    }
    ImGui::TextUnformatted(
        gui.text("search.found", {{"count", static_cast<int>(found_.size())}}).c_str());
    if (ImGui::BeginChild("found", {}, ImGuiChildFlags_Borders)) {
        const auto line = std::ranges::find_if(
            rows_, [&](const Row& row) { return !row.is_object && row.found == chosen_; });
        const bool follows = std::exchange(follows_chosen_, false) && line != rows_.end();
        ImGuiListClipper clipper;
        clipper.Begin(static_cast<int>(rows_.size()));
        if (follows) {
            clipper.IncludeItemByIndex(static_cast<int>(line - rows_.begin()));
        }
        while (clipper.Step()) {
            for (int i = clipper.DisplayStart; i < clipper.DisplayEnd; ++i) {
                const Row row = rows_[static_cast<std::size_t>(i)];
                const Found& found = found_[row.found];
                const bool is_chosen = !row.is_object && row.found == chosen_;
                ImGui::PushID(i);
                const ImVec2 corner = ImGui::GetCursorScreenPos();
                if (ImGui::Selectable(
                        "##row", is_chosen,
                        ImGuiSelectableFlags_AllowDoubleClick | ImGuiSelectableFlags_SelectOnNav)) {
                    choose(row.found);
                    if (ImGui::IsMouseDoubleClicked(ImGuiMouseButton_Left) ||
                        ImGui::IsKeyPressed(ImGuiKey_Enter)) {
                        desk_.open(found.place, found.line);
                    }
                }
                if (!row.is_object) {
                    gui.hint(found.text);
                }
                gui.note(row.is_object ? "found object " +
                                             short_label_of(gui, desk_.document().find(found.place))
                                       : std::format("found {}", row.found + 1));
                if (follows && is_chosen) {
                    ImGui::SetScrollHereY();
                }
                ImGui::SetCursorScreenPos(corner);
                if (row.is_object) {
                    draw_object(found);
                } else {
                    draw_found(found);
                }
                ImGui::PopID();
            }
        }
    }
    ImGui::EndChild();
}

/// The object, and on the right where it is.
void SearchWindow::draw_object(const Found& found) {
    const Gui& gui = desk_.gui;
    const Object object = desk_.document().find(found.place);
    const float height = ImGui::GetTextLineHeight();
    const ImVec2 corner = ImGui::GetCursorScreenPos();
    const float right = corner.x + ImGui::GetContentRegionAvail().x;
    const std::string label = short_label_of(gui, object);
    if (ImGui::IsItemHovered(ImGuiHoveredFlags_ForTooltip)) {
        const std::string way = way_to(gui, desk_.document(), found.place, FLT_MAX);
        gui.hint(way.empty() ? label : label + '\n' + way);
    }
    ImDrawList& list = *ImGui::GetWindowDrawList();
    const Kind kind = found.place.empty() ? Kind::Tome : found.place.back().kind;
    draw_icon(list, icon_of(kind), corner, height);
    const float left = corner.x + height * 1.4F;
    list.AddText({left, corner.y}, ImGui::GetColorU32(ImGuiCol_Text), label.c_str());
    const float room = right - left - width_of(label) - height;
    if (room > height * 3) {
        // The dots in front take some room too.
        const std::string way =
            way_to(gui, desk_.document(), found.place, room - width_of("\u2026 / "));
        list.AddText({right - width_of(way), corner.y}, ImGui::GetColorU32(ImGuiCol_TextDisabled),
                     way.c_str());
    }
    ImGui::Dummy({0, height});
}

/// The name of the field and a piece of its text, the letters that the author looks for are bright.
void SearchWindow::draw_found(const Found& found) {
    const Gui& gui = desk_.gui;
    const float height = ImGui::GetTextLineHeight();
    ImVec2 corner = ImGui::GetCursorScreenPos();
    const float right = corner.x + ImGui::GetContentRegionAvail().x;
    ImDrawList& list = *ImGui::GetWindowDrawList();
    const auto write = [&](const std::string& text, ImU32 colour) {
        list.AddText(corner, colour, text.c_str());
        corner.x += width_of(text);
    };
    corner.x += height * 1.4F;
    const std::string field =
        found.line < 0 ? gui.text(found.key) + ": " : std::format("{}  ", found.line + 1);
    write(field, ImGui::GetColorU32(ImGuiCol_TextDisabled));
    const std::string_view text = found.text;
    // There is room for the words behind it too.
    write(end_of(text.substr(0, found.from), (right - corner.x) * 0.5F),
          ImGui::GetColorU32(ImGuiCol_Text));
    const std::string match(text.substr(found.from, found.to - found.from));
    list.AddRectFilled(corner, {corner.x + width_of(match), corner.y + height},
                       ImGui::GetColorU32(ImGuiCol_TextSelectedBg));
    write(match, ImGui::GetColorU32(ImGuiCol_Text));
    write(std::string(text.substr(found.to)), ImGui::GetColorU32(ImGuiCol_Text));
    ImGui::Dummy({0, height});
}

}  // namespace ors::creator
