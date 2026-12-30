cmake_minimum_required(VERSION 3.21.1)

# Lets `npm run build` re-run CMake for the WASM build without the emsdk environment
if(DEFINED EMSDK_DIR)
    set(ENV{EMSDK} "${EMSDK_DIR}")
endif()

project(NEROApp LANGUAGES CXX C)

# Use ccache when available so rebuilds reuse cached objects (-DNERO_USE_CCACHE=OFF to disable)
option(NERO_USE_CCACHE "Use ccache to speed up rebuilds" ON)
find_program(CCACHE_PROGRAM ccache)
if(NERO_USE_CCACHE AND CCACHE_PROGRAM)
    message(STATUS "Using ccache: ${CCACHE_PROGRAM}")
    set(CMAKE_C_COMPILER_LAUNCHER ${CCACHE_PROGRAM})
    set(CMAKE_CXX_COMPILER_LAUNCHER ${CCACHE_PROGRAM})
endif()

# Find Qt6 first before version checks
find_package(Qt6 REQUIRED COMPONENTS Core Gui Qml Quick Network Protobuf)

qt_standard_project_setup(REQUIRES 6.12)

# ============================================================
# DOOM Integration — doomgeneric engine
# Source: https://github.com/ozkl/doomgeneric
#
# Strategy: Check for a local copy in third_party/ first. If none
# exists, use FetchContent to auto-download from GitHub.
# This ensures offline builds work if someone has cloned the repo
# manually, while still being zero-friction for fresh clones.
# ============================================================
set(DOOMGENERIC_LOCAL_DIR ${CMAKE_CURRENT_SOURCE_DIR}/src/third_party/doomgeneric/doomgeneric)

if(EXISTS ${DOOMGENERIC_LOCAL_DIR}/doomgeneric.h)
    # Local copy found — use it directly, skip download
    set(DOOMGENERIC_DIR ${DOOMGENERIC_LOCAL_DIR})
    message(STATUS "DOOM: Using local source at ${DOOMGENERIC_DIR}")
else()
    # No local copy — download via FetchContent
    message(STATUS "DOOM: No local source found, downloading via FetchContent...")
    include(FetchContent)
    FetchContent_Declare(
        doomgeneric
        GIT_REPOSITORY https://github.com/ozkl/doomgeneric.git
        GIT_SHALLOW TRUE
    )
    FetchContent_MakeAvailable(doomgeneric)
    set(DOOMGENERIC_DIR ${doomgeneric_SOURCE_DIR}/doomgeneric)
    message(STATUS "DOOM: Downloaded to ${DOOMGENERIC_DIR}")
endif()

file(GLOB DOOM_SOURCES ${DOOMGENERIC_DIR}/*.c)

# Remove ALL platform backends (doomgeneric_*.c) — we provide our own in doomcontroller.cpp
# The core engine file is doomgeneric.c (no underscore suffix) so it is kept
list(FILTER DOOM_SOURCES EXCLUDE REGEX "doomgeneric_[a-z].*\\.c$")

# Remove SDL and Allegro sound/music backends — we don't have those libraries
list(FILTER DOOM_SOURCES EXCLUDE REGEX "i_sdl.*\\.c$")
list(FILTER DOOM_SOURCES EXCLUDE REGEX "i_allegro.*\\.c$")

# Remove i_video.c — it opens /dev/fb0 directly which conflicts with Qt's EGLFS
# on the Raspberry Pi. We provide all required video symbols in doomcontroller.cpp.
list(FILTER DOOM_SOURCES EXCLUDE REGEX "i_video\\.c$")

# Suppress warnings in third-party DOOM code (unmodified upstream C from the 90s)
set_source_files_properties(${DOOM_SOURCES} PROPERTIES COMPILE_FLAGS "-w")

# ============================================================

# Consolidate all sources in one place
set(PROJECT_SOURCES
    # Headers - Constants
    src/constants/fault_names.h
    src/constants/fault_statuses.h
    src/constants/vcu_state_labels.h

    # Headers - Controllers
    src/controllers/chargingcontroller.h
    src/controllers/homecontroller.h
    src/controllers/offviewcontroller.h
    src/controllers/endurancecontroller.h
    src/controllers/headercontroller.h
    src/controllers/buttoncontroller.h
    src/controllers/vcu.h
    src/controllers/buttons.h
    src/controllers/flappybirdcontroller.h
    src/controllers/speedcontroller.h
    src/controllers/snakecontroller.h
    src/controllers/game2048controller.h
    src/controllers/doomcontroller.h

    # Headers - Models
    src/models/model.h
    src/models/raspberry_model.h

    # Headers - Debug Mode
    src/modes/debug_mode/debug_utils.h

    # Headers - Utils
    src/utils/data_type_names.h
    src/utils/server_data.h
    src/utils/attributestatus.h
    src/utils/descriptioninfo.h
    src/utils/high_scores.h

    # Implementation - Controllers
    src/controllers/endurancecontroller.cpp
    src/controllers/chargingcontroller.cpp
    src/controllers/homecontroller.cpp
    src/controllers/headercontroller.cpp
    src/controllers/offviewcontroller.cpp
    src/controllers/buttoncontroller.cpp
    src/controllers/vcu.cpp
    src/controllers/buttons.cpp
    src/controllers/flappybirdcontroller.cpp
    src/controllers/speedcontroller.cpp
    src/controllers/snakecontroller.cpp
    src/controllers/game2048controller.cpp
    src/controllers/doomcontroller.cpp

    # Implementation - Models
    src/models/model.cpp
    src/models/raspberry_model.cpp

    # Implementation - Debug Mode
    src/modes/debug_mode/debug_utils.cpp

    # Implementation - Utils
    src/utils/server_data.cpp
    src/utils/descriptioninfo.cpp
)

set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOMOC ON)

# The C++ objects and the DOOM engine go in a static library named after their QML module, Main, so
# the pages can depend on it and a test can link it without the app
qt_add_library(Main STATIC ${PROJECT_SOURCES} ${DOOM_SOURCES})
qt_add_executable(NEROApp src/main.cpp src/utils/wasm_bridge.cpp application.qrc)
target_link_libraries(NEROApp PRIVATE Main Mainplugin)

# Add doomgeneric headers to include path
target_include_directories(Main PRIVATE ${DOOMGENERIC_DIR})

# QML type registration includes QML_ELEMENT headers by file name
target_include_directories(Main PUBLIC src/controllers)

# Add protobuf
qt_add_protobuf(Main
    PROTO_FILES
    src/proto/serverdata/serverdata.proto
)

# Link libraries
target_link_libraries(Main PUBLIC
    Qt6::Core
    Qt6::Gui
    Qt6::Qml
    Qt6::Network
    Qt6::Quick
    Qt6::Protobuf
)

# The dev-only WASM build has no broker; Playwright feeds the model through utils/wasm_bridge.cpp
if(EMSCRIPTEN)
    configure_file(../playwright/index.html index.html COPYONLY)
else()
    find_package(Qt6 REQUIRED COMPONENTS Mqtt)
    target_sources(Main PRIVATE src/models/mqtt_client.h src/models/mqtt_client.cpp)
    target_link_libraries(Main PUBLIC Qt6::Mqtt)
endif()

set(CMAKE_OBJECT_PATH_MAX 500)

# Copy WAD file to build directory if it exists
if(EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/resources/doom/DOOM1.WAD)
    file(COPY ${CMAKE_CURRENT_SOURCE_DIR}/resources/doom/DOOM1.WAD
         DESTINATION ${CMAKE_CURRENT_BINARY_DIR})
    message(STATUS "DOOM: WAD file copied to build directory")
endif()

# One import root for every QML module, so qmlcachegen resolves a page's import of another module
set(QT_QML_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/qml")

# include the qml config
include(${CMAKE_CURRENT_SOURCE_DIR}/qmlmodules)
include(${CMAKE_CURRENT_SOURCE_DIR}/qmlcomponents)
include(${CMAKE_CURRENT_SOURCE_DIR}/insight)

# tst_main feeds the Main library's objects with no app, broker or window; it builds wherever
# Qt Test is installed, which a car image may leave out
find_package(Qt6 QUIET OPTIONAL_COMPONENTS Test)
if(TARGET Qt6::Test AND NOT EMSCRIPTEN)
    enable_testing()
    qt_add_executable(tst_main tests/tst_main.cpp)
    target_link_libraries(tst_main PRIVATE Main Qt6::Test)
    add_test(NAME tst_main COMMAND tst_main)
endif()

# Installation
include(GNUInstallDirs)
install(TARGETS NEROApp
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

# Install WAD file alongside the binary on the target (Odysseus/Pi)
# This ensures DOOM1.WAD ends up in the same directory as NEROApp,
# where DoomController::applicationDirPath() will find it at runtime.
if(EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/resources/doom/DOOM1.WAD)
    install(FILES ${CMAKE_CURRENT_SOURCE_DIR}/resources/doom/DOOM1.WAD
            DESTINATION ${CMAKE_INSTALL_BINDIR})
endif()
