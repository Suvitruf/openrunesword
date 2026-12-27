# Header-only: <doctest/doctest.h>, <nlohmann/json.hpp>
add_library(ors_headers INTERFACE)
target_include_directories(ors_headers SYSTEM INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}")

if(ORS_BUILD_APP)
    foreach(file SDL/CMakeLists.txt SDL_image/CMakeLists.txt SDL_mixer/CMakeLists.txt
            SDL_ttf/CMakeLists.txt SDL_ttf/external/freetype/CMakeLists.txt imgui/imgui.cpp)
        if(NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/${file}")
            message(FATAL_ERROR "third_party/${file} is missing. Run two commands:\n"
                "git submodule update --init\n"
                "git -C third_party/SDL_ttf submodule update --init --depth 1 external/freetype")
        endif()
    endforeach()
    set(BUILD_SHARED_LIBS OFF)
    # Nobody debugs these libraries, and the tests run much faster when they are optimized.
    if(MSVC)
        set(CMAKE_C_FLAGS_DEBUG /O2)
    else()
        set(CMAKE_C_FLAGS_DEBUG "-g -O2")
    endif()

    set(SDL_SHARED OFF)
    set(SDL_STATIC ON)
    set(SDL_TEST_LIBRARY OFF)
    set(SDL_DISABLE_INSTALL ON)
    add_subdirectory(SDL EXCLUDE_FROM_ALL SYSTEM)

    # JPG and GIF for the cut scenes of 2.6.x. SDL itself reads BMP and PNG. Their decoders are
    # inside of SDL_image, no other library is needed.
    set(SDLIMAGE_VENDORED ON)
    set(SDLIMAGE_DEPS_SHARED OFF)
    set(SDLIMAGE_INSTALL OFF)
    set(SDLIMAGE_SAMPLES OFF)
    set(SDLIMAGE_TESTS OFF)
    set(SDLIMAGE_BACKEND_STB ON)
    foreach(format ANI AVIF BMP JXL LBM PCX PNG PNM QOI SVG TGA TIF WEBP XCF XPM XV
            GIF_SAVE JPG_SAVE)
        set(SDLIMAGE_${format} OFF)
    endforeach()
    add_subdirectory(SDL_image EXCLUDE_FROM_ALL SYSTEM)

    # Only FreeType. HarfBuzz and colour emoji are not needed for Latin and Cyrillic.
    set(SDLTTF_VENDORED ON)
    set(SDLTTF_HARFBUZZ OFF)
    set(SDLTTF_PLUTOSVG OFF)
    set(SDLTTF_INSTALL OFF)
    set(SDLTTF_SAMPLES OFF)
    add_subdirectory(SDL_ttf EXCLUDE_FROM_ALL SYSTEM)

    # WAV, OGG Vorbis and MP3. Their decoders are inside SDL_mixer, no other library is needed.
    set(SDLMIXER_VENDORED ON)
    set(SDLMIXER_DEPS_SHARED OFF)
    set(SDLMIXER_INSTALL OFF)
    set(SDLMIXER_TESTS OFF)
    set(SDLMIXER_EXAMPLES OFF)
    foreach(format AIFF VOC AU FLAC GME MOD MIDI OPUS VORBIS_VORBISFILE WAVPACK MP3_MPG123)
        set(SDLMIXER_${format} OFF)
    endforeach()
    add_subdirectory(SDL_mixer EXCLUDE_FROM_ALL SYSTEM)

    # Films. All the code is in one header, it wants a source file for its functions. Without
    # <stdio.h> it forgets to include <stddef.h>. A block that a damaged film copies may begin in
    # the last allowed row of a picture, then one row more is read: at most 4097 bytes behind the
    # end of the memory. So there is always some room.
    file(CONFIGURE OUTPUT pl_mpeg.c CONTENT [[
#include <stddef.h>
#include <stdlib.h>
#define PLM_ROOM 8192
#define PLM_MALLOC(size) calloc(1, (size) + PLM_ROOM)
#define PLM_REALLOC(memory, size) realloc(memory, (size) + PLM_ROOM)
#define PLM_FREE(memory) free(memory)
#define PL_MPEG_IMPLEMENTATION
#include <pl_mpeg/pl_mpeg.h>
]])
    add_library(pl_mpeg STATIC "${CMAKE_CURRENT_BINARY_DIR}/pl_mpeg.c")
    target_include_directories(pl_mpeg SYSTEM PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
    target_compile_definitions(pl_mpeg PUBLIC PLM_NO_STDIO)

    # Windows of the editor of tomes. The game does not need it.
    set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_C_FLAGS_DEBUG}")
    add_library(imgui STATIC EXCLUDE_FROM_ALL
        imgui/imgui.cpp
        imgui/imgui_draw.cpp
        imgui/imgui_tables.cpp
        imgui/imgui_widgets.cpp
        imgui/backends/imgui_impl_sdl3.cpp
        imgui/backends/imgui_impl_sdlrenderer3.cpp
        imgui/misc/cpp/imgui_stdlib.cpp)
    target_include_directories(imgui SYSTEM PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/imgui")
    target_compile_definitions(imgui PUBLIC
        IMGUI_DISABLE_OBSOLETE_FUNCTIONS IMGUI_DISABLE_DEMO_WINDOWS IMGUI_DISABLE_DEFAULT_FONT)
    target_link_libraries(imgui PUBLIC SDL3::SDL3)
endif()
