# Without it doctest cannot print strings and pointers with the library of Visual Studio.
add_compile_definitions(DOCTEST_CONFIG_USE_STD_HEADERS)

# The test cases from the file <subject>_test.cpp of the program. CASES are options of doctest
# that choose only some of them.
function(ors_add_test program prefix subject)
    cmake_parse_arguments(PARSE_ARGV 3 arg "" "" "CASES;ENVIRONMENT")
    set(name "${prefix}.${subject}")
    add_test(NAME ${name}
        COMMAND ${program} "--source-file=*tests?${subject}_test.cpp" ${arg_CASES})
    # Nothing has been chosen: the pattern is wrong.
    set_tests_properties(${name} PROPERTIES
        FAIL_REGULAR_EXPRESSION "test cases: +0 " ENVIRONMENT "${arg_ENVIRONMENT}")
endfunction()

# One test for every such file, so that they run side by side.
function(ors_add_tests program prefix)
    get_target_property(files ${program} SOURCES)
    foreach(file IN LISTS files)
        if(file MATCHES "^(.+)_test\\.cpp$")
            ors_add_test(${program} ${prefix} ${CMAKE_MATCH_1} ${ARGN})
        endif()
    endforeach()
endfunction()

# Rules and phrases, without a window. In the web build Node.js runs them.
add_executable(ors_tests
    archive_test.cpp
    arrange_test.cpp
    battle_test.cpp
    battlefield_test.cpp
    blind_player.h
    bodies_test.cpp
    brush_test.cpp
    camp.h
    character_test.cpp
    claiming_dereth_test.cpp
    community_battle_test.cpp
    community_items_test.cpp
    community_places_test.cpp
    community_test.cpp
    corrections_test.cpp
    created_tome_test.cpp
    data_files.h
    dictionary_test.cpp
    document_test.cpp
    dovan_torr_test.cpp
    dragon_merchant_test.cpp
    elwyns_sanctuary_test.cpp
    encounter_test.cpp
    explorer.h
    file_format_test.cpp
    files_test.cpp
    gathering_test.cpp
    generator_test.cpp
    grammar_test.cpp
    item_rules_test.cpp
    journal_test.cpp
    language_test.cpp
    leader.h
    library_test.cpp
    log_test.cpp
    main.cpp
    map_maker_test.cpp
    map_walk.h
    mines_of_mintor_test.cpp
    model_test.cpp
    ninth_mirror_test.cpp
    object_rules_test.cpp
    own_tomes_test.cpp
    parcel_test.cpp
    player.h
    rest_test.cpp
    roster_test.cpp
    russian.h
    saves_test.cpp
    script_test.cpp
    script_text_test.cpp
    search_test.cpp
    session.h
    simple_fighter.h
    skills_test.cpp
    small_world.h
    status_test.cpp
    string_table_test.cpp
    talk_test.cpp
    task_test.cpp
    test_host.h
    text_test.cpp
    the_hunt_test.cpp
    the_land_beyond_test.cpp
    tome_battles_test.cpp
    tome_files_test.cpp
    tome_package_test.cpp
    tome_player.h
    tome_scripts_test.cpp
    tome_spells_test.cpp
    tome_wizard_test.cpp
    trade_test.cpp
    travel_test.cpp
    unsaved_test.cpp
    vb_test.cpp
    wumpus_games_test.cpp)
target_link_libraries(ors_tests PRIVATE ors_creator_core ors_l10n ors_core ors_headers ors_options)
target_compile_definitions(ors_tests PRIVATE
        ORS_SOURCE_DIR="${PROJECT_SOURCE_DIR}" ORS_GAME_DATA="${ORS_DEVELOPER_DATA}"
        ORS_COMMUNITY_DATA="${ORS_COMMUNITY_DATA}")
if(EMSCRIPTEN)
    target_link_options(ors_tests PRIVATE -sNODERAWFS=1 -sEXIT_RUNTIME=1 -sALLOW_MEMORY_GROWTH=1)

    # Node.js comes with emsdk. The toolchain file would take any other from PATH, or none.
    execute_process(COMMAND "${EMSCRIPTEN_ROOT_PATH}/em-config" NODE_JS
        OUTPUT_VARIABLE node OUTPUT_STRIP_TRAILING_WHITESPACE COMMAND_ERROR_IS_FATAL ANY)
    string(REGEX REPLACE "^\\['([^']+)'.*" "\\1" node "${node}") # it prints a Python list
    set_target_properties(ors_tests PROPERTIES CROSSCOMPILING_EMULATOR "${node}")
endif()
ors_add_tests(ors_tests unit)

find_program(ORS_PYTHON NAMES python3 python)

# Version 20 only: others format some details differently.
find_program(ORS_CLANG_FORMAT clang-format-20)
if(ORS_CLANG_FORMAT AND NOT CMAKE_CROSSCOMPILING)
    file(GLOB_RECURSE own_code CONFIGURE_DEPENDS
        "${PROJECT_SOURCE_DIR}/src/*.h" "${PROJECT_SOURCE_DIR}/src/*.cpp"
        "${PROJECT_SOURCE_DIR}/tests/*.h" "${PROJECT_SOURCE_DIR}/tests/*.cpp")
    add_test(NAME format COMMAND "${ORS_CLANG_FORMAT}" --dry-run --Werror ${own_code})
endif()

if(ORS_BUILD_APP AND NOT CMAKE_CROSSCOMPILING)
    # Pictures, text, sound, files, the window and the logical screen.
    add_executable(ors_engine_tests
        app_test.cpp
        audio_test.cpp
        battle_screen_test.cpp
        claiming_dereth_test.cpp
        created_tome_test.cpp
        data_files.h
        dovan_torr_test.cpp
        dragon_merchant_test.cpp
        elwyns_sanctuary_test.cpp
        explorer.h
        finger_player.h
        gamepad_player.h
        gamepad_test.cpp
        items_window_test.cpp
        leader.h
        lobby_test.cpp
        main.cpp
        mines_of_mintor_test.cpp
        mouse_player.h
        movie_test.cpp
        music_test.cpp
        ninth_mirror_test.cpp
        options_window_test.cpp
        own_tomes_window_test.cpp
        passwords_test.cpp
        phone_test.cpp
        picture_test.cpp
        player.h
        running_game.h
        saves_window_test.cpp
        settings_test.cpp
        shop_window_test.cpp
        skills_window_test.cpp
        small_community.h
        small_world.h
        storage_test.cpp
        talk_window_test.cpp
        temp_folder.h
        test_host.h
        text_layout_test.cpp
        the_hunt_test.cpp
        the_land_beyond_test.cpp
        tome_player.h
        touch_test.cpp
        translation_test.cpp
        video_test.cpp
        wumpus_games_test.cpp)
    target_link_libraries(ors_engine_tests PRIVATE ors_app ors_headers ors_options)
    target_compile_definitions(ors_engine_tests PRIVATE ORS_HAS_WINDOWS
        ORS_SOURCE_DIR="${PROJECT_SOURCE_DIR}" ORS_GAME_DATA="${ORS_DEVELOPER_DATA}"
        ORS_COMMUNITY_DATA="${ORS_COMMUNITY_DATA}")
    add_dependencies(ors_engine_tests ors_assets)
    set(no_display ENVIRONMENT SDL_VIDEO_DRIVER=dummy SDL_RENDER_DRIVER=software)
    # Some tomes have two versions. Each is a test of its own, so that they run side by side.
    set(first_version CASES --test-suite-exclude=2.6.x)
    ors_add_tests(ors_engine_tests screen ${first_version} ${no_display})
    foreach(tome IN ITEMS created_tome dragon_merchant the_hunt the_land_beyond)
        ors_add_test(ors_engine_tests community ${tome} CASES --test-suite=2.6.x ${no_display})
    endforeach()
    # Without a mouse and keys. The other tomes take more time.
    foreach(tome IN ITEMS claiming_dereth dragon_merchant the_hunt wumpus_games)
        ors_add_test(ors_engine_tests fingers ${tome}
            ${first_version} ${no_display} ORS_HANDS=fingers)
        ors_add_test(ors_engine_tests gamepad ${tome}
            ${first_version} ${no_display} ORS_HANDS=gamepad)
    endforeach()
    # In Russian the windows have other sizes, and the passwords are other words. Nobody has
    # translated the tomes of 2.6.x.
    foreach(tome IN ITEMS dragon_merchant ninth_mirror the_hunt the_land_beyond wumpus_games)
        ors_add_test(ors_engine_tests russian ${tome}
            ${first_version} ${no_display} ORS_LANG=ru)
    endforeach()

    # The editor of tomes.
    add_executable(ors_creator_tests
        blind_player.h
        data_files.h
        editor_test.cpp
        explorer.h
        files_window_test.cpp
        leader.h
        library_window_test.cpp
        main.cpp
        map_window_test.cpp
        recovery_test.cpp
        running_editor.h
        script_page_test.cpp
        search_window_test.cpp
        sheets_test.cpp
        small_world.h
        temp_folder.h
        trial_test.cpp
        tutorial_test.cpp
        wizard_window_test.cpp)
    target_link_libraries(ors_creator_tests PRIVATE ors_creator ors_headers ors_options)
    target_compile_definitions(ors_creator_tests PRIVATE
        ORS_SOURCE_DIR="${PROJECT_SOURCE_DIR}" ORS_GAME_DATA="${ORS_DEVELOPER_DATA}"
        ORS_COMMUNITY_DATA="${ORS_COMMUNITY_DATA}")
    add_dependencies(ors_creator_tests ors_assets openrunesword)  # the author tries a tome in it
    ors_add_tests(ors_creator_tests creator ${no_display})

    # These use the real drivers. The window is hidden, so nothing flashes on the screen.
    target_sources(ors_creator_tests PRIVATE display_test.cpp)
    ors_add_test(ors_creator_tests creator display)
    add_test(NAME display COMMAND ors_engine_tests "--source-file=*tests?video_test.cpp")
    add_test(NAME smoke
        COMMAND openrunesword --smoke-test --screenshot "${PROJECT_BINARY_DIR}/smoke.png")
    add_test(NAME creator_smoke
        COMMAND openrunesword-creator --smoke-test --tome "The Hunt"
            --screenshot "${PROJECT_BINARY_DIR}/creator_smoke.png")
    set_tests_properties(display creator.display smoke creator_smoke PROPERTIES TIMEOUT 60)
    if(TARGET ors_macos_apps)
        # F5 runs the copy inside Creator, even if the player moved the game elsewhere.
        add_test(NAME creator_trial_smoke
            COMMAND "$<TARGET_FILE_DIR:openrunesword-creator>/openrunesword"
                --trial --tome "The Ninth Mirror" --smoke-test)
        set_tests_properties(creator_trial_smoke PROPERTIES TIMEOUT 60)
    endif()
endif()

if(ORS_BUILD_APP AND EMSCRIPTEN)
    add_test(NAME web_page
        COMMAND "${ORS_PYTHON}" "${CMAKE_CURRENT_SOURCE_DIR}/web_smoke.py"
            "$<TARGET_FILE_DIR:openrunesword>")
    set_tests_properties(web_page PROPERTIES TIMEOUT 120 SKIP_RETURN_CODE 77)
endif()
