# Window, drawing, sound, input and files on top of SDL3.
add_library(ors_engine STATIC
    audio.cpp
    audio.h
    canvas.cpp
    canvas.h
    file_dialog.cpp
    file_dialog.h
    font.cpp
    font.h
    movie.cpp
    movie.h
    picture.cpp
    picture.h
    platform.h
    process.cpp
    process.h
    sdl_log.cpp
    sdl_log.h
    sdl_ptr.h
    storage.cpp
    storage.h
    text.cpp
    text.h
    video.cpp
    video.h
    view.cpp
    view.h)
target_link_libraries(ors_engine
    PUBLIC ors_core SDL3_mixer::SDL3_mixer SDL3_ttf::SDL3_ttf SDL3::SDL3
    PRIVATE pl_mpeg SDL3_image::SDL3_image ors_options)
