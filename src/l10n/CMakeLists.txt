# Languages and phrases. No SDL here.
add_library(ors_l10n STATIC
    dictionary.cpp
    dictionary.h
    language.cpp
    language.h
    string_table.cpp
    string_table.h)
target_link_libraries(ors_l10n PUBLIC ors_core PRIVATE ors_options ors_headers)
