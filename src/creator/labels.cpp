#include "creator/labels.h"

#include <algorithm>
#include <array>
#include <format>
#include <numeric>
#include <type_traits>

#include "core/files.h"
#include "core/model/names.h"
#include "core/text.h"

namespace ors::creator {
namespace {

/// Not in the middle of a letter.
std::string shortened(std::string_view text, int letters) {
    for (std::size_t i = 0; i < text.size(); ++i) {
        const bool begins = (static_cast<unsigned char>(text[i]) & 0xC0U) != 0x80U;
        if (begins && letters-- == 0) {
            return std::string(text.substr(0, i)) + "\u2026";
        }
    }
    return std::string(text);
}

/// Texts for the player are long.
std::string in_one_line(std::string_view text) {
    text = core::trim(text);
    return shortened(text.substr(0, text.find_first_of("\r\n")), 80);
}

/// Draws in units of its size, so 0.5 is the middle.
class Pen {
public:
    Pen(ImDrawList& list, ImVec2 corner, float size) : list_(list), corner_(corner), size_(size) {}

    void box(float left, float top, float right, float bottom, ImU32 colour,
             float round = 0) const {
        list_.AddRectFilled(at(left, top), at(right, bottom), colour, round * size_);
    }
    void disc(float x, float y, float radius, ImU32 colour) const {
        list_.AddCircleFilled(at(x, y), radius * size_, colour);
    }
    void ring(float x, float y, float radius, ImU32 colour) const {
        list_.AddCircle(at(x, y), radius * size_, colour, 0, width());
    }
    void line(float x1, float y1, float x2, float y2, ImU32 colour) const {
        list_.AddLine(at(x1, y1), at(x2, y2), colour, width());
    }
    void triangle(ImVec2 a, ImVec2 b, ImVec2 c, ImU32 colour) const {
        list_.AddTriangleFilled(at(a.x, a.y), at(b.x, b.y), at(c.x, c.y), colour);
    }
    void diamond(float x, float y, float width, float height, ImU32 colour) const {
        list_.AddQuadFilled(at(x - width, y), at(x, y - height), at(x + width, y),
                            at(x, y + height), colour);
    }

private:
    ImVec2 at(float x, float y) const { return {corner_.x + x * size_, corner_.y + y * size_}; }
    float width() const { return std::max(size_ / 14, 1.0F); }

    ImDrawList& list_;
    ImVec2 corner_;
    float size_;
};

constexpr ImU32 paper = IM_COL32(225, 220, 205, 255);
constexpr ImU32 ink = IM_COL32(70, 70, 70, 255);
constexpr ImU32 wood = IM_COL32(168, 120, 72, 255);
constexpr ImU32 sand = IM_COL32(216, 178, 98, 255);
constexpr ImU32 red = IM_COL32(200, 84, 74, 255);
constexpr ImU32 green = IM_COL32(104, 168, 96, 255);
constexpr ImU32 dark_green = IM_COL32(60, 112, 62, 255);
constexpr ImU32 blue = IM_COL32(88, 144, 208, 255);
constexpr ImU32 light = IM_COL32(200, 224, 246, 255);
constexpr ImU32 yellow = IM_COL32(244, 206, 70, 255);
constexpr ImU32 orange = IM_COL32(226, 150, 84, 255);
constexpr ImU32 violet = IM_COL32(168, 132, 208, 255);

}  // namespace

std::string_view key_of(Kind kind) {
    constexpr std::array<std::string_view, 15> keys{
        "tome",        "area",         "map",       "tile_set", "tile",
        "entry_point", "theme",        "encounter", "creature", "item",
        "trigger",     "conversation", "topic",     "factoid",  "journal"};
    return keys.at(static_cast<std::size_t>(kind));
}

std::string label_of(const Object& object) {
    std::string label;
    object.visit([&]<class T>(const T& part) {
        if constexpr (std::is_same_v<T, core::Trigger>) {
            label = std::format("{} {}", core::event_name(part.type), part.name);
        } else if constexpr (std::is_same_v<T, core::EntryPoint>) {
            label = std::format("{} ({},{})", part.name, part.map_x, part.map_y);
        } else if constexpr (std::is_same_v<T, core::Topic>) {
            label = part.say;
        } else if constexpr (std::is_same_v<T, core::Factoid> || std::is_same_v<T, core::Journal>) {
            label = part.text;
        } else {
            label = part.name;
        }
    });
    return in_one_line(label);
}

std::string short_label_of(const Gui& gui, const Object& object) {
    const std::string label = label_of(object);
    return label.empty() ? gui.text("tree.nameless") : shortened(label, 24);
}

std::vector<std::size_t> order_of(const Object& owner, Kind kind, bool by_name) {
    std::vector<std::string> names;
    by_name = by_name && kind != Kind::Tile;  // or Tile10 is after Tile1
    with_list(owner, kind, [&](const auto& list) {
        for (const auto& part : list) {
            names.push_back(by_name ? core::to_lower(label_of(Object(part))) : std::string());
        }
    });
    std::vector<std::size_t> order(names.size());
    std::iota(order.begin(), order.end(), std::size_t{0});
    std::ranges::stable_sort(order, {}, [&](std::size_t place) { return names[place]; });
    return order;
}

Icon icon_of(Kind kind) {
    switch (kind) {
        case Kind::Tome: return Icon::Tome;
        case Kind::Area: return Icon::Area;
        case Kind::Map: return Icon::Map;
        case Kind::TileSet: return Icon::TileSet;
        case Kind::Tile: return Icon::Tile;
        case Kind::EntryPoint: return Icon::EntryPoint;
        case Kind::Theme: return Icon::Theme;
        case Kind::Encounter: return Icon::Encounter;
        case Kind::Creature: return Icon::Creature;
        case Kind::Item: return Icon::Item;
        case Kind::Trigger: return Icon::Trigger;
        case Kind::Conversation:
        case Kind::Topic: return Icon::Conversation;
        case Kind::Factoid:
        case Kind::Journal: return Icon::Page;
    }
    return Icon::Folder;
}

void draw_icon(ImDrawList& list, Icon icon, ImVec2 corner, float size) {
    const Pen pen(list, corner, size);
    switch (icon) {
        case Icon::Folder:
            pen.box(0.05F, 0.18F, 0.45F, 0.4F, sand, 0.06F);
            pen.box(0.05F, 0.3F, 0.95F, 0.85F, sand, 0.06F);
            break;
        case Icon::Tome:
            pen.box(0.12F, 0.08F, 0.88F, 0.92F, red, 0.06F);
            pen.box(0.22F, 0.76F, 0.88F, 0.86F, paper);
            pen.box(0.34F, 0.24F, 0.74F, 0.36F, yellow);
            break;
        case Icon::Area:
            pen.disc(0.5F, 0.5F, 0.42F, blue);
            pen.line(0.08F, 0.5F, 0.92F, 0.5F, light);
            pen.line(0.5F, 0.08F, 0.5F, 0.92F, light);
            pen.ring(0.5F, 0.5F, 0.22F, light);
            break;
        case Icon::Map:
            pen.box(0.06F, 0.14F, 0.94F, 0.86F, green);
            pen.line(0.35F, 0.14F, 0.35F, 0.86F, dark_green);
            pen.line(0.65F, 0.14F, 0.65F, 0.86F, dark_green);
            pen.line(0.06F, 0.5F, 0.94F, 0.5F, dark_green);
            break;
        case Icon::TileSet:
            pen.diamond(0.5F, 0.66F, 0.46F, 0.26F, dark_green);
            pen.diamond(0.5F, 0.36F, 0.46F, 0.26F, green);
            break;
        case Icon::Tile: pen.diamond(0.5F, 0.5F, 0.46F, 0.3F, green); break;
        case Icon::EntryPoint:
            pen.box(0.2F, 0.06F, 0.8F, 0.94F, wood, 0.1F);
            pen.disc(0.65F, 0.52F, 0.08F, yellow);
            break;
        case Icon::Theme:
            pen.box(0.12F, 0.08F, 0.88F, 0.92F, violet, 0.06F);
            pen.box(0.22F, 0.76F, 0.88F, 0.86F, paper);
            break;
        case Icon::Encounter:
            pen.box(0.18F, 0.06F, 0.28F, 0.94F, wood);
            pen.triangle({0.28F, 0.08F}, {0.92F, 0.32F}, {0.28F, 0.56F}, red);
            break;
        case Icon::Creature:
            pen.disc(0.5F, 0.28F, 0.2F, orange);
            pen.box(0.18F, 0.54F, 0.82F, 0.94F, orange, 0.2F);
            break;
        case Icon::Item:
            pen.box(0.06F, 0.22F, 0.94F, 0.84F, wood, 0.08F);
            pen.line(0.06F, 0.46F, 0.94F, 0.46F, ink);
            pen.box(0.42F, 0.38F, 0.58F, 0.58F, yellow);
            break;
        case Icon::Trigger:
            pen.triangle({0.62F, 0.04F}, {0.18F, 0.58F}, {0.56F, 0.58F}, yellow);
            pen.triangle({0.44F, 0.42F}, {0.82F, 0.42F}, {0.36F, 0.96F}, yellow);
            break;
        case Icon::Conversation:
            pen.box(0.06F, 0.12F, 0.94F, 0.68F, light, 0.14F);
            pen.triangle({0.24F, 0.64F}, {0.5F, 0.64F}, {0.24F, 0.92F}, light);
            break;
        case Icon::Page:
            pen.box(0.16F, 0.06F, 0.84F, 0.94F, paper);
            pen.line(0.28F, 0.3F, 0.72F, 0.3F, ink);
            pen.line(0.28F, 0.5F, 0.72F, 0.5F, ink);
            pen.line(0.28F, 0.7F, 0.6F, 0.7F, ink);
            break;
    }
}

bool tree_line(const char* id, Icon icon, const std::string& label, ImGuiTreeNodeFlags flags) {
    const float height = ImGui::GetTextLineHeight();
    // Room for the picture.
    const auto spaces = static_cast<std::size_t>(height * 1.2F / ImGui::CalcTextSize(" ").x) + 1;
    const std::string text = std::string(spaces, ' ') + label;
    const bool is_open =
        ImGui::TreeNodeEx(id, flags | ImGuiTreeNodeFlags_SpanAvailWidth, "%s", text.c_str());
    const ImVec2 corner = ImGui::GetItemRectMin();
    draw_icon(*ImGui::GetWindowDrawList(), icon,
              {corner.x + ImGui::GetTreeNodeToLabelSpacing(), corner.y}, height);
    return is_open;
}

}  // namespace ors::creator
