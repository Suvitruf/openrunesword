// Everything a window needs to draw itself and to react to the player.
//
// A window is one function that is called every frame. It draws, and at the same place it asks
// what has been pressed:
//
//     ui.picture("DialogShow", x, y);
//     if (ui.button(x + 350, y + 116, "button.done")) {
//         close();
//     }
#pragma once

#include <algorithm>
#include <functional>
#include <initializer_list>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

#include "app/graphics/fonts.h"
#include "app/graphics/pictures.h"
#include "app/sounds.h"
#include "app/texts.h"
#include "app/ui/input.h"
#include "engine/canvas.h"

namespace ors::app {

constexpr bool contains(const SDL_FRect& area, SDL_FPoint point) {
    return point.x >= area.x && point.y >= area.y && point.x < area.x + area.w &&
           point.y < area.y + area.h;
}

class Ui {
public:
    static constexpr float button_width = 90;
    static constexpr float button_height = 18;

    Ui(Pictures& all_pictures, Fonts& all_fonts, const Texts& all_texts, Sounds& all_sounds)
        : pictures(all_pictures), fonts(all_fonts), texts(all_texts), sounds(all_sounds) {}

    Pictures& pictures;
    Fonts& fonts;
    const Texts& texts;
    Sounds& sounds;

    struct Display {
        /// The size of a unit matters for fingers. A point is what systems call so: about a sixth
        /// of a millimetre on a phone and a quarter on a desk.
        float points_per_unit = 1;
        /// The whole screen is too small to read, so windows come closer one by one.
        bool is_small = false;
        /// What can be seen of the logical screen and around it when nothing has come closer.
        SDL_FRect whole{};
    };
    void begin_frame(engine::Canvas& canvas, Input input, double seconds, const Display& display);
    const Display& display() const { return display_; }
    /// Only the window on top sees the input, the others are just drawn.
    void set_active(bool active) { active_ = active; }
    /// A window has opened or closed: a button of the mouse that is still held belongs to
    /// the previous one.
    void forget_press() { press_ = nowhere; }

    engine::Canvas& canvas() { return *canvas_; }
    const engine::Canvas& canvas() const { return *canvas_; }
    /// A part of the screen as the function draws it. Nobody sees that.
    engine::Picture picture_of(const SDL_FRect& area, const std::function<void()>& draw);

    const Input& input() const { return active_ ? input_ : no_input_; }
    /// Not only for the window on top.
    Device device() const { return input_.device; }
    bool by_finger() const { return input_.by_finger(); }
    bool by_gamepad() const { return input_.by_gamepad(); }
    /// Since the previous frame.
    double seconds() const { return seconds_; }
    bool mouse_moved() const { return active_ && mouse_moved_; }

    /// Something lies here. What comes later in this frame does not see the mouse below it.
    void cover(const SDL_FRect& area) { covered_.push_back(area); }
    bool points_at(const SDL_FRect& area) const;
    /// The left button went down here and is still held over the same area.
    bool holds(const SDL_FRect& area) const;
    /// The left button went down and up inside the area. See Target about the name.
    bool clicks(const SDL_FRect& area, std::string_view name = {});
    /// The second click in a row, clicks() is true for it as well.
    bool double_clicks(const SDL_FRect& area, std::string_view name = {});
    /// A finger does the same if it stays in its place for a while.
    bool right_clicks(const SDL_FRect& area);
    /// The mouse or the finger has gone away from where it went down.
    bool has_dragged() const { return active_ && touch_.has_moved; }

    /// How far a finger that went down in the area has slid since then. Such a touch is not a
    /// click any more.
    std::optional<SDL_FPoint> slide(const SDL_FRect& area);
    /// Lines that the wheel has turned over the area, up is positive.
    int wheel(const SDL_FRect& area);
    /// The wheel has something to do where the mouse is. This and the rest that a gamepad asks
    /// for was so in the last frame.
    bool can_scroll() const { return can_scroll_; }
    /// The same, and a finger takes lines of this height with it.
    int scrolled_lines(const SDL_FRect& area, float line_height);

    /// Something that the player can click.
    struct Target {
        SDL_FRect area{};
        /// The phrase or the label of a button, or a word and a number. The cross of a gamepad
        /// goes only to those that have one, and tests look for it.
        std::string name{};
        /// A finger that comes down near it means it, and a gamepad draws a frame around it.
        bool attracts = true;
        /// It is the end of a list: instead of going there a gamepad turns the wheel so far.
        int lines = 0;
    };
    void add_target(Target target);
    /// What was in the last frame, only in the window on top.
    const std::vector<Target>& targets() const { return targets_; }

    /// Something has just appeared here, and the pointer of a gamepad goes to it.
    void call_pointer(const SDL_FRect& area) { pointer_call_ = area; }
    const std::optional<SDL_FRect>& pointer_call() const { return pointer_call_; }

    /// The one that sees the input. A window gets a new number, so a later one has a larger one.
    int window() const { return window_; }
    void set_window(int number) { window_ = number; }
    int new_window() { return ++windows_; }

    /// How many units these points are.
    float units(float points) const { return points / display_.points_per_unit; }

    /// The window lies here. A small display comes closer to the one on top, so that everything
    /// that has been named since `forget_focus` is in view. The first one is the window itself.
    void focus(const SDL_FRect& area);
    void forget_focus();
    const std::optional<SDL_FRect>& focus() const { return focus_; }
    const std::optional<SDL_FRect>& window_area() const { return window_area_; }

    bool key(SDL_Keycode code) const;

    /// A push button of the skin. True when it has been pressed.
    bool button(float x, float y, std::string_view phrase);
    /// The same, but it cannot be pressed now.
    void idle_button(float x, float y, std::string_view phrase);
    /// The same of any size, for fingers. The label is shown as it is.
    bool large_button(const SDL_FRect& area, std::string_view label);
    void draw_large_button(const SDL_FRect& area, std::string_view label, bool is_pressed);

    /// Returns the height of the text.
    float text(TextStyle style, std::string_view string, const SDL_FRect& area,
               engine::Align align = engine::Align::Left);
    float phrase(TextStyle style, std::string_view key, const SDL_FRect& area,
                 engine::Align align = engine::Align::Left);
    float phrase(TextStyle style, std::string_view key,
                 std::initializer_list<l10n::Parameter> parameters, const SDL_FRect& area,
                 engine::Align align = engine::Align::Left);

    float text_height(TextStyle style, std::string_view string, float width) {
        return engine::text_height(fonts.font(style, string), string, width);
    }
    float text_width(TextStyle style, std::string_view string) {
        return engine::text_width(fonts.font(style, string), string);
    }

    /// A text field asks for letters in every frame while it is open. The system needs to know
    /// its place for a list of words or a keyboard on the screen.
    void want_text(const SDL_FRect& field, std::string_view text, bool is_clicked) {
        text_field_ = field;
        typed_text_ = text;
        field_is_clicked_ = is_clicked;
    }
    const std::optional<SDL_FRect>& text_field() const { return text_field_; }
    bool field_is_clicked() const { return field_is_clicked_; }
    /// What is in the field already. At the beginning of a frame it is that of the last one.
    std::string_view typed_text() const { return typed_text_; }

    /// Somebody else types, see ScreenKeyboard. The windows get it in this frame.
    void type(std::string_view letters) { input_.text += letters; }
    void press_key(SDL_Keycode code) { input_.keys.push_back({.code = code}); }

    /// A window of the skin, or a part of it.
    void picture(std::string_view name, float x, float y);
    void picture(std::string_view name, const SDL_FRect& part, float x, float y);
    /// A whole picture in the middle of the area. A large one becomes smaller.
    void fitted_picture(const engine::Texture& picture, const SDL_FRect& area);

private:
    static constexpr SDL_FPoint nowhere{-100000, -100000};

    /// Since the left button or the finger went down
    struct Touch {
        double seconds = 0;
        bool has_moved = false;
        SDL_FPoint slide_start{};
        int lines = 0;          // that the finger has scrolled
        bool is_taken = false;  // it was not a click
    };

    bool sees(const SDL_FRect& area, SDL_FPoint point) const {
        return contains(area, point) &&
               std::none_of(covered_.begin(), covered_.end(),
                            [&](const SDL_FRect& one) { return contains(one, point); });
    }
    void follow_touch();
    SDL_FPoint way_to_target(SDL_FPoint finger) const;
    void draw_button(const SDL_FRect& area, bool is_pressed);

    engine::Canvas* canvas_ = nullptr;
    Input input_;
    Input no_input_;
    bool active_ = true;
    bool mouse_moved_ = false;
    double seconds_ = 0;
    Display display_;
    std::optional<SDL_FRect> focus_;
    std::optional<SDL_FRect> window_area_;

    SDL_FPoint press_ = nowhere;  // where the left button went down
    Touch touch_;
    SDL_FPoint finger_shift_{};        // to what it means
    std::vector<Target> targets_;      // in this frame
    std::vector<Target> old_targets_;  // in the previous one
    std::vector<SDL_FRect> covered_;
    bool can_scroll_ = false;
    std::optional<SDL_FRect> pointer_call_;
    int window_ = 0;
    int windows_ = 0;  // so far
    std::optional<SDL_FRect> text_field_;
    bool field_is_clicked_ = false;
    std::string typed_text_;
};

}  // namespace ors::app
