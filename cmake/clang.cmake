# Chooses clang on every desktop platform.
# On Windows it is clang-cl: SDL is tested with it, and the standard library comes from Build Tools.

if(NOT CMAKE_CXX_COMPILER)
    if(CMAKE_HOST_WIN32)
        find_program(ORS_CLANG clang-cl HINTS "$ENV{ProgramFiles}/LLVM/bin" REQUIRED)
        set(ORS_CLANGXX "${ORS_CLANG}")
    else()
        find_program(ORS_CLANG NAMES clang-22 clang-21 clang-20 clang-19 clang-18 clang REQUIRED)
        string(REGEX REPLACE "clang([^/]*)$" "clang++\\1" ORS_CLANGXX "${ORS_CLANG}")
    endif()
    set(CMAKE_C_COMPILER "${ORS_CLANG}")
    set(CMAKE_CXX_COMPILER "${ORS_CLANGXX}")
endif()
