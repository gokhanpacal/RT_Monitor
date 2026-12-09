cmake_minimum_required(VERSION 3.16)

# The version below is the release folder name: 04_Release\Qt\RT_Monitor_v<version>
project(RT_Monitor VERSION 0.3.0 LANGUAGES CXX RC)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

if(NOT WIN32)
    message(FATAL_ERROR "RT Monitor yalnızca Windows için derlenir (WinUSB, HID, J-Link DLL).")
endif()

find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets Test LinguistTools)

# --- core: ELF/DWARF, probes, sampling, CSV (QtCore only, no widgets) --------
add_library(rtm_core STATIC
    src/core/error.h
    src/core/value.h
    src/core/elf_file.h       src/core/elf_file.cpp
    src/core/dwarf.h          src/core/dwarf.cpp
    src/core/symbols.h        src/core/symbols.cpp
    src/core/probe.h          src/core/probe.cpp
    src/core/win_usb.h        src/core/win_usb.cpp
    src/core/stlink.h         src/core/stlink.cpp
    src/core/cmsis_dap.h      src/core/cmsis_dap.cpp
    src/core/jlink.h          src/core/jlink.cpp
    src/core/sampler.h        src/core/sampler.cpp
    src/core/history.h        src/core/history.cpp
    src/core/diagnostics.h    src/core/diagnostics.cpp
)
target_include_directories(rtm_core PUBLIC src)
target_compile_definitions(rtm_core PUBLIC
    RTM_VERSION="${PROJECT_VERSION}"
    UNICODE _UNICODE WIN32_LEAN_AND_MEAN NOMINMAX) # Qt 6 already sets _WIN32_WINNT (Windows 10)
target_link_libraries(rtm_core PUBLIC Qt6::Core setupapi winusb hid cfgmgr32 winmm)

# --- the application -----------------------------------------------------------
set(RTM_UI_SOURCES
    src/ui/main_window.h      src/ui/main_window.cpp
    src/ui/variable_tree.h    src/ui/variable_tree.cpp
    src/ui/watch_table.h      src/ui/watch_table.cpp
    src/ui/log_panel.h        src/ui/log_panel.cpp
    src/ui/plot_view.h        src/ui/plot_view.cpp
    src/ui/plot_panel.h       src/ui/plot_panel.cpp
    src/ui/theme.h            src/ui/theme.cpp
    src/ui/language.h         src/ui/language.cpp
)
# The icon (resources/rt_monitor.ico) and version info go into the .exe through a Windows .rc;
# the window/taskbar icon at run time comes from the PNGs in resources/rt_monitor.qrc.
set(RTM_ICON_PATH "${CMAKE_CURRENT_SOURCE_DIR}/resources/rt_monitor.ico")
configure_file(resources/rt_monitor.rc.in "${CMAKE_CURRENT_BINARY_DIR}/rt_monitor.rc" @ONLY)
set(CMAKE_AUTORCC ON)
add_executable(RT_Monitor WIN32 src/main.cpp ${RTM_UI_SOURCES}
    resources/rt_monitor.qrc "${CMAKE_CURRENT_BINARY_DIR}/rt_monitor.rc")
target_link_libraries(RT_Monitor PRIVATE rtm_core Qt6::Widgets)

# --- translations ---------------------------------------------------------------
# English is the source language of the code. Each .ts below is built into a .qm and embedded as
# :/i18n/rt_monitor_<code>.qm (see src/ui/language.cpp for the list shown in the selector).
# After changing texts in the code, refresh the .ts files with:
#   cmake --build build --target update_translations
set(RTM_TS_FILES
    translations/rt_monitor_de.ts
    translations/rt_monitor_es.ts
    translations/rt_monitor_fr.ts
    translations/rt_monitor_it.ts
    translations/rt_monitor_ja.ts
    translations/rt_monitor_ko.ts
    translations/rt_monitor_pt_BR.ts
    translations/rt_monitor_ru.ts
    translations/rt_monitor_tr.ts
    translations/rt_monitor_zh_CN.ts
)
# Qt 6.2's qt6_add_lupdate() drops its SOURCES argument: lupdate reads the whole src folder instead.
add_custom_target(update_translations
    COMMAND Qt6::lupdate src -ts ${RTM_TS_FILES} -no-obsolete -locations none
    WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
    VERBATIM)
qt6_add_lrelease(RT_Monitor TS_FILES ${RTM_TS_FILES} QM_FILES_OUTPUT_VARIABLE RTM_QM_FILES)
qt6_add_resources(RT_Monitor "rt_monitor_translations"
    PREFIX "/i18n" BASE "${CMAKE_CURRENT_BINARY_DIR}" FILES ${RTM_QM_FILES})

# --- tests ----------------------------------------------------------------------
enable_testing()

add_executable(test_core tests/test_core.cpp)
target_link_libraries(test_core PRIVATE rtm_core Qt6::Test)
target_compile_definitions(test_core PRIVATE FIXTURES_DIR="${CMAKE_CURRENT_SOURCE_DIR}/tests/fixtures")
add_test(NAME test_core COMMAND test_core)

add_executable(test_ui tests/test_ui.cpp ${RTM_UI_SOURCES})
target_link_libraries(test_ui PRIVATE rtm_core Qt6::Widgets Qt6::Test)
qt6_add_resources(test_ui "test_ui_translations"
    PREFIX "/i18n" BASE "${CMAKE_CURRENT_BINARY_DIR}" FILES ${RTM_QM_FILES})
add_dependencies(test_ui RT_Monitor_lrelease)
target_compile_definitions(test_ui PRIVATE FIXTURES_DIR="${CMAKE_CURRENT_SOURCE_DIR}/tests/fixtures")
add_test(NAME test_ui COMMAND test_ui -platform offscreen)

# Prints every variable of an ELF as text (development tool, not shipped).
add_executable(elfdump tests/elfdump.cpp)
target_link_libraries(elfdump PRIVATE rtm_core)
