cmake_minimum_required(VERSION 3.16)

# The version below is the release folder name: 04_Release\Qt\RT_Monitor_v<version>
project(RT_Monitor VERSION 0.2.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

if(NOT WIN32)
    message(FATAL_ERROR "RT Monitor yalnızca Windows için derlenir (WinUSB, HID, J-Link DLL).")
endif()

find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets Test)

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
add_executable(RT_Monitor WIN32
    src/main.cpp
    src/ui/main_window.h      src/ui/main_window.cpp
    src/ui/variable_tree.h    src/ui/variable_tree.cpp
    src/ui/watch_table.h      src/ui/watch_table.cpp
    src/ui/log_panel.h        src/ui/log_panel.cpp
    src/ui/plot_view.h        src/ui/plot_view.cpp
    src/ui/plot_panel.h       src/ui/plot_panel.cpp
    src/ui/theme.h            src/ui/theme.cpp
)
target_link_libraries(RT_Monitor PRIVATE rtm_core Qt6::Widgets)

# --- tests ----------------------------------------------------------------------
enable_testing()

add_executable(test_core tests/test_core.cpp)
target_link_libraries(test_core PRIVATE rtm_core Qt6::Test)
target_compile_definitions(test_core PRIVATE FIXTURES_DIR="${CMAKE_CURRENT_SOURCE_DIR}/tests/fixtures")
add_test(NAME test_core COMMAND test_core)

add_executable(test_ui
    tests/test_ui.cpp
    src/ui/main_window.cpp src/ui/variable_tree.cpp src/ui/watch_table.cpp src/ui/log_panel.cpp
    src/ui/plot_view.cpp src/ui/plot_panel.cpp src/ui/theme.cpp
)
target_link_libraries(test_ui PRIVATE rtm_core Qt6::Widgets Qt6::Test)
target_compile_definitions(test_ui PRIVATE FIXTURES_DIR="${CMAKE_CURRENT_SOURCE_DIR}/tests/fixtures")
add_test(NAME test_ui COMMAND test_ui -platform offscreen)

# Prints every variable of an ELF as text (development tool, not shipped).
add_executable(elfdump tests/elfdump.cpp)
target_link_libraries(elfdump PRIVATE rtm_core)
