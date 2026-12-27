cmake_minimum_required(VERSION 3.25)

project(OpenRuneSword
    VERSION 0.1.0
    DESCRIPTION "Port of RuneSword II to C++20 and SDL3"
    LANGUAGES C CXX)

option(ORS_BUILD_APP "Build the game. When off, only core, l10n and their tests are built, without SDL" ON)
option(ORS_WARNINGS_AS_ERRORS "Treat warnings in our own code as errors" OFF)
option(ORS_SANITIZE "Check our own code with AddressSanitizer and UndefinedBehaviorSanitizer" OFF)
option(ORS_STANDALONE "The folder with the program can be taken to another computer" OFF)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_SCAN_FOR_MODULES OFF)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/bin")

if(EMSCRIPTEN)
    # The version is pinned. An older one may be active in the shell.
    set(ORS_EMSCRIPTEN_VERSION 7.0.5)
    if(NOT EMSCRIPTEN_VERSION VERSION_EQUAL ORS_EMSCRIPTEN_VERSION)
        message(FATAL_ERROR
            "Emscripten ${ORS_EMSCRIPTEN_VERSION} is required, but ${EMSCRIPTEN_VERSION} is active. "
            "Use tools/build.py web, or activate the right emsdk first.")
    endif()
endif()

if(ORS_STANDALONE)
    # The other computer may have older libraries, or none.
    set(CMAKE_MSVC_RUNTIME_LIBRARY MultiThreaded)
    if(NOT MSVC AND NOT APPLE)
        add_link_options(-static-libstdc++ -static-libgcc -s)
    endif()
endif()

enable_testing()

include(cmake/Options.cmake)
include(cmake/GameData.cmake)
add_subdirectory(third_party)
add_subdirectory(src/core)
add_subdirectory(src/l10n)
if(ORS_BUILD_APP)
    add_subdirectory(src/engine)
    add_subdirectory(src/app)
endif()
add_subdirectory(src/creator)
if(ORS_BUILD_APP AND ORS_STANDALONE AND CMAKE_SYSTEM_NAME STREQUAL "Darwin")
    include(cmake/MacOS.cmake)
endif()
add_subdirectory(tests)
