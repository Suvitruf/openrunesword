# Each application can be moved on its own. Creator also needs the game for F5.
function(ors_bundle target name identifier)
    set_target_properties(${target} PROPERTIES
        MACOSX_BUNDLE TRUE
        OUTPUT_NAME "${name}"
        MACOSX_BUNDLE_BUNDLE_NAME "${name}"
        MACOSX_BUNDLE_GUI_IDENTIFIER "${identifier}"
        MACOSX_BUNDLE_ICON_FILE icon.icns
        MACOSX_BUNDLE_BUNDLE_VERSION "${PROJECT_VERSION}"
        MACOSX_BUNDLE_SHORT_VERSION_STRING "${PROJECT_VERSION}")
endfunction()

ors_bundle(openrunesword "OpenRuneSword" org.openrunesword.game)
ors_bundle(openrunesword-creator "OpenRuneSword Creator" org.openrunesword.creator)

set(game "$<TARGET_BUNDLE_CONTENT_DIR:openrunesword>/Resources")
set(editor "$<TARGET_BUNDLE_CONTENT_DIR:openrunesword-creator>/Resources")
set(trial "$<TARGET_FILE_DIR:openrunesword-creator>/openrunesword")
# Resources can change without relinking. Sign only after copying everything, inside out.
add_custom_target(ors_macos_apps ALL
    COMMAND "${CMAKE_COMMAND}" -E copy_directory "${game}" "${editor}"
    COMMAND "${CMAKE_COMMAND}" -E copy "$<TARGET_FILE:openrunesword>" "${trial}"
    COMMAND sips -s format icns "${game}/assets/icon.png" --out "${game}/icon.icns"
    COMMAND sips -s format icns "${editor}/assets/creator/icon.png" --out "${editor}/icon.icns"
    COMMAND codesign --force --sign - "${trial}"
    COMMAND codesign --force --sign - "$<TARGET_BUNDLE_DIR:openrunesword>"
    COMMAND codesign --force --sign - "$<TARGET_BUNDLE_DIR:openrunesword-creator>"
    DEPENDS openrunesword openrunesword-creator
    VERBATIM)
