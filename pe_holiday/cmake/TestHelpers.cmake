# Register a plain assert() test binary with CTest.
#
# Tests are Debug-only by design: a Release configure compiles no test target,
# so a release build can never quietly run with NDEBUG-defined asserts.
#
#   pe_holiday_add_test(<name>
#       SOURCES <source>...
#       LIBS    <target>...)
#
# Every test source must start with `#undef NDEBUG`; the helper does not add it
# because the source-level marker is part of the repository's test doctrine.

function(pe_holiday_add_test name)
    cmake_parse_arguments(ARG "" "" "SOURCES;LIBS" ${ARGN})

    if(NOT ARG_SOURCES)
        message(FATAL_ERROR "pe_holiday_add_test(${name}): SOURCES is required")
    endif()

    if(NOT CMAKE_BUILD_TYPE)
        message(STATUS "pe_holiday_add_test(${name}): skipped (tests are Debug-only)")
        return()
    endif()

    string(TOLOWER "${CMAKE_BUILD_TYPE}" _pe_holiday_build_type)
    if(NOT _pe_holiday_build_type STREQUAL "debug")
        message(STATUS "pe_holiday_add_test(${name}): skipped (tests are Debug-only)")
        return()
    endif()

    add_executable(${name} ${ARG_SOURCES})
    target_link_libraries(${name} PRIVATE ${ARG_LIBS})

    if(MSVC)
        target_compile_options(${name} PRIVATE /W3 /utf-8)
    else()
        target_compile_options(${name} PRIVATE -Wall -Wextra -Wpedantic)
    endif()

    add_test(NAME ${name} COMMAND ${name})
endfunction()
