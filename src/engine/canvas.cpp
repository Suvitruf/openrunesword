#include "engine/canvas.h"

#include <cmath>
#include <optional>

#include "core/log.h"

namespace ors::engine {

namespace {

/// The software renderer packs static textures. SDL 3.4 loses the pixels of a packed texture when
/// it is drawn larger and an edge cuts it, see SDL_BlitSurfaceClippedScaled.
SDL_TextureAccess access_for(SDL_Renderer* renderer) {
    const char* const name = SDL_GetRendererName(renderer);
    const bool is_software = name != nullptr && SDL_strcmp(name, SDL_SOFTWARE_RENDERER) == 0;
    return is_software ? SDL_TEXTUREACCESS_STREAMING : SDL_TEXTUREACCESS_STATIC;
}

bool fill_with(SDL_Texture* texture, const Picture& picture) {
    return SDL_UpdateTexture(texture, nullptr, picture.pixels().data(),
                             picture.width() * static_cast<int>(sizeof(SDL_Color)));
}

}  // namespace

Texture::Texture(SDL_Renderer* renderer, const Picture& picture, SDL_ScaleMode scale_mode) {
    if (picture.empty()) {
        return;
    }
    texture_.reset(SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGBA32, access_for(renderer),
                                     picture.width(), picture.height()));
    if (!texture_ || !fill_with(texture_.get(), picture) ||
        !SDL_SetTextureBlendMode(texture_.get(), SDL_BLENDMODE_BLEND) ||
        !SDL_SetTextureScaleMode(texture_.get(), scale_mode)) {
        core::log_error("Cannot make a texture of {} x {}: {}", picture.width(), picture.height(),
                        SDL_GetError());
        texture_.reset();
        return;
    }
    width_ = static_cast<float>(picture.width());
    height_ = static_cast<float>(picture.height());
}

void Texture::change(const Picture& picture) {
    SDL_assert(static_cast<int>(width_) == picture.width() &&
               static_cast<int>(height_) == picture.height());
    fill_with(texture_.get(), picture);
}

void Canvas::draw(const Texture& texture, float x, float y) {
    draw(texture, {0, 0, texture.width(), texture.height()}, x, y);
}

void Canvas::draw(const Texture& texture, const SDL_FRect& source, const SDL_FRect& target,
                  SDL_FlipMode flip) {
    if (!texture || blind_) {
        return;
    }
    const SDL_FRect place = from_corner(target);
    if (flip == SDL_FLIP_NONE) {
        SDL_RenderTexture(renderer_, texture.get(), &source, &place);
    } else {
        SDL_RenderTextureRotated(renderer_, texture.get(), &source, &place, 0, nullptr, flip);
    }
}

void Canvas::draw_letter(SDL_Texture* texture, const SDL_FRect& source, const SDL_FRect& target) {
    const SDL_FRect place = from_corner(target);
    SDL_RenderTexture(renderer_, texture, &source, &place);
}

void Canvas::fill(const SDL_FRect& area, SDL_Color colour) {
    if (blind_) {
        return;
    }
    SDL_SetRenderDrawBlendMode(renderer_, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(renderer_, colour.r, colour.g, colour.b, colour.a);
    const SDL_FRect place = from_corner(area);
    SDL_RenderFillRect(renderer_, &place);
}

void Canvas::frame(const SDL_FRect& area, SDL_Color colour) {
    fill({area.x, area.y, area.w, 1}, colour);
    fill({area.x, area.y + area.h - 1, area.w, 1}, colour);
    fill({area.x, area.y + 1, 1, area.h - 2}, colour);
    fill({area.x + area.w - 1, area.y + 1, 1, area.h - 2}, colour);
}

Picture picture_of(const Canvas& canvas, const SDL_FRect& area,
                   const std::function<void(Canvas&)>& draw) {
    SDL_Renderer* const renderer = canvas.renderer();
    const int pixels = canvas.pixels_per_unit();
    const SdlPtr<SDL_Texture> sheet(
        SDL_CreateTexture(renderer, SDL_PIXELFORMAT_XRGB8888, SDL_TEXTUREACCESS_TARGET,
                          static_cast<int>(area.w) * pixels, static_cast<int>(area.h) * pixels));
    SDL_Texture* const screen = SDL_GetRenderTarget(renderer);
    if (!sheet || !SDL_SetRenderTarget(renderer, sheet.get())) {
        core::log_error("Cannot draw a picture: {}", SDL_GetError());
        return {};
    }
    const auto scale = static_cast<float>(pixels);  // every target has its own
    SDL_SetRenderScale(renderer, scale, scale);
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, SDL_ALPHA_OPAQUE);
    SDL_RenderClear(renderer);
    Canvas own(renderer, pixels, {std::floor(area.x), std::floor(area.y), area.w, area.h});
    draw(own);
    const SdlPtr<SDL_Surface> surface(SDL_RenderReadPixels(renderer, nullptr));
    SDL_SetRenderTarget(renderer, screen);

    auto picture = to_picture(surface.get());
    if (!picture) {
        core::log_error("Cannot read a picture: {}", SDL_GetError());
    }
    return picture.value_or(Picture{});
}

Canvas::Clip::Clip(SDL_Renderer* renderer, const SDL_FRect& area) : renderer_(renderer) {
    SDL_Rect wanted{static_cast<int>(area.x), static_cast<int>(area.y), static_cast<int>(area.w),
                    static_cast<int>(area.h)};
    had_previous_ = SDL_RenderClipEnabled(renderer_);
    if (had_previous_) {
        SDL_GetRenderClipRect(renderer_, &previous_);
        SDL_Rect common{};
        SDL_GetRectIntersection(&wanted, &previous_, &common);
        wanted = common;
    }
    SDL_SetRenderClipRect(renderer_, &wanted);
}

Canvas::Clip::~Clip() { SDL_SetRenderClipRect(renderer_, had_previous_ ? &previous_ : nullptr); }

}  // namespace ors::engine
