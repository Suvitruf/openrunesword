# Compiler settings for our own targets. Third-party code is built the way its authors intended.

add_library(ors_options INTERFACE)

if(MSVC) # cl and clang-cl
    target_compile_options(ors_options INTERFACE /W4 /utf-8 /permissive-)
else()
    # On processors of ARM a char would have no sign.
    target_compile_options(ors_options INTERFACE -Wall -Wextra -Wpedantic -fsigned-char)
endif()

if(CMAKE_CXX_COMPILER_ID MATCHES "Clang")
    # Implicit conversions are where a port from VB6 goes wrong silently.
    target_compile_options(ors_options INTERFACE -Wshadow -Wconversion -Wsign-conversion)
endif()

if(ORS_WARNINGS_AS_ERRORS)
    target_compile_options(ors_options INTERFACE $<IF:$<BOOL:${MSVC}>,/WX,-Werror>)
endif()

if(ORS_SANITIZE)
    # Without -O1 the tests take three times as long.
    set(flags -fsanitize=address,undefined -fno-sanitize-recover=undefined -fno-omit-frame-pointer
        -O1)
    target_compile_options(ors_options INTERFACE ${flags})
    target_link_options(ors_options INTERFACE ${flags})
endif()
