# The files of the original game. On the computer of a developer the program finds them without any
# settings, and the tests read them.
set(ORS_DEVELOPER_DATA "${PROJECT_SOURCE_DIR}/original/RS2v2116" CACHE PATH
    "Folder of the original game that the program checks last. Empty: none, then many tests fail")

# Its files belong to other people and are not in the repository, so most computers do not have them.
set(ORS_COMMUNITY_DATA "${PROJECT_SOURCE_DIR}/work/community" CACHE PATH
    "Folder of an installed 2.6.x for the tests of its worlds. If it is not there, they are skipped")

# In WSL the disks of Windows are slow: the tests would wait for files most of the time. These files
# never change, so one copy is enough.
function(ors_copy_from_windows variable name)
    set(copy "${PROJECT_BINARY_DIR}/${name}")
    if("${${variable}}" MATCHES "^/mnt/[a-z]/" AND IS_DIRECTORY "${${variable}}")
        if(NOT EXISTS "${copy}")
            message(STATUS "Copying ${${variable}} to ${copy}")
            file(COPY "${${variable}}/" DESTINATION "${copy}.part")
            file(RENAME "${copy}.part" "${copy}")
        endif()
        set(${variable} "${copy}" PARENT_SCOPE)
    endif()
endfunction()
ors_copy_from_windows(ORS_DEVELOPER_DATA original)
if(CMAKE_CROSSCOMPILING)
    set(ORS_COMMUNITY_DATA "")  # the made-up worlds are enough for the browser
elseif(NOT ORS_STANDALONE)
    ors_copy_from_windows(ORS_COMMUNITY_DATA community)
endif()

# Puts the files that a player needs into this folder. The target ors_game_data does it, and then
# the file ORS_GAME_DATA_READY is new.
set(ORS_GAME_DATA_READY "${PROJECT_BINARY_DIR}/game_data.stamp")
function(ors_collect_game_data folder)
    find_package(Python3 REQUIRED COMPONENTS Interpreter)
    set(collect "${PROJECT_SOURCE_DIR}/tools/game_data.py")
    add_custom_command(OUTPUT "${ORS_GAME_DATA_READY}"
        COMMAND "${Python3_EXECUTABLE}" -B "${collect}" "${ORS_DEVELOPER_DATA}" "${folder}"
        COMMAND "${CMAKE_COMMAND}" -E touch "${ORS_GAME_DATA_READY}"
        DEPENDS "${collect}" VERBATIM)
    add_custom_target(ors_game_data DEPENDS "${ORS_GAME_DATA_READY}")
endfunction()
