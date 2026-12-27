// The window and the logical screen inside it.
#pragma once

#include <optional>
#include <string>

#include "engine/canvas.h"
#include "engine/sdl_ptr.h"
#include "engine/view.h"

namespace ors::engine {

struct VideoOptions {
    std::string title;
    SDL_Point screen_size{};  // logical: everything is drawn in its coordinates
    SDL_Point window_size{};  // zero: chosen to fit the display
    std::string icon{};       // see set_icon()
    bool hidden = false;      // for tests
};

/// From an asset, PNG. A window can do without it. On Windows and in browsers it does nothing: the
/// program and the page have icons of their own.
void set_icon(SDL_Window* window, const std::string& asset);

/// What the view shows is drawn into a texture where a unit of the logical screen has a whole
/// number of pixels, and then the texture is fitted into the window. So pictures keep even pixels
/// in a window of any size, and letters are as sharp as the window allows.
class Video {
public:
    /// On failure returns nothing, SDL_GetError() has the reason.
    static std::optional<Video> create(const VideoOptions& options);

    SDL_Window* window() const { return window_.get(); }
    SDL_Renderer* renderer() const { return renderer_.get(); }

    /// The whole display or a window. A page of a browser may do it a little later.
    void set_full_screen(bool on);

    View& view() { return view_; }
    const View& view() const { return view_; }

    /// The one that the system draws.
    void show_cursor(bool on);

    /// The place of the mouse gets coordinates of the logical screen.
    void to_screen(SDL_Event& event) const;

    /// How large a unit of the logical screen looks. A point is what systems call so: about a
    /// sixth of a millimetre on a phone and a quarter on a desk.
    float points_per_unit() const;

    /// Clears the logical screen. Everything is drawn between these two calls. A blind frame does
    /// not appear on the screen and needs no end.
    Canvas begin_frame(bool blind = false);
    void end_frame();

    /// Letters arrive only while a field for them is open. The place is in logical coordinates.
    /// A click on it brings back a keyboard of the system that the player has closed.
    void set_text_field(const std::optional<SDL_FRect>& field, bool is_clicked);

    /// The frame that is being drawn, null on failure.
    SdlPtr<SDL_Surface> read_frame() const;

private:
    Video(SdlPtr<SDL_Window> window, SdlPtr<SDL_Renderer> renderer, SDL_Point screen_size);
    void prepare_screen();

    SdlPtr<SDL_Window> window_;  // declared first, so it outlives the renderer
    SdlPtr<SDL_Renderer> renderer_;
    SdlPtr<SDL_Texture> screen_;
    View view_;
    SDL_Rect drawn_{};         // the part of the logical screen that is in the texture
    int pixels_per_unit_ = 1;  // of the texture
    bool has_text_field_ = false;
};

}  // namespace ors::engine
