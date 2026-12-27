# The editor of tomes. What it does with a tome is in a library without windows and SDL.
add_library(ors_creator_core STATIC
    brush.cpp
    brush.h
    document.cpp
    document.h
    generator.cpp
    generator.h
    history.cpp
    history.h
    library.cpp
    library.h
    needs.cpp
    needs.h
    objects.cpp
    objects.h
    parcel.cpp
    parcel.h
    rules.cpp
    rules.h
    script_names.cpp
    script_names.h
    script_text.cpp
    script_text.h
    search.cpp
    search.h
    tome_files.cpp
    tome_files.h
    unsaved.cpp
    unsaved.h)
target_link_libraries(ors_creator_core PUBLIC ors_core PRIVATE ors_headers ors_options)

# A page of a browser and a phone are too small for it.
if(NOT ORS_BUILD_APP OR EMSCRIPTEN OR ANDROID)
    return()
endif()

add_library(ors_creator STATIC
    commands.cpp
    commands.h
    desk.cpp
    desk.h
    dialogs.cpp
    dialogs.h
    editor.cpp
    editor.h
    fields.cpp
    fields.h
    files_window.cpp
    files_window.h
    gallery.cpp
    gallery.h
    gui.cpp
    gui.h
    labels.cpp
    labels.h
    library_dialog.cpp
    library_dialog.h
    library_window.cpp
    library_window.h
    map_canvas.cpp
    map_canvas.h
    map_panel.cpp
    map_window.cpp
    map_window.h
    memory.cpp
    memory.h
    parts.cpp
    preview.cpp
    preview.h
    robot.cpp
    robot.h
    script_editor.cpp
    script_editor.h
    script_page.cpp
    script_page.h
    search_window.cpp
    search_window.h
    sheet_creature.cpp
    sheet_encounter.cpp
    sheet_item.cpp
    sheet_map.cpp
    sheet_talk.cpp
    sheet_tome.cpp
    sheet_trigger.cpp
    sheets.cpp
    sheets.h
    statement_fields.cpp
    statement_fields.h
    tome_dialogs.cpp
    tome_dialogs.h
    trees.cpp
    trees.h
    wizard_dialog.cpp
    wizard_dialog.h
    workshop.cpp
    workshop.h
    workshop_copies.cpp
    workshop_files.cpp)
target_link_libraries(ors_creator
    PUBLIC ors_creator_core ors_app imgui
    PRIVATE ors_options ors_headers)

add_executable(openrunesword-creator WIN32 main.cpp)
if(WIN32)
    target_sources(openrunesword-creator PRIVATE "${PROJECT_SOURCE_DIR}/windows/creator.rc")
endif()
target_link_libraries(openrunesword-creator PRIVATE ors_creator ors_options)
target_compile_definitions(openrunesword-creator PRIVATE ORS_VERSION="${PROJECT_VERSION}")
add_dependencies(openrunesword-creator ors_assets)
