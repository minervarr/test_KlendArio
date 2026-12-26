# SPDX-License-Identifier: AGPL-3.0-only
# test_Klendario: every assert-based test of Klend-ario, plus the gui dev tools (klend_ario_capture,
# klend_ario_edit_bench) and the python demos / build-tool tests.
# The application lives in a SIBLING repository (src_Klendario); the documentation in doc_Klendario.
# Nothing is nested; override the paths with the cache variables below.
#
#   cmake -S test_Klendario -B build -G Ninja && cmake --build build && ctest --test-dir build
#   (add -DKLEND_BUILD_GUI=ON to also build the window, klend_ario_capture and klend_ario_edit_bench;
#    it needs the Vulkan SDK, slangc and the Wayland/xkb development packages)
cmake_minimum_required(VERSION 3.22.1)
project(klend_ario_tests LANGUAGES C CXX)

set(KLEND_SRC_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../src_Klendario" CACHE PATH
    "Path of the Klend-ario application repository (src_Klendario)")
set(KLEND_DOC_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../doc_Klendario" CACHE PATH
    "Path of the Klend-ario documentation repository (doc_Klendario); informational only")

get_filename_component(KLEND_SRC_DIR "${KLEND_SRC_DIR}" ABSOLUTE BASE_DIR "${CMAKE_BINARY_DIR}")
if(NOT EXISTS "${KLEND_SRC_DIR}/CMakeLists.txt" OR NOT EXISTS "${KLEND_SRC_DIR}/include/klend_ario")
  message(FATAL_ERROR
    "test_Klendario: the application (src_Klendario) was not found at '${KLEND_SRC_DIR}'.\n"
    "Clone/place src_Klendario next to test_Klendario, or pass -DKLEND_SRC_DIR=/path/to/src_Klendario.\n"
    "(src_Klendario needs its submodules: git submodule update --init --recursive)")
endif()
if(NOT EXISTS "${KLEND_SRC_DIR}/libs/firstparty/src_ArchiveEngine/CMakeLists.txt")
  message(FATAL_ERROR
    "test_Klendario: the submodules of src_Klendario are not checked out in '${KLEND_SRC_DIR}'.\n"
    "Run: git -C ${KLEND_SRC_DIR} submodule update --init --recursive")
endif()
if(NOT EXISTS "${KLEND_SRC_DIR}/libs/firstparty/pe-holiday-calc/CMakeLists.txt")
  message(FATAL_ERROR
    "test_Klendario: libs/firstparty/pe-holiday-calc is missing in '${KLEND_SRC_DIR}'.\n"
    "Run: git -C ${KLEND_SRC_DIR} submodule update --init --recursive")
endif()

# The tests rely on assert(); they #undef NDEBUG themselves, but default to Debug like the original
# (TestHelpers only registers tests in a Debug configuration).
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE Debug CACHE STRING "" FORCE)
endif()

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(KLEND_BUILD_TESTS "Build the Debug-only assert-based test executables" ON)
option(KLEND_BUILD_GUI "Build the weekly view window + capture tool + edit bench (needs Vulkan SDK, slangc, Wayland/xkb)" OFF)

include(CTest)
list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")
include(TestHelpers)

# The 7 suites of pe-holiday-calc live in pe_holiday/; they are registered
# below (after the application is added) with the same names as in the original.
set(PEH_TEST_DIR "${CMAKE_CURRENT_SOURCE_DIR}/pe_holiday" CACHE PATH
    "Path of the pe-holiday-calc tests (inside this repository)")
get_filename_component(PEH_TEST_DIR "${PEH_TEST_DIR}" ABSOLUTE BASE_DIR "${CMAKE_BINARY_DIR}")

# Developer defaults for the window half (KLEND_BUILD_GUI=ON): the Wayland glue is a working copy kept in
# test_VkCanvasLbLaw (src_Klendario never contains it) and so is the headless capture runner.
set(KLEND_GLUE_LINUX_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../test_VkCanvasLbLaw/glue/linux" CACHE PATH
    "Linux Wayland glue dir handed to src_Klendario (vk_canvas_wayland, app_shell_wayland)")
set(KLEND_CAPTURE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../test_VkCanvasLbLaw/capture" CACHE PATH
    "vk_canvas_capture (headless screenshot runner) of test_VkCanvasLbLaw")

# app_shell's min-text-size generator lives in test_VulkanFontEngine (needs its FreeType submodule).
set(FONT_ENGINE_TEST_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../test_VulkanFontEngine" CACHE PATH
    "test_VulkanFontEngine checkout (tools/min_text_size)")

# The application is built as a subproject. Its build tree sits in <build>/klend_src.
set(KLEND_SRC_BIN "${CMAKE_CURRENT_BINARY_DIR}/klend_src")
add_subdirectory("${KLEND_SRC_DIR}" "${KLEND_SRC_BIN}")

# The 7 suites of pe-holiday-calc (date_test, easter_test, holiday_test, registry_test, custom_provider_test,
# pe_test, pe_official_calendar_test); the library targets exist now, CTest is included.
if(KLEND_BUILD_TESTS)
  if(NOT EXISTS "${PEH_TEST_DIR}/tests/peh_tests.cmake")
    message(FATAL_ERROR
      "test_Klendario: the pe-holiday-calc suites were not found at '${PEH_TEST_DIR}'.\n"
      "Pass -DPEH_TEST_DIR=<dir>, or configure with -DKLEND_BUILD_TESTS=OFF.")
  endif()
  include("${PEH_TEST_DIR}/tests/peh_tests.cmake")
endif()

# Version string handed to the CLI test (project(klend_ario VERSION x) of the application).
file(STRINGS "${KLEND_SRC_DIR}/CMakeLists.txt" _klend_proj REGEX "^project\\(klend_ario VERSION")
string(REGEX REPLACE ".*VERSION ([0-9.]+).*" "\\1" KLEND_ARIO_VERSION_STR "${_klend_proj}")

set(CORE  "${KLEND_SRC_DIR}")
set(GUI   "${KLEND_SRC_DIR}/gui")
set(ALARM "${KLEND_SRC_DIR}/alarm")
set(CORE_GEN "${KLEND_SRC_BIN}/generated")
set(T "${CMAKE_CURRENT_SOURCE_DIR}")
# Developer front ends (moved here from src_Klendario): the klend_ario CLI and the local MCP server.
set(CLI   "${T}/cli")
set(MCP   "${T}/mcp")
set(KLEND_ARIO_VERSION "${KLEND_ARIO_VERSION_STR}")
add_subdirectory(cli)
add_subdirectory(mcp)

# ============================== core ==============================
# (core sources are at the root of src_Klendario: ${CORE}/src and ${CORE}/include)
klend_ario_add_test(event_test
    SOURCES  ${T}/core/tests/event_test.cc ${CORE}/src/event.cc
    INCLUDES ${CORE}/include)

klend_ario_add_test(timeexpr_test
    SOURCES  ${T}/core/tests/timeexpr_test.cc ${CORE}/src/timeexpr.cc ${CORE}/src/event.cc
    INCLUDES ${CORE}/include)

klend_ario_add_test(schema_test
    SOURCES  ${T}/core/tests/schema_test.cc ${CORE}/src/db.cc ${CORE}/src/schema.cc ${CORE}/src/event.cc ${CORE}/src/query.cc
    INCLUDES ${CORE}/include ${CORE_GEN}
    LIBS     sqlite3mc arc_util)

klend_ario_add_test(query_test
    SOURCES  ${T}/core/tests/query_test.cc ${CORE}/src/db.cc ${CORE}/src/schema.cc ${CORE}/src/event.cc ${CORE}/src/query.cc
    INCLUDES ${CORE}/include ${CORE_GEN}
    LIBS     sqlite3mc arc_util)

klend_ario_add_test(conflict_test
    SOURCES  ${T}/core/tests/conflict_test.cc ${CORE}/src/conflict.cc ${CORE}/src/event.cc
    INCLUDES ${CORE}/include)

klend_ario_add_test(free_test
    SOURCES  ${T}/core/tests/free_test.cc ${CORE}/src/free.cc ${CORE}/src/event.cc
    INCLUDES ${CORE}/include)

klend_ario_add_test(stats_test
    SOURCES  ${T}/core/tests/stats_test.cc ${CORE}/src/stats.cc ${CORE}/src/conflict.cc ${CORE}/src/event.cc
    INCLUDES ${CORE}/include)

klend_ario_add_test(diagnostics_test
    SOURCES  ${T}/core/tests/diagnostics_test.cc ${CORE}/src/diagnostics.cc ${CORE}/src/db.cc ${CORE}/src/schema.cc
             ${CORE}/src/event.cc ${CORE}/src/query.cc ${CORE}/src/conflict.cc ${CORE}/src/sync.cc
    INCLUDES ${CORE}/include ${CORE_GEN}
    LIBS     sqlite3mc arc_fs arc_util)

klend_ario_add_test(export_test
    SOURCES  ${T}/core/tests/export_test.cc ${CORE}/src/export.cc ${CORE}/src/event.cc
    INCLUDES ${CORE}/include)

klend_ario_add_test(import_test
    SOURCES  ${T}/core/tests/import_test.cc ${CORE}/src/import.cc ${CORE}/src/export.cc ${CORE}/src/db.cc ${CORE}/src/schema.cc
             ${CORE}/src/event.cc ${CORE}/src/query.cc
    INCLUDES ${CORE}/include ${CORE_GEN}
    LIBS     sqlite3mc arc_util)

klend_ario_add_test(sync_test
    SOURCES  ${T}/core/tests/sync_test.cc ${CORE}/src/sync.cc
    INCLUDES ${CORE}/include
    LIBS     arc_fs)

klend_ario_add_test(alarm_test
    SOURCES  ${T}/core/tests/alarm_test.cc ${CORE}/src/alarm.cc ${CORE}/src/event.cc
    INCLUDES ${CORE}/include)

klend_ario_add_test(holidays_test
    SOURCES  ${T}/core/tests/holidays_test.cc ${CORE}/src/holidays.cc
    INCLUDES ${CORE}/include
    LIBS     pe_holiday_calc arc_util)

# ============================== cli ==============================
klend_ario_add_test(args_test
    SOURCES  ${T}/cli/tests/args_test.cc ${CLI}/src/args.cc
    INCLUDES ${CLI}/src)

klend_ario_add_test(format_test
    SOURCES  ${T}/cli/tests/format_test.cc ${CLI}/src/format.cc ${CORE}/src/event.cc
    INCLUDES ${CLI}/src ${CORE}/include
    LIBS     pe_holiday_calc arc_util)

klend_ario_add_test(e2e_test
    SOURCES  ${T}/cli/tests/e2e_test.cc ${CLI}/src/args.cc ${CLI}/src/commands.cc ${CLI}/src/format.cc ${CLI}/src/completion.cc
    INCLUDES ${CLI}/src
    LIBS     klend_ario_core)
# Tests are Debug-only; the target does not exist in a Release configure.
if(TARGET e2e_test)
    target_compile_definitions(e2e_test PRIVATE KLEND_ARIO_VERSION="${KLEND_ARIO_VERSION_STR}")
endif()

klend_ario_add_test(completion_test
    SOURCES  ${T}/cli/tests/completion_test.cc ${CLI}/src/completion.cc
    INCLUDES ${CLI}/src)

# ============================== gui (pure view layer) ==============================
klend_ario_add_test(week_layout_test
    SOURCES  ${T}/gui/tests/week_layout_test.cc ${GUI}/src/week_layout.cc
    INCLUDES ${GUI}/src)

klend_ario_add_test(local_time_test
    SOURCES  ${T}/gui/tests/local_time_test.cc ${GUI}/src/local_time.cc
    INCLUDES ${GUI}/src)

klend_ario_add_test(editor_test
    SOURCES  ${T}/gui/tests/editor_test.cc ${GUI}/src/editor.cc ${GUI}/src/local_time.cc ${CORE}/src/event.cc
    INCLUDES ${GUI}/src ${CORE}/include
    LIBS     arc_util)

klend_ario_add_test(editor_store_test
    SOURCES  ${T}/gui/tests/editor_store_test.cc ${GUI}/src/editor_store.cc ${GUI}/src/editor.cc ${GUI}/src/local_time.cc
    INCLUDES ${GUI}/src ${CORE}/include
    LIBS     klend_ario_core arc_util)

klend_ario_add_test(editor_scene_test
    SOURCES  ${T}/gui/tests/editor_scene_test.cc ${GUI}/src/editor_scene.cc ${GUI}/src/editor.cc
             ${GUI}/src/local_time.cc ${GUI}/src/scene.cc ${GUI}/src/theme.cc ${GUI}/src/week_layout.cc
             ${CORE}/src/event.cc
    INCLUDES ${GUI}/src ${CORE}/include
    LIBS     arc_util)

klend_ario_add_test(theme_test
    SOURCES  ${T}/gui/tests/theme_test.cc ${GUI}/src/theme.cc ${GUI}/src/week_layout.cc
    INCLUDES ${GUI}/src)

klend_ario_add_test(scene_test
    SOURCES  ${T}/gui/tests/scene_test.cc ${GUI}/src/scene.cc ${GUI}/src/theme.cc ${GUI}/src/week_layout.cc
             ${GUI}/src/local_time.cc ${CORE}/src/event.cc
    INCLUDES ${GUI}/src ${CORE}/include)

klend_ario_add_test(text_inputs_test
    SOURCES  ${T}/gui/tests/text_inputs_test.cc ${GUI}/src/text_inputs.cc
    INCLUDES ${GUI}/src ${CORE}/include)

klend_ario_add_test(refresh_test
    SOURCES  ${T}/gui/tests/refresh_test.cc ${GUI}/src/refresh.cc
    INCLUDES ${GUI}/src)

klend_ario_add_test(week_store_test
    SOURCES  ${T}/gui/tests/week_store_test.cc ${GUI}/src/week_store.cc ${GUI}/src/scene.cc ${GUI}/src/theme.cc
             ${GUI}/src/week_layout.cc ${GUI}/src/local_time.cc
             ${CORE}/src/db.cc ${CORE}/src/schema.cc ${CORE}/src/query.cc ${CORE}/src/event.cc ${CORE}/src/holidays.cc
    INCLUDES ${GUI}/src ${CORE}/include ${CORE_GEN}
    LIBS     sqlite3mc pe_holiday_calc arc_util)

# ============================== mcp ==============================
klend_ario_add_test(json_test
    SOURCES  ${T}/mcp/tests/json_test.cc ${MCP}/src/json.cc
    INCLUDES ${MCP}/src)

klend_ario_add_test(server_test
    SOURCES  ${T}/mcp/tests/server_test.cc ${MCP}/src/json.cc ${MCP}/src/server.cc
    INCLUDES ${MCP}/src
    LIBS     klend_ario_core)

# ============================== alarm ==============================
klend_ario_add_test(engine_test
    SOURCES  ${T}/alarm/tests/engine_test.cc ${ALARM}/src/engine.cc
    INCLUDES ${ALARM}/src
    LIBS     klend_ario_core)

# ============================== gui dev tools (need KLEND_BUILD_GUI) ==============================
# NOT CTest suites (as in the original): klend_ario_capture takes headless PNG screenshots (Debug only);
# klend_ario_edit_bench times the edit path (wall clock, so never a pass/fail test).
# They sit next to klend_ario_gui because they look for assets/ and fonts/ beside the executable.
if(KLEND_BUILD_GUI AND TARGET klend_ario_gui)
    add_subdirectory("${KLEND_CAPTURE_DIR}" "${CMAKE_BINARY_DIR}/vk_canvas_capture_build")
    if(CMAKE_BUILD_TYPE STREQUAL "Debug")
        add_executable(klend_ario_capture ${T}/gui/tools/capture_main.cc ${GUI}/src/scene_render.cc)
        target_include_directories(klend_ario_capture PRIVATE ${CMAKE_BINARY_DIR}/generated)
        target_link_libraries(klend_ario_capture PRIVATE
            klend_ario_view
            vk_canvas_capture
            vk_canvas_text
            app_shell)
        target_compile_options(klend_ario_capture PRIVATE -Wall)
        set_target_properties(klend_ario_capture PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${KLEND_SRC_BIN}/gui")
        add_dependencies(klend_ario_capture compile_font_shaders compile_font_compute_shaders compile_canvas_shaders generate_ui_min_text_size)
        add_dependencies(klend_ario_capture klend_ario_gui_assets)
    endif()

    add_executable(klend_ario_edit_bench ${T}/gui/tools/edit_bench.cc)
    target_include_directories(klend_ario_edit_bench PRIVATE ${CMAKE_BINARY_DIR}/generated)
    target_link_libraries(klend_ario_edit_bench PRIVATE
        klend_ario_view
        klend_ario_core
        vk_canvas_engine
        vk_canvas_text
        app_shell)
    target_compile_options(klend_ario_edit_bench PRIVATE -Wall)
    set_target_properties(klend_ario_edit_bench PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${KLEND_SRC_BIN}/gui")
    add_dependencies(klend_ario_edit_bench generate_ui_min_text_size)
    add_dependencies(klend_ario_edit_bench klend_ario_gui_assets)
endif()
