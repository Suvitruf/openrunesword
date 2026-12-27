#include "engine/video.h"

#include <doctest/doctest.h>

#include <string>

using namespace ors::engine;

namespace {

constexpr SDL_Point screen{800, 600};

bool is_near(SDL_FPoint a, SDL_FPoint b) {
    return SDL_fabsf(a.x - b.x) < 0.01F && SDL_fabsf(a.y - b.y) < 0.01F;
}

}  // namespace

TEST_CASE("The logical screen keeps its proportions in any window") {
    View view(screen);
    for (const SDL_Point size : {SDL_Point{1600, 900}, {500, 900}, {1024, 768}, {320, 200}}) {
        CAPTURE(size.x);
        view.set_window(size);
        const SDL_FRect visible = view.visible();
        const auto width = static_cast<float>(size.x);
        const auto height = static_cast<float>(size.y);
        // As large as the window allows and in the middle
        CHECK(visible.w * view.scale() == doctest::Approx(width));
        CHECK(visible.h * view.scale() == doctest::Approx(height));
        CHECK(SDL_min(visible.w - 800, visible.h - 600) == doctest::Approx(0).epsilon(0.01));
        CHECK(visible.x <= 0.001F);
        CHECK(visible.y <= 0.001F);
        CHECK(is_near(view.to_screen({width / 2, height / 2}), {400, 300}));
        CHECK(is_near(view.to_window({400, 300}), {width / 2, height / 2}));
        CHECK(is_near(view.to_screen(view.to_window({123, 456})), {123, 456}));
    }
}

TEST_CASE("A part of the logical screen comes closer") {
    View view(screen);
    view.set_window({2400, 1080});
    CHECK(view.whole().x == doctest::Approx(-266.67).epsilon(0.001));
    CHECK(view.whole().w == doctest::Approx(1333.33).epsilon(0.001));
    CHECK_FALSE(view.is_close());

    const SDL_FRect window{174, 150, 452, 150};
    view.look_at(window, 100);
    CHECK_FALSE(view.is_close());
    for (int i = 0; i < 60; ++i) {
        view.glide(1.0 / 60);
    }
    CHECK(view.is_close());
    CHECK(view.scale() == doctest::Approx(2400 / 452.0));
    CHECK(is_near(view.to_window({174, 225}), {0, 540}));

    view.look_at(window, 3);
    view.glide(1);
    CHECK(view.scale() == doctest::Approx(3));

    // It never shows more than there is.
    view.look_at({0, 0, 100, 100}, 3.6F);
    view.glide(1);
    CHECK(view.visible().y == doctest::Approx(0));
    CHECK(view.visible().x == doctest::Approx(view.whole().x));

    view.look_at_all();
    view.glide(1);
    CHECK_FALSE(view.is_close());
    CHECK(is_near(view.to_screen({1200, 540}), {400, 300}));
}

TEST_CASE("The camera of a phone covers nothing") {
    View view(screen);
    view.set_window({2400, 1080}, 90);
    CHECK(view.window().x == doctest::Approx(2220));
    // The picture stays in the middle and is not smaller than before.
    CHECK(view.scale() == doctest::Approx(1.8));
    CHECK(is_near(view.to_window({400, 300}), {1200, 540}));
    CHECK(is_near(view.to_window({view.whole().x, 0}), {90, 0}));
    CHECK(is_near(view.to_screen(view.to_window({123, 456})), {123, 456}));

    view.look_at({174, 150, 452, 150}, 100);
    view.glide(1);
    CHECK(is_near(view.to_window({174, 225}), {90, 540}));
    CHECK(is_near(view.to_window({626, 225}), {2310, 540}));

    view.look_at_all();
    view.glide(1);
    const SDL_FPoint touched = view.to_screen({800, 500});
    view.pinch({800, 500}, {900, 550}, 2);
    CHECK(is_near(view.to_window(touched), {900, 550}));
}

TEST_CASE("Two fingers move what they touch") {
    View view(screen);
    view.set_window({1600, 1200});
    const SDL_FPoint touched = view.to_screen({800, 500});
    view.pinch({800, 500}, {900, 550}, 2);
    CHECK(view.scale() == doctest::Approx(4));
    CHECK(is_near(view.to_window(touched), {900, 550}));
    // Not beyond the edge of the screen, and not smaller than the window
    view.pinch({0, 0}, {5000, 5000}, 1);
    CHECK(view.visible().x == doctest::Approx(0));
    CHECK(view.visible().y == doctest::Approx(0));
    view.pinch({0, 0}, {0, 0}, 0.01F);
    CHECK_FALSE(view.is_close());
    // Another window begins from the beginning
    view.pinch({0, 0}, {0, 0}, 3);
    view.set_window({1200, 900});
    CHECK_FALSE(view.is_close());
}

TEST_CASE("The texture of the screen fits the window") {
    REQUIRE(SDL_Init(SDL_INIT_VIDEO));
    {
        auto video = Video::create(
            {.title = "test", .screen_size = screen, .window_size = screen, .hidden = true});
        REQUIRE_MESSAGE(video, std::string(SDL_GetError()));
        for (const SDL_Point size :
             {SDL_Point{800, 600}, {1600, 900}, {500, 900}, {1024, 768}, {320, 200}}) {
            REQUIRE(SDL_SetWindowSize(video->window(), size.x, size.y));
            REQUIRE(SDL_SyncWindow(video->window()));
            SDL_PumpEvents();
            Canvas canvas = video->begin_frame();
            const View& view = video->view();
            const SDL_FRect visible = view.visible();
            canvas.fill({visible.x - 1, visible.y - 1, visible.w + 2, visible.h + 2},
                        {10, 20, 30, 255});
            canvas.fill({0, 0, 1, 1}, {250, 0, 0, 255});
            const SdlPtr<SDL_Surface> frame = video->read_frame();
            video->end_frame();
            REQUIRE(frame);
            // The free room is in it too, in whole units
            const auto pixels = static_cast<float>(canvas.pixels_per_unit());
            CHECK(SDL_fabsf(static_cast<float>(frame->w) - visible.w * pixels) <= 2 * pixels);
            CHECK(SDL_fabsf(static_cast<float>(frame->h) - visible.h * pixels) <= 2 * pixels);
            CHECK((pixels >= view.scale() * 0.97F || canvas.pixels_per_unit() == 4));

            Uint8 red = 0;
            Uint8 green = 0;
            Uint8 blue = 0;
            const int left = static_cast<int>(SDL_floorf(visible.x + 0.9F));
            const int top = static_cast<int>(SDL_floorf(visible.y + 0.9F));
            REQUIRE(SDL_ReadSurfacePixel(frame.get(), -left * canvas.pixels_per_unit(),
                                         -top * canvas.pixels_per_unit(), &red, &green, &blue,
                                         nullptr));
            CHECK(red == 250);
            REQUIRE(SDL_ReadSurfacePixel(frame.get(), frame->w - 1, frame->h - 1, &red, &green,
                                         &blue, nullptr));
            CHECK(blue == 30);
        }
    }
    SDL_Quit();
}

TEST_CASE("A picture of a part does not depend on what is on the screen") {
    REQUIRE(SDL_Init(SDL_INIT_VIDEO));
    {
        auto video = Video::create(
            {.title = "test", .screen_size = screen, .window_size = screen, .hidden = true});
        REQUIRE(video);
        video->view().pinch({0, 0}, {0, 0}, 3);  // only the left top corner is visible
        const Canvas canvas = video->begin_frame();
        const Picture picture = picture_of(canvas, {600, 500, 100, 50}, [](Canvas& own) {
            own.fill({600, 500, 100, 50}, {0, 0, 200, 255});
            own.fill({699, 549, 1, 1}, {0, 200, 0, 255});
        });
        const int pixels = canvas.pixels_per_unit();
        REQUIRE(picture.width() == 100 * pixels);
        REQUIRE(picture.height() == 50 * pixels);
        CHECK(picture.at(0, 0).b == 200);
        CHECK(picture.at(picture.width() - 1, picture.height() - 1).g == 200);
    }
    SDL_Quit();
}
