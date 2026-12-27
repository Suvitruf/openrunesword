// The editor on a real display. The dummy driver has one pixel per window coordinate.
#include <SDL3/SDL.h>
#include <doctest/doctest.h>
#include <imgui.h>

#include "running_editor.h"

TEST_CASE("The editor draws across the whole window, including on Retina") {
    ors::app::Options options;
    options.smoke_test = true;  // draw even the frames that the robot does not save
    ors::tests::RunningEditor editor(options);

    int count = 0;
    SDL_Window** windows = SDL_GetWindows(&count);
    SDL_Window* window = count == 1 ? windows[0] : nullptr;
    SDL_free(windows);
    REQUIRE(window);
    int width = 0;
    int height = 0;
    REQUIRE(SDL_GetWindowSizeInPixels(window, &width, &height));
    float x = 0;
    float y = 0;
    REQUIRE(SDL_GetRenderScale(SDL_GetRenderer(window), &x, &y));
    const ImVec2 size = ImGui::GetIO().DisplaySize;
    CHECK(size.x * x == doctest::Approx(width));
    CHECK(size.y * y == doctest::Approx(height));
}
