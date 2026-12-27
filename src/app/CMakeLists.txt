# The game: screens, windows and everything that knows both the rules and the engine.
# A library, so that tests can use it without the entry point.
add_library(ors_app STATIC
    adventure.cpp
    adventure.h
    adventure_screen.cpp
    adventure_screen.h
    app.cpp
    app.h
    catalogue.cpp
    catalogue.h
    battle/battle_view.cpp
    battle/battle_view.h
    battle/field_view.cpp
    battle/field_view.h
    battle/fight_panel.cpp
    battle/fight_panel.h
    battle/flying_effect.cpp
    battle/flying_effect.h
    border.cpp
    border.h
    brief_messages.cpp
    brief_messages.h
    command.h
    date.cpp
    date.h
    fatal_error.cpp
    fatal_error.h
    film.cpp
    film.h
    game_folder.cpp
    game_folder.h
    graphics/blank_menu.cpp
    graphics/blank_menu.h
    graphics/fonts.cpp
    graphics/fonts.h
    graphics/original_letters.h
    graphics/pictures.cpp
    graphics/pictures.h
    journal_panel.cpp
    journal_panel.h
    lobby.cpp
    lobby.h
    map/geometry.h
    map/map_view.cpp
    map/map_view.h
    map/small_map.cpp
    map/small_map.h
    menu_host.cpp
    menu_host.h
    music.cpp
    music.h
    options.cpp
    options.h
    party_panel.cpp
    party_panel.h
    player_folder.cpp
    player_folder.h
    robot.cpp
    robot.h
    screen.h
    settings.cpp
    settings.h
    sounds.cpp
    sounds.h
    strings.cpp
    strings.h
    texts.cpp
    texts.h
    ui/action.cpp
    ui/action.h
    ui/fingers.cpp
    ui/fingers.h
    ui/gamepad.cpp
    ui/gamepad.h
    ui/input.cpp
    ui/input.h
    ui/keyboard.cpp
    ui/keyboard.h
    ui/list_box.cpp
    ui/list_box.h
    ui/text_field.cpp
    ui/text_field.h
    ui/ui.cpp
    ui/ui.h
    ui/window.cpp
    ui/window.h
    window_host.cpp
    window_host.h
    windows/character_window.cpp
    windows/character_window.h
    windows/choice_window.cpp
    windows/choice_window.h
    windows/credits_window.cpp
    windows/credits_window.h
    windows/dialog_parts.cpp
    windows/dialog_parts.h
    windows/dialog_window.cpp
    windows/dialog_window.h
    windows/dice.cpp
    windows/dice.h
    windows/gather_window.cpp
    windows/gather_window.h
    windows/items_window.cpp
    windows/items_window.h
    windows/licences_window.cpp
    windows/licences_window.h
    windows/menu_window.cpp
    windows/menu_window.h
    windows/movie_window.cpp
    windows/movie_window.h
    windows/options_window.cpp
    windows/options_window.h
    windows/saves_window.cpp
    windows/saves_window.h
    windows/scene_window.cpp
    windows/scene_window.h
    windows/shop_window.cpp
    windows/shop_window.h
    windows/skills_window.cpp
    windows/skills_window.h
    windows/status_page.cpp
    windows/status_page.h
    windows/talk_window.cpp
    windows/talk_window.h
    windows/tome_menu.cpp
    windows/tome_menu.h
    windows/tomes_window.cpp
    windows/tomes_window.h
    windows/trace_window.cpp
    windows/trace_window.h
    windows/wizard_page.cpp
    windows/wizard_page.h)
target_link_libraries(ors_app PUBLIC ors_engine ors_l10n PRIVATE ors_options ors_headers)

if(ORS_DEVELOPER_DATA AND NOT CMAKE_CROSSCOMPILING AND NOT ORS_STANDALONE)
    target_compile_definitions(ors_app PRIVATE ORS_DEVELOPER_DATA="${ORS_DEVELOPER_DATA}")
endif()

if(ANDROID)
    add_library(openrunesword SHARED main.cpp) # android/GameActivity.java loads it
    set_target_properties(openrunesword PROPERTIES OUTPUT_NAME main)
else()
    add_executable(openrunesword WIN32 main.cpp)
    if(WIN32)
        target_sources(openrunesword PRIVATE "${PROJECT_SOURCE_DIR}/windows/openrunesword.rc")
    endif()
endif()
target_link_libraries(openrunesword PRIVATE ors_app ors_options)
target_compile_definitions(openrunesword PRIVATE ORS_VERSION="${PROJECT_VERSION}")

file(GLOB_RECURSE assets CONFIGURE_DEPENDS "${PROJECT_SOURCE_DIR}/assets/*")
list(FILTER assets EXCLUDE REGEX "/assets/creator/")

if(EMSCRIPTEN)
    include("${PROJECT_SOURCE_DIR}/cmake/WebPage.cmake")
    ors_make_web_page(openrunesword "${assets}")
elseif(NOT ANDROID) # tools/android.py puts them into the package
    set(destination "$<TARGET_FILE_DIR:openrunesword>")
    if(ORS_STANDALONE AND CMAKE_SYSTEM_NAME STREQUAL "Darwin")
        # SDL_GetBasePath points here in a bundle.
        set(destination "$<TARGET_BUNDLE_CONTENT_DIR:openrunesword>/Resources")
    endif()
    add_custom_target(ors_assets
        COMMAND "${CMAKE_COMMAND}" -E copy_directory
            "${PROJECT_SOURCE_DIR}/assets" "${destination}/assets"
        COMMAND "${CMAKE_COMMAND}" -E copy_if_different # people look for it next to the program
            "${PROJECT_SOURCE_DIR}/assets/LICENSES.txt" "${destination}"
        COMMENT "Copying assets")
    add_dependencies(openrunesword ors_assets)
    if(ORS_STANDALONE)
        ors_collect_game_data("${destination}/data")
        add_dependencies(openrunesword ors_game_data)
    endif()
endif()
