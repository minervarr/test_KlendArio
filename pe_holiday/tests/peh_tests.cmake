# Registers the 7 assert() suites of pe-holiday-calc. Include it AFTER the library targets
# pe_holiday_headers / pe_holiday_calc exist (built from src_PeHolidayCalc) and after include(CTest).
# The helper lives in this repository (test_PeHolidayCalc/cmake), not in src_.
# Used by test_PeHolidayCalc/CMakeLists.txt, and can be included by a consumer (e.g. test_KlendArio).
include("${CMAKE_CURRENT_LIST_DIR}/../cmake/TestHelpers.cmake")
get_filename_component(_peh_tests_dir "${CMAKE_CURRENT_LIST_DIR}" ABSOLUTE)

pe_holiday_add_test(date_test
    SOURCES ${_peh_tests_dir}/date_test.cc
    LIBS    pe_holiday_headers)

pe_holiday_add_test(easter_test
    SOURCES ${_peh_tests_dir}/easter_test.cc
    LIBS    pe_holiday_headers)

pe_holiday_add_test(holiday_test
    SOURCES ${_peh_tests_dir}/holiday_test.cc
    LIBS    pe_holiday_headers)

pe_holiday_add_test(registry_test
    SOURCES ${_peh_tests_dir}/registry_test.cc
    LIBS    pe_holiday_calc)

pe_holiday_add_test(custom_provider_test
    SOURCES ${_peh_tests_dir}/custom_provider_test.cc
    LIBS    pe_holiday_calc)

pe_holiday_add_test(pe_test
    SOURCES ${_peh_tests_dir}/pe_test.cc
    LIBS    pe_holiday_calc)

pe_holiday_add_test(pe_official_calendar_test
    SOURCES ${_peh_tests_dir}/pe_official_calendar_test.cc
    LIBS    pe_holiday_calc)
