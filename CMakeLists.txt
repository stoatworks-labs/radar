cmake_minimum_required(VERSION 3.15)

project(Radar
    VERSION 0.3.1
    LANGUAGES CXX
)

# ---------------------------------------------------------------------------
# Universal build by default so the plugin loads in both native Apple Silicon
# and Intel builds of Resolume. Override with -DCMAKE_OSX_ARCHITECTURES=arm64
# for a faster single-arch dev build.
#
# This must sit immediately after project() and before any target is defined.
# CMake latches the architecture list when the first target is created, and
# setting it later is silently ignored -- you get an arm64-only binary that the
# build log calls a success. Verify with `lipo`, never with the log.
# ---------------------------------------------------------------------------
if(APPLE AND NOT CMAKE_OSX_ARCHITECTURES)
    set(CMAKE_OSX_ARCHITECTURES "arm64;x86_64" CACHE STRING "" FORCE)
endif()

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Apple deprecated the whole OpenGL API in 10.14 and Resolume's plugin interface
# is still OpenGL, so every SDK call warns. Silencing it is not ignoring a
# problem -- there is no alternative API to move to here.
if(APPLE)
    add_compile_definitions(GL_SILENCE_DEPRECATION)
endif()

if(MSVC)
    add_compile_options(/utf-8)
    add_compile_definitions(NOMINMAX)
endif()

option(RADAR_BUILD_TOOLS "Build the offline render and measurement harness" ON)

# ---------------------------------------------------------------------------
# The Resolume FFGL SDK, as a git submodule under external/.
# ---------------------------------------------------------------------------
if(NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/external/ffgl/CMakeLists.txt")
    message(FATAL_ERROR
        "FFGL SDK not found. Run: git submodule update --init --recursive")
endif()

set(FFGL_BUILD_EXAMPLE_PLUGINS OFF CACHE BOOL "" FORCE)
add_subdirectory(external/ffgl EXCLUDE_FROM_ALL)

# ---------------------------------------------------------------------------
# Everything both plugins are, as an OBJECT library so both bundles and the
# offline harness are built from exactly the same code.
#
# OBJECT and not STATIC on purpose. CFFGLPluginInfo registers itself from a
# file-scope constructor in PluginEntry.cpp and nothing ever references that
# object by name, so in an archive the linker is entitled to drop the whole
# translation unit -- and the result is a bundle that loads, exports plugMain,
# and reports that it contains no plugins.
# ---------------------------------------------------------------------------
add_library(radar_core OBJECT
    source/Diag.h
    source/Diag.cpp
    source/Controls.h
    source/Controls.cpp
    source/Sweep.h
    source/World.h
    source/World.cpp
    source/Swarm.h
    source/Swarm.cpp
    source/SpriteImage.h
    source/SpriteImage.cpp
    source/Audio.h
    source/Audio.cpp
    source/PassBuffer.h
    source/PassBuffer.cpp
    source/GLState.h
    source/Shaders.h
    source/Shaders.cpp
    source/Radar.h
    source/Radar.cpp
    source/ArenaPresets.h
    source/ArenaPresets.cpp
)

target_include_directories(radar_core PUBLIC source)
# stb_image (v2.30, the fleet's copy: shunt, flipbook, gridiron, polyhedral),
# compiled into SpriteImage.cpp alone. PRIVATE: nothing else sees it.
target_include_directories(radar_core PRIVATE external/stb)
target_link_libraries(radar_core PUBLIC ffgl::sdk)
target_compile_definitions(radar_core PUBLIC RADAR_VERSION="${PROJECT_VERSION}")
set_target_properties(radar_core PROPERTIES POSITION_INDEPENDENT_CODE ON)

# Arena-native presets (presets/arena/**.xml, built by arena_presets.py),
# written into Resolume's preset folder on first load under a ledger keyed by
# RA01. See source/ArenaPresets.h.
# Anywhere but Resolume it writes nothing.
include(cmake/ArenaPresets.cmake)
arena_presets_embed(radar_core "${CMAKE_CURRENT_SOURCE_DIR}/presets/arena" RA01)

# On Windows/Linux the SDK headers we include pull in <GL/glew.h>. The SDK links
# GLEW privately, so consumers need it too for the include path (and for the
# GLEW_STATIC define the static vcpkg triplet propagates). macOS uses the system
# OpenGL framework and needs none of this.
if(NOT APPLE)
    find_package(GLEW REQUIRED)
    target_link_libraries(radar_core PUBLIC GLEW::GLEW)
endif()

# ---------------------------------------------------------------------------
# The two plugins. FFGL resolves one plugMain per binary, so a source and an
# effect are two bundles -- not one bundle with two entries. SourcePlugin.cpp
# and EffectPlugin.cpp each carry their own CFFGLPluginInfo and are listed in
# their own MODULE target: in the shared library they would register both
# plugins into both bundles.
# ---------------------------------------------------------------------------
function(radar_add_plugin target entry bundle_name identifier)
    add_library(${target} MODULE ${entry})
    target_link_libraries(${target} PRIVATE radar_core)

    if(APPLE)
        set_target_properties(${target} PROPERTIES
            BUNDLE TRUE
            BUNDLE_EXTENSION "bundle"
            OUTPUT_NAME "${bundle_name}"
            MACOSX_BUNDLE_INFO_PLIST "${CMAKE_CURRENT_SOURCE_DIR}/cmake/Info.plist.in"
            MACOSX_BUNDLE_BUNDLE_NAME "${bundle_name}"
            MACOSX_BUNDLE_GUI_IDENTIFIER "${identifier}"
            MACOSX_BUNDLE_BUNDLE_VERSION "${PROJECT_VERSION}"
        )
        # FFGL hosts resolve plugMain by symbol name, so keep default visibility.
        target_link_libraries(${target} PRIVATE
            "-framework OpenGL"
            "-framework Carbon"
            "-framework AppKit"
        )
    else()
        set_target_properties(${target} PROPERTIES OUTPUT_NAME "${bundle_name}")
    endif()
endfunction()

radar_add_plugin(RadarSource source/SourcePlugin.cpp
    "Radar" "com.stoatworks.ffgl.radar")
radar_add_plugin(RadarEffect source/EffectPlugin.cpp
    "Radar Over" "com.stoatworks.ffgl.radar.over")

# ---------------------------------------------------------------------------
# Offline harness. Whether a point target paints an arc as wide as the beam,
# a streak as long as the pulse, whether every bearing is painted once a
# rotation at any frame rate and whether the phosphor decays by its stated law
# are measurements, not matters of taste -- so this is where the plugin is
# verified rather than merely previewed.
# ---------------------------------------------------------------------------
if(RADAR_BUILD_TOOLS AND APPLE)
    add_executable(ratest tools/ratest/main.cpp)
    # zlib ships with the OS, which is why the PNG writer is fifty lines here
    # rather than a vendored dependency.
    target_link_libraries(ratest PRIVATE radar_core z
        "-framework OpenGL"
        "-framework AppKit"
    )
    # The sprite fixtures (radar#5): RATEST_FIXTURES in the environment
    # overrides it, for a harness run from a copy of the tree.
    target_compile_definitions(ratest PRIVATE
        RATEST_FIXTURES="${CMAKE_CURRENT_SOURCE_DIR}/tools/fixtures")
endif()

# ---------------------------------------------------------------------------
# `cmake --install` drops the bundle straight into the user's Resolume plugin
# folder. Override with -DCMAKE_INSTALL_PREFIX=...
# ---------------------------------------------------------------------------
if(APPLE AND NOT CMAKE_INSTALL_PREFIX_INITIALIZED_TO_DEFAULT)
    # honour an explicit prefix
elseif(APPLE)
    set(CMAKE_INSTALL_PREFIX "$ENV{HOME}/Documents/Resolume Arena/Extra Effects"
        CACHE PATH "" FORCE)
endif()

install(TARGETS RadarSource RadarEffect
    LIBRARY DESTINATION "."
    BUNDLE  DESTINATION "."
)
