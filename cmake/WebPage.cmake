# Turns the program into a web page: index.html with our own shell, scripts and a file with assets
# and with the files of the original game.

# The page shows a few phrases before the game starts. They live in the same tables
# as all the others, and this puts them into the page.
function(ors_page_strings result)
    set(all "{}")
    foreach(language en ru)
        set(file "${PROJECT_SOURCE_DIR}/assets/l10n/${language}.json")
        set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${file}")
        file(READ "${file}" table)
        set(phrases "{}")
        foreach(key web.failed web.loading)
            string(JSON phrase GET "${table}" "${key}")
            string(REPLACE "\\" "\\\\" phrase "${phrase}")
            string(REPLACE "\"" "\\\"" phrase "${phrase}")
            string(JSON phrases SET "${phrases}" "${key}" "\"${phrase}\"")
        endforeach()
        string(JSON all SET "${all}" "${language}" "${phrases}")
    endforeach()
    set(${result} "${all}" PARENT_SCOPE)
endfunction()

function(ors_make_web_page target assets)
    ors_page_strings(ORS_PAGE_STRINGS)
    set(shell "${CMAKE_CURRENT_BINARY_DIR}/shell.html")
    configure_file("${PROJECT_SOURCE_DIR}/web/shell.html" "${shell}" @ONLY)

    set(data "${PROJECT_BINARY_DIR}/web_data")
    ors_collect_game_data("${data}")
    add_dependencies(${target} ors_game_data)

    add_custom_command(TARGET ${target} POST_BUILD COMMAND "${CMAKE_COMMAND}" -E copy_if_different
        "${PROJECT_SOURCE_DIR}/assets/icon.png" "${PROJECT_SOURCE_DIR}/assets/LICENSES.txt"
        "$<TARGET_FILE_DIR:${target}>")

    set(storage "${PROJECT_SOURCE_DIR}/web/storage.js")
    set(files "${PROJECT_SOURCE_DIR}/web/files.js")
    set_target_properties(${target} PROPERTIES OUTPUT_NAME index SUFFIX .html)
    set_property(TARGET ${target} APPEND PROPERTY
        LINK_DEPENDS "${shell}" "${storage}" "${files}" "${ORS_GAME_DATA_READY}" ${assets})
    target_link_options(${target} PRIVATE
        --shell-file "${shell}"
        # SHELL: keeps CMake from dropping the second "--pre-js" as a repeated option.
        "SHELL:--pre-js \"${storage}\""
        "SHELL:--pre-js \"${files}\""
        "SHELL:--preload-file \"${PROJECT_SOURCE_DIR}/assets@/assets\""
        "SHELL:--exclude-file \"*/assets/creator*\"" # the editor does not work in a browser
        "SHELL:--preload-file \"${data}@/data\""
        -lidbfs.js
        -sENVIRONMENT=web
        -sALLOW_MEMORY_GROWTH=1
        -sEXIT_RUNTIME=1 # the page learns about a failed start from the exit code
        -sASSERTIONS=1)
endfunction()
