#include "creator/fields.h"

#include <misc/cpp/imgui_stdlib.h>

#include <algorithm>
#include <cfloat>
#include <format>
#include <optional>
#include <utility>

#include "core/text.h"
#include "creator/labels.h"

namespace ors::creator {
namespace {

/// The files end lines like Windows.
std::string without_returns(std::string_view text) {
    std::string result(text);
    std::erase(result, '\r');
    return result;
}

std::string with_returns(std::string_view text) {
    std::string result;
    for (const char sign : text) {
        if (sign == '\n') {
            result += '\r';
        }
        result += sign;
    }
    return result;
}

std::string hidden(std::string_view key) { return "##" + std::string(key); }

float width_of_numbers() {
    return std::min(ImGui::GetFontSize() * 7, ImGui::GetContentRegionAvail().x);
}

template <class T>
Choices choices_of(const core::Collection<T>& list) {
    Choices choices;
    for (const auto& part : list) {
        choices.push_back({part->index, label_of(Object(part))});
    }
    return choices;
}

}  // namespace

Choices terms(const Gui& gui, std::string_view prefix, int count, EnglishName english) {
    Choices choices;
    for (int i = 0; i < count; ++i) {
        std::string name = gui.text(std::format("{}.{}", prefix, i));
        const bool is_translated = gui.language() != l10n::Language::English;
        if (english != nullptr && is_translated && !english(i).starts_with('<')) {
            name += std::format(" \u2014 {}", english(i));
        }
        choices.push_back({i, std::move(name)});
    }
    return choices;
}

Choices protections(const Gui& gui) {
    Choices choices{{0, gui.text("protection.none")}};
    constexpr int immune = 10;
    for (int tenth = 1; tenth < immune; ++tenth) {
        choices.push_back({tenth, std::format("{} %", tenth * 10)});
    }
    choices.push_back({immune, gui.text("protection.immune")});
    choices.push_back({immune + 1, gui.text("protection.double")});
    choices.push_back({immune + 2, gui.text("protection.triple")});
    return choices;
}

// ------------------------------------------------------------------------------ Fields

void Fields::begin_row(std::string_view key) const {
    const float left = ImGui::GetCursorPosX();
    const float room = std::min(ImGui::GetFontSize() * 9, ImGui::GetContentRegionAvail().x / 2);
    ImGui::AlignTextToFramePadding();
    ImGui::TextUnformatted(gui.text(key).c_str());
    ImGui::SameLine();
    ImGui::SetCursorPosX(std::max(ImGui::GetCursorPosX(), left + room));
    ImGui::SetNextItemWidth(-FLT_MIN);
}

void Fields::end_row(std::string_view key) const {
    gui.note(key);
    gui.explain(key);
}

bool Fields::line(std::string_view key, std::string& text) const {
    begin_row(key);
    const bool edited = ImGui::InputText(hidden(key).c_str(), &text);
    end_row(key);
    if (edited) {
        changed();
    }
    return edited;
}

bool Fields::paragraph(std::string_view key, std::string& text, int lines) const {
    ImGui::TextUnformatted(gui.text(key).c_str());
    std::string shown = without_returns(text);
    const float height = ImGui::GetTextLineHeight() * static_cast<float>(lines) +
                         ImGui::GetStyle().FramePadding.y * 2;
    const bool edited = ImGui::InputTextMultiline(hidden(key).c_str(), &shown, {-FLT_MIN, height},
                                                  ImGuiInputTextFlags_WordWrap);
    end_row(key);
    if (edited) {
        text = with_returns(shown);
        changed();
    }
    return edited;
}

bool Fields::number(std::string_view key, int& value, Range range) const {
    begin_row(key);
    ImGui::SetNextItemWidth(width_of_numbers());
    return type_number(key, value, range);
}

bool Fields::type_number(std::string_view name, int& value, Range range) const {
    int shown = value;
    const bool edited = ImGui::InputInt(hidden(name).c_str(), &shown);
    end_row(name);
    shown = std::clamp(shown, range.from, range.to);
    if (!edited || shown == value) {
        return false;
    }
    value = shown;
    changed();
    return true;
}

bool Fields::patient_number(std::string_view key, int& value, Range range) const {
    begin_row(key);
    ImGui::SetNextItemWidth(width_of_numbers());
    // While somebody types, the number waits here.
    ImGuiStorage& storage = *ImGui::GetStateStorage();
    const ImGuiID id = ImGui::GetID(hidden(key).c_str());
    int waiting = storage.GetInt(id, value);
    const bool edited = ImGui::InputInt(hidden(key).c_str(), &waiting);
    const bool finished = ImGui::IsItemDeactivatedAfterEdit();
    end_row(key);
    if (!finished) {
        storage.SetInt(id, edited || ImGui::IsItemActive() ? waiting : value);
        return false;
    }
    const int wanted = std::clamp(waiting, range.from, range.to);
    storage.SetInt(id, wanted);
    if (wanted == value) {
        return false;
    }
    value = wanted;
    changed();
    return true;
}

bool Fields::choice(std::string_view key, int& value, const Choices& choices) const {
    begin_row(key);
    return choose(key, value, choices);
}

bool Fields::choose(std::string_view name, int& value, const Choices& choices,
                    ImGuiComboFlags flags) const {
    const auto now = std::ranges::find(choices, value, &Choice::value);
    const std::string shown = now != choices.end() ? now->name
                              : value < 0
                                  ? "?"
                                  : gui.text("field.unknown", {{"number", std::to_string(value)}});
    constexpr std::size_t many = 20;
    const bool is_long = choices.size() > many;
    flags |= is_long ? ImGuiComboFlags_HeightLargest : ImGuiComboFlags_HeightLarge;
    if (!ImGui::BeginCombo(hidden(name).c_str(), shown.c_str(), flags)) {
        end_row(name);
        return false;
    }
    const float letter = ImGui::GetFontSize();
    float width = letter * 12;
    bool takes_first = false;
    if (is_long) {
        for (const Choice& choice : choices) {
            width = std::max(width, ImGui::CalcTextSize(choice.name.c_str()).x);
        }
        width += ImGui::GetStyle().ScrollbarSize;
        takes_first = draw_filter(width);
        ImGui::BeginChild("choices", {width, letter * 18});
    }
    std::optional<int> chosen;
    for (const Choice& choice : choices) {
        if (is_long && !core::contains_ignoring_case(choice.name, desk.filter)) {
            continue;
        }
        ImGui::PushID(choice.value);
        if (ImGui::Selectable(choice.name.c_str(), choice.value == value) ||
            std::exchange(takes_first, false)) {
            chosen = choice.value;
        }
        gui.note("choice " + choice.name);
        if (choice.value == value && !is_long) {
            ImGui::SetItemDefaultFocus();
        } else if (choice.value == value && ImGui::IsWindowAppearing()) {
            ImGui::SetScrollHereY();
        }
        ImGui::PopID();
    }
    if (is_long) {
        ImGui::EndChild();
    }
    if (chosen) {
        ImGui::CloseCurrentPopup();
    }
    ImGui::EndCombo();
    if (!chosen || *chosen == value) {
        return false;
    }
    value = *chosen;
    changed();
    return true;
}

bool Fields::draw_filter(float width) const {
    if (ImGui::IsWindowAppearing()) {
        desk.filter.clear();
        ImGui::SetKeyboardFocusHere();
    }
    ImGui::SetNextItemWidth(width);
    const bool entered =
        ImGui::InputTextWithHint("##filter", gui.text("list.filter").c_str(), &desk.filter,
                                 ImGuiInputTextFlags_EnterReturnsTrue);
    gui.note("list.filter");
    return entered && !desk.filter.empty();
}

bool Fields::name(std::string_view key, std::string& text,
                  const std::function<std::vector<std::string>()>& names) const {
    begin_row(key);
    const float space = ImGui::GetStyle().ItemInnerSpacing.x;
    ImGui::SetNextItemWidth(-ImGui::GetFrameHeight() - space);
    bool edited = ImGui::InputText(hidden(key).c_str(), &text);
    end_row(key);
    ImGui::SameLine(0, space);
    const std::string list = std::string(key) + " list";
    if (ImGui::BeginCombo(hidden(list).c_str(), "",
                          ImGuiComboFlags_NoPreview | ImGuiComboFlags_HeightLargest |
                              ImGuiComboFlags_PopupAlignLeft)) {
        const float letter = ImGui::GetFontSize();
        bool takes_first = draw_filter(letter * 20);
        std::optional<std::string> chosen;
        if (ImGui::BeginChild("names", {letter * 20, letter * 14})) {
            for (const std::string& name : names()) {
                if (!core::contains_ignoring_case(name, desk.filter)) {
                    continue;
                }
                if (ImGui::Selectable(name.c_str(), name == text) ||
                    std::exchange(takes_first, false)) {
                    chosen = name;
                }
                gui.note("choice " + name);
            }
        }
        ImGui::EndChild();
        if (chosen) {
            edited = edited || *chosen != text;
            text = std::move(*chosen);
            ImGui::CloseCurrentPopup();
        }
        ImGui::EndCombo();
    } else {
        gui.note(list);
    }
    if (edited) {
        changed();
    }
    return edited;
}

bool Fields::flag(std::string_view key, bool& on) const {
    const bool clicked = gui.checkbox(key, on);
    gui.explain(key);
    if (clicked) {
        changed();
    }
    return clicked;
}

bool Fields::bit(std::string_view key, int& bits, int bit) const {
    bool on = core::has_bit(bits, bit);
    if (!flag(key, on)) {
        return false;
    }
    bits = core::with_bit(bits, bit, on);
    return true;
}

bool Fields::keys(std::string_view key, int& mask) const {
    begin_row(key);
    bool clicked = false;
    ImGui::PushID(std::string(key).c_str());
    for (int i = 0; i < 5; ++i) {
        const int bit = 8 << i;
        bool on = core::has_bit(mask, bit);
        if (ImGui::Checkbox(std::format("{}", i + 1).c_str(), &on)) {
            mask = core::with_bit(mask, bit, on);
            clicked = true;
        }
        gui.note(std::format("{} {}", key, i + 1));
        gui.explain(key);
        ImGui::SameLine();
    }
    ImGui::NewLine();
    ImGui::PopID();
    if (clicked) {
        changed();
    }
    return clicked;
}

// ------------------------------------------------------------------------------- Files

bool Fields::file(std::string_view key, std::string& name, core::Asset kind,
                  std::string_view none) const {
    // A file that the author has asked for is there now.
    std::optional<std::string> chosen = desk.take_delivery(place, key);
    begin_row(key);
    const std::string no_file = gui.text(none);
    if (can_be_played(kind)) {
        Gallery& gallery = desk.gallery();
        const bool is_playing = gallery.is_playing(kind, name);
        const std::string window = hidden(key) + ".film";
        ImGui::BeginDisabled(name.empty());
        if (gui.play_button(std::string(key) + ".play", is_playing)) {
            if (is_playing) {
                gallery.stop();
            } else {
                gallery.play(kind, name);
            }
            if (kind == core::Asset::Video) {
                ImGui::OpenPopup(window.c_str());
            }
        }
        ImGui::EndDisabled();
        if (kind == core::Asset::Video) {
            draw_film(window, name);
        }
        ImGui::SameLine();
        ImGui::SetNextItemWidth(-FLT_MIN);
    }
    const std::string shown = name.empty() ? no_file : name;
    if (ImGui::BeginCombo(hidden(key).c_str(), shown.c_str(), ImGuiComboFlags_HeightLargest)) {
        if (auto wanted = draw_files(key, name, kind, no_file)) {
            chosen = std::move(wanted);
            ImGui::CloseCurrentPopup();
        }
        ImGui::EndCombo();
    } else {
        end_row(key);
    }
    if (!chosen || *chosen == name) {
        return false;
    }
    name = std::move(*chosen);
    if (kind == core::Asset::Sound && !name.empty()) {
        desk.gallery().play(kind, name);
    }
    changed();
    return true;
}

/// The list of files with a field to look for them, and a picture beside it.
std::optional<std::string> Fields::draw_files(std::string_view key, const std::string& name,
                                              core::Asset kind, const std::string& no_file) const {
    const float letter = ImGui::GetFontSize();
    const bool takes_first = draw_filter(letter * 16);
    std::vector<std::string_view> names{std::string_view()};
    for (const std::string& file : desk.gallery().names(kind)) {
        if (core::contains_ignoring_case(file, desk.filter)) {
            names.push_back(file);
        }
    }
    std::optional<std::string> chosen;
    if (takes_first && names.size() > 1) {
        chosen = names[1];  // behind "no file"
    }
    std::string looked_at = name;
    if (ImGui::BeginChild("files", {letter * 16, letter * 18})) {
        const auto now = std::ranges::find_if(
            names, [&](std::string_view file) { return core::equal_ignoring_case(file, name); });
        ImGuiListClipper clipper;
        clipper.Begin(static_cast<int>(names.size()));
        if (now != names.end()) {
            clipper.IncludeItemByIndex(static_cast<int>(now - names.begin()));
        }
        while (clipper.Step()) {
            for (int i = clipper.DisplayStart; i < clipper.DisplayEnd; ++i) {
                const std::string file(names[static_cast<std::size_t>(i)]);
                const bool is_now = core::equal_ignoring_case(file, name);
                if (ImGui::Selectable((file.empty() ? no_file : file).c_str(), is_now)) {
                    chosen = file;
                }
                gui.note("file " + file);
                if (ImGui::IsItemHovered() || ImGui::IsItemFocused()) {
                    looked_at = file;
                }
                if (is_now && ImGui::IsWindowAppearing()) {
                    ImGui::SetScrollHereY();
                }
            }
        }
    }
    ImGui::EndChild();
    if (has_picture(kind)) {
        ImGui::SameLine();
        draw_preview(kind, looked_at, letter * 18);
    }
    if (gui.button("file.add")) {
        desk.ask_for_file({.kind = kind, .place = place, .key = std::string(key)});
        ImGui::CloseCurrentPopup();
    }
    return chosen;
}

void Fields::draw_preview(core::Asset kind, std::string_view name, float size) const {
    if (ImGui::BeginChild("preview", {size, size}, ImGuiChildFlags_Borders)) {
        const engine::Texture& picture = desk.gallery().picture(kind, name);
        const ImVec2 room = ImGui::GetContentRegionAvail();
        if (picture) {
            const float scale =
                std::min({room.x / picture.width(), room.y / picture.height(), 1.0F});
            const ImVec2 corner = ImGui::GetCursorPos();
            ImGui::SetCursorPos({corner.x + (room.x - picture.width() * scale) / 2,
                                 corner.y + (room.y - picture.height() * scale) / 2});
            draw_picture(picture, room);
        }
    }
    ImGui::EndChild();
}

void Fields::draw_film(const std::string& window, const std::string& name) const {
    Gallery& gallery = desk.gallery();
    bool& is_shown =
        *ImGui::GetStateStorage()->GetBoolRef(ImGui::GetID((window + ".shown").c_str()));
    if (ImGui::BeginPopup(window.c_str())) {
        is_shown = true;
        const float letter = ImGui::GetFontSize();
        const engine::Texture& picture = gallery.picture(core::Asset::Video, name);
        if (picture) {
            draw_picture(picture, {letter * 32, letter * 24});
        }
        if (!gallery.is_playing(core::Asset::Video, name)) {
            ImGui::CloseCurrentPopup();
        }
        ImGui::EndPopup();
    } else if (std::exchange(is_shown, false)) {
        gallery.stop();
    }
}

// ------------------------------------------------------------------------------- Tiles

bool Fields::pick(std::string_view key, int& value, const std::string& shown,
                  const std::vector<Pick>& picks, const core::Map& map) const {
    begin_row(key);
    if (!ImGui::BeginCombo(hidden(key).c_str(), shown.c_str(), ImGuiComboFlags_HeightLargest)) {
        end_row(key);
        return false;
    }
    constexpr int in_row = 8;
    const TileSheet sheet = desk.gallery().tiles(map.picture);
    const ImGuiStyle& style = ImGui::GetStyle();
    const ImVec2 size{TileSheet::tile_width / 2.0F, TileSheet::tile_height / 2.0F};
    const float width =
        (size.x + style.ItemSpacing.x) * in_row + style.ScrollbarSize + style.WindowPadding.x;
    std::optional<int> chosen;
    if (ImGui::BeginChild("tiles", {width, (size.y + style.ItemSpacing.y) * 9})) {
        int column = 0;
        for (const Pick& pick : picks) {
            if (column++ % in_row != 0) {
                ImGui::SameLine();
            }
            ImGui::PushID(pick.value);
            const ImVec2 corner = ImGui::GetCursorPos();
            if (ImGui::Selectable("##tile", pick.value == value, 0, size)) {
                chosen = pick.value;
            }
            gui.note(std::format("tile {}", pick.value));
            gui.hint(pick.name);
            if (pick.value == value && ImGui::IsWindowAppearing()) {
                ImGui::SetScrollHereY();
            }
            ImGui::SetCursorPos(corner);
            draw_part(sheet.texture, sheet.part(pick.picture), size);
            ImGui::PopID();
        }
    }
    ImGui::EndChild();
    if (chosen) {
        ImGui::CloseCurrentPopup();
    }
    ImGui::EndCombo();
    if (!chosen || *chosen == value) {
        return false;
    }
    value = *chosen;
    changed();
    return true;
}

bool Fields::tile(std::string_view key, int& index, const core::Map& map) const {
    constexpr int nothing = -1;  // an empty picture
    std::vector<Pick> picks{{0, nothing, gui.text("tile.none")}};
    std::string shown = gui.text("field.unknown", {{"number", std::to_string(index)}});
    for (const auto& tile : map.tiles) {
        picks.push_back({tile->index, tile->picture_index, tile->name});
    }
    for (const Pick& pick : picks) {
        shown = pick.value == index ? pick.name : shown;
    }
    return pick(key, index, shown, picks, map);
}

bool Fields::tile_picture(std::string_view key, int& number, const core::Map& map) const {
    std::vector<Pick> picks;
    for (int i = 0; i < desk.gallery().tiles(map.picture).count(); ++i) {
        picks.push_back({i, i, std::to_string(i)});
    }
    return pick(key, number, std::to_string(number), picks, map);
}

// -------------------------------------------------------------------------------- Ways

// AM_EntryPoint.frm:482, Am_TomeProp.frm:858
bool Fields::way(int& area, int& map, int& entry, const Choices& others) const {
    const core::Tome& tome = *desk.document().tome();
    Choices areas = others;
    for (Choice& choice : choices_of(tome.areas)) {
        areas.push_back(std::move(choice));
    }
    const auto maps_of = [&](int area_number) {
        const auto found = tome.areas.find(area_number);
        return found && found->plot ? choices_of(found->plot->maps) : Choices();
    };
    const auto entries_of = [&](int area_number, int map_number) {
        const auto found = tome.areas.find(area_number);
        const auto place = found && found->plot ? found->plot->maps.find(map_number) : nullptr;
        return place ? choices_of(place->entry_points) : Choices();
    };
    const auto first = [](const Choices& choices) {
        return choices.empty() ? 0 : choices.front().value;
    };
    bool edited = false;
    if (choice("way.area", area, areas)) {
        map = first(maps_of(area));
        entry = first(entries_of(area, map));
        edited = true;
    }
    ImGui::BeginDisabled(area <= 0);
    if (choice("way.map", map, maps_of(area))) {
        entry = first(entries_of(area, map));
        edited = true;
    }
    edited = choice("way.entry", entry, entries_of(area, map)) || edited;
    ImGui::EndDisabled();
    return edited;
}

void Fields::make(std::string_view key) const {
    ImGui::BeginDisabled(!desk.document().can_make(place));
    if (gui.button(key)) {
        // Other windows may be going through the encounters that will be gone.
        desk.later([&here = desk, object = place] { here.document().make(object, here.rules()); });
    }
    gui.explain(key);
    ImGui::EndDisabled();
}

void Fields::fact(std::string_view key, const std::string& value) const {
    begin_row(key);
    ImGui::TextUnformatted(value.c_str());
    end_row(key);
}

void Fields::warning(std::string_view key) const {
    ImGui::PushStyleColor(ImGuiCol_Text, IM_COL32(244, 206, 70, 255));
    ImGui::TextWrapped("%s", gui.text(key).c_str());
    ImGui::PopStyleColor();
    gui.note(key);
}

// ------------------------------------------------------------------- Pages and columns

Page::Page(const Gui& gui, std::string_view key) {
    begin(gui, gui.text(key), key, ImGuiTabItemFlags_None);
}

Page::Page(const Gui& gui, std::string_view key, std::size_t count, ImGuiTabItemFlags flags) {
    begin(gui, count == 0 ? gui.text(key) : std::format("{} ({})", gui.text(key), count), key,
          flags);
}

void Page::begin(const Gui& gui, const std::string& title, std::string_view key,
                 ImGuiTabItemFlags flags) {
    is_open_ = ImGui::BeginTabItem(Gui::named(title, key).c_str(), nullptr, flags);
    gui.note(key);
    if (is_open_) {
        ImGui::BeginChild("page");
    }
}

Page::~Page() {
    if (is_open_) {
        ImGui::EndChild();
        ImGui::EndTabItem();
    }
}

Columns::Columns(const char* name, int count)
    : is_open_(ImGui::BeginTable(name, count, ImGuiTableFlags_SizingStretchSame)) {
    next();
}

Columns::~Columns() {
    if (is_open_) {
        ImGui::EndTable();
    }
}

void Columns::next() const {
    if (is_open_) {
        ImGui::TableNextColumn();
    }
}

// ---------------------------------------------------------------------------- Pictures

float draw_picture(const engine::Texture& texture, ImVec2 room) {
    if (!texture) {
        return 1;
    }
    const float scale = std::min({room.x / texture.width(), room.y / texture.height(), 1.0F});
    draw_part(texture, {0, 0, 1, 1}, {texture.width() * scale, texture.height() * scale});
    return scale;
}

void draw_part(const engine::Texture& texture, const SDL_FRect& part, ImVec2 size, bool flipped) {
    if (!texture || part.w <= 0) {
        ImGui::Dummy(size);
        return;
    }
    // Large pixels stay sharp, but a picture that becomes smaller looks better without that.
    const bool is_smaller = size.x < texture.width() * part.w;
    const ImGuiPlatformIO& platform = ImGui::GetPlatformIO();
    ImDrawList& list = *ImGui::GetWindowDrawList();
    if (!is_smaller) {
        list.AddCallback(platform.DrawCallback_SetSamplerNearest, nullptr);
    }
    const float left = part.x;
    const float right = part.x + part.w;
    ImGui::Image(reinterpret_cast<ImTextureID>(texture.get()), size,
                 {flipped ? right : left, part.y}, {flipped ? left : right, part.y + part.h});
    if (!is_smaller) {
        list.AddCallback(platform.DrawCallback_SetSamplerLinear, nullptr);
    }
}

}  // namespace ors::creator
