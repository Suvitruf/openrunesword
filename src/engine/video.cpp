#include "engine/video.h"

#include <algorithm>
#include <cmath>
#include <optional>
#include <string>
#include <utility>

#include "core/log.h"
#include "engine/storage.h"

namespace ors::engine {
namespace {

/// The camera of a phone is on one side, but the picture stays in the middle. In pixels.
int side_margin(SDL_Window* window, SDL_Point size) {
    SDL_Rect safe{};
    const bool is_hidden = (SDL_GetWindowFlags(window) & SDL_WINDOW_HIDDEN) != 0;
    if (is_hidden || !SDL_GetWindowSafeArea(window, &safe)) {
        return 0;
    }
    const float density = SDL_GetWindowPixelDensity(window);
    const auto left = static_cast<int>(static_cast<float>(safe.x) * density);
    const auto right = size.x - static_cast<int>(static_cast<float>(safe.x + safe.w) * density);
    return std::clamp(std::max(left, right), 0, size.x / 8);
}

/// One and a half of the logical screen, or less if the display is small.
SDL_Point default_window_size(SDL_Point screen) {
    constexpr float preferred_scale = 1.5F;
    constexpr float used_part = 0.9F;  // leaves room for the title bar and the desktop

    const auto width = static_cast<float>(screen.x);
    const auto height = static_cast<float>(screen.y);
    float scale = preferred_scale;
    SDL_Rect display;
    if (SDL_GetDisplayUsableBounds(SDL_GetPrimaryDisplay(), &display)) {
        scale = std::min({scale, used_part * static_cast<float>(display.w) / width,
                          used_part * static_cast<float>(display.h) / height});
    }
    return {static_cast<int>(width * scale), static_cast<int>(height * scale)};
}

}  // namespace

void set_icon([[maybe_unused]] SDL_Window* window, [[maybe_unused]] const std::string& asset) {
#if !defined(SDL_PLATFORM_WINDOWS) && !defined(SDL_PLATFORM_EMSCRIPTEN)
    const auto png = asset.empty() ? std::nullopt : read_asset(asset);
    if (!png) {
        return;
    }
    SdlPtr<SDL_Surface> picture(SDL_LoadPNG_IO(SDL_IOFromConstMem(png->data(), png->size()), true));
    if (!picture || !SDL_SetWindowIcon(window, picture.get())) {
        core::log_debug("No icon: {}", SDL_GetError());
    }
#endif
}

std::optional<Video> Video::create(const VideoOptions& options) {
    const bool has_size = options.window_size.x > 0 && options.window_size.y > 0;
    const SDL_Point size =
        has_size ? options.window_size : default_window_size(options.screen_size);

    // FILL_DOCUMENT matters only in the browser: the canvas follows the size of the page.
    SDL_WindowFlags flags =
        SDL_WINDOW_RESIZABLE | SDL_WINDOW_HIGH_PIXEL_DENSITY | SDL_WINDOW_FILL_DOCUMENT;
    if (options.hidden) {
        flags |= SDL_WINDOW_HIDDEN;
    }

    SdlPtr<SDL_Window> window(SDL_CreateWindow(options.title.c_str(), size.x, size.y, flags));
    if (!window) {
        return std::nullopt;
    }
    set_icon(window.get(), options.icon);
    SdlPtr<SDL_Renderer> renderer(SDL_CreateRenderer(window.get(), nullptr));
    if (!renderer) {
        return std::nullopt;
    }
    if (!options.hidden && !SDL_SetRenderVSync(renderer.get(), 1)) {
        core::log_warning("No vertical sync: {}", SDL_GetError());
    }
    return Video(std::move(window), std::move(renderer), options.screen_size);
}

Video::Video(SdlPtr<SDL_Window> window, SdlPtr<SDL_Renderer> renderer, SDL_Point screen_size)
    : window_(std::move(window)), renderer_(std::move(renderer)), view_(screen_size) {
    prepare_screen();
}

void Video::set_full_screen(bool on) {
    const bool is_on = (SDL_GetWindowFlags(window()) & SDL_WINDOW_FULLSCREEN) != 0;
    if (on != is_on && !SDL_SetWindowFullscreen(window(), on)) {
        core::log_warning("Cannot change the size of the screen: {}", SDL_GetError());
    }
}

void Video::show_cursor(bool on) {
    if (on != SDL_CursorVisible()) {
        on ? SDL_ShowCursor() : SDL_HideCursor();
    }
}

void Video::to_screen(SDL_Event& event) const {
    const auto convert = [this](float& x, float& y) {
        const float density = SDL_GetWindowPixelDensity(window());
        const SDL_FPoint place = view_.to_screen({x * density, y * density});
        x = place.x;
        y = place.y;
    };
    switch (event.type) {
        case SDL_EVENT_MOUSE_MOTION: convert(event.motion.x, event.motion.y); break;
        case SDL_EVENT_MOUSE_BUTTON_DOWN:
        case SDL_EVENT_MOUSE_BUTTON_UP: convert(event.button.x, event.button.y); break;
        case SDL_EVENT_MOUSE_WHEEL: convert(event.wheel.mouse_x, event.wheel.mouse_y); break;
        default: break;
    }
}

float Video::points_per_unit() const {
    const float pixels_per_point = SDL_GetWindowDisplayScale(window());
    return view_.scale() / (pixels_per_point > 0 ? pixels_per_point : 1);
}

void Video::prepare_screen() {
    // The software renderer would tell the size of its target, and that is still the texture after
    // a blind frame.
    SDL_Point size{};
    SDL_GetWindowSizeInPixels(window(), &size.x, &size.y);
    view_.set_window(size, side_margin(window(), size));

    // Whole units. The sides of a window that has almost the shape of the screen stay black.
    const float hair = view_.is_close() ? 0 : 0.9F;
    const SDL_FRect visible = view_.visible();
    drawn_.x = static_cast<int>(std::floor(visible.x + hair));
    drawn_.y = static_cast<int>(std::floor(visible.y + hair));
    drawn_.w = static_cast<int>(std::ceil(visible.x + visible.w - hair)) - drawn_.x;
    drawn_.h = static_cast<int>(std::ceil(visible.y + visible.h - hair)) - drawn_.y;

    // A window that is a hair larger than the screen does not need a texture of twice the size.
    constexpr int sharpest = 4;  // enough for a display of 4K
    const float scale = std::max(view_.scale(), view_.wanted_scale());
    const auto largest = static_cast<int>(SDL_GetNumberProperty(
        SDL_GetRendererProperties(renderer()), SDL_PROP_RENDERER_MAX_TEXTURE_SIZE_NUMBER, 4096));
    const int most = std::max(std::min(sharpest, largest / std::max(drawn_.w, drawn_.h)), 1);
    pixels_per_unit_ = std::clamp(static_cast<int>(std::ceil(scale - 0.02F)), 1, most);

    const int width = drawn_.w * pixels_per_unit_;
    const int height = drawn_.h * pixels_per_unit_;
    // While the view glides, every frame needs another size.
    if (screen_ && screen_->w >= width && screen_->h >= height && screen_->w <= width * 2) {
        return;
    }
    screen_.reset(SDL_CreateTexture(renderer(), SDL_PIXELFORMAT_XRGB8888, SDL_TEXTUREACCESS_TARGET,
                                    width, height));
    if (!screen_) {
        core::log_error("Cannot make a screen of {} x {}: {}", width, height, SDL_GetError());
        return;
    }
    SDL_SetTextureBlendMode(screen_.get(), SDL_BLENDMODE_NONE);
    SDL_SetTextureScaleMode(screen_.get(), SDL_SCALEMODE_LINEAR);
}

Canvas Video::begin_frame(bool blind) {
    prepare_screen();
    SDL_SetRenderTarget(renderer(), screen_.get());
    const auto scale = static_cast<float>(pixels_per_unit_);
    SDL_SetRenderScale(renderer(), scale, scale);
    if (!blind) {
        SDL_SetRenderDrawColor(renderer(), 0, 0, 0, SDL_ALPHA_OPAQUE);
        SDL_RenderClear(renderer());
    }
    SDL_FRect area{};
    SDL_RectToFRect(&drawn_, &area);
    return {renderer(), pixels_per_unit_, area, blind};
}

void Video::end_frame() {
    SDL_SetRenderTarget(renderer(), nullptr);
    SDL_SetRenderDrawColor(renderer(), 0, 0, 0, SDL_ALPHA_OPAQUE);
    SDL_RenderClear(renderer());
    SDL_FRect area{};
    SDL_RectToFRect(&drawn_, &area);
    const auto pixels = static_cast<float>(pixels_per_unit_);
    const SDL_FRect source{0, 0, area.w * pixels, area.h * pixels};
    const SDL_FPoint corner = view_.to_window({area.x, area.y});
    const SDL_FRect target{corner.x, corner.y, area.w * view_.scale(), area.h * view_.scale()};
    SDL_RenderTexture(renderer(), screen_.get(), &source, &target);
    SDL_RenderPresent(renderer());
}

void Video::set_text_field(const std::optional<SDL_FRect>& field, bool is_clicked) {
    if (has_text_field_ && (!field || is_clicked)) {
        SDL_StopTextInput(window());
        has_text_field_ = false;
    }
    // Android moves the window so that its keyboard does not cover the field, and it wants to know
    // the place beforehand.
    if (field && !has_text_field_ && view_.has_arrived()) {
        const float density = SDL_GetWindowPixelDensity(window());
        const SDL_FPoint corner = view_.to_window({field->x, field->y});
        const float scale = view_.scale() / density;
        const SDL_Rect place{
            static_cast<int>(corner.x / density), static_cast<int>(corner.y / density),
            static_cast<int>(field->w * scale), static_cast<int>(field->h * scale)};
        SDL_SetTextInputArea(window(), &place, 0);
        SDL_StartTextInput(window());
        has_text_field_ = true;
    }
}

SdlPtr<SDL_Surface> Video::read_frame() const {
    const SDL_Rect area{0, 0, drawn_.w * pixels_per_unit_, drawn_.h * pixels_per_unit_};
    return SdlPtr<SDL_Surface>(SDL_RenderReadPixels(renderer(), &area));
}

}  // namespace ors::engine
