cmake_minimum_required(VERSION 3.31)

project(uMario LANGUAGES C CXX)

list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/CMake")

include(CPM)

# The wasm preset sets UMARIO_WEB; Emscripten's toolchain comes from emcmake.
if(UMARIO_WEB AND NOT EMSCRIPTEN)
    message(FATAL_ERROR "The wasm preset is configured through Emscripten: "
            "run `emcmake cmake --preset wasm` with emsdk (or Homebrew's "
            "emscripten) on PATH.")
endif()

# The web (Emscripten) throws wasm's own exceptions, and every object in a link
# has to be compiled with them, the fetched dependencies included - so this comes
# before any of them is added. eacp and MakeASound set the same for their own
# subtrees only.
if(EMSCRIPTEN)
    add_compile_options(-fwasm-exceptions)
    add_link_options(-fwasm-exceptions)
endif()

# eacp first: MakeASound depends on eacp too, and CPM dedupes by package name,
# so this is the one copy both use.
find_package(eacp REQUIRED)

# Audio: the device library and MSampler, the game sample player.
find_package(MakeASound REQUIRED)

file(GLOB uMario_SOURCES CONFIGURE_DEPENDS
        src/*.cpp src/*.h
        src/Gpu/*.cpp src/Gpu/*.h)
add_executable(uMario ${uMario_SOURCES})

target_compile_features(uMario PRIVATE cxx_std_20)

res_embed_add(uMario
        DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/assets/images"
        BASE_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/assets/images"
        NAMESPACE Images
        CATEGORY Images)

res_embed_add(uMario
        DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/assets/sounds"
        NAMESPACE Sounds
        CATEGORY Sounds)

target_link_libraries(uMario PRIVATE
    ea_data_structures
    eacp-sprites
    MakeASound::MSamplerPlayer)

# The touch controls show where the primary pointer is a finger; this shows
# them everywhere, driven by the mouse on a desktop, to try them out.
option(UMARIO_FORCE_TOUCH_CONTROLS "Show the on-screen touch controls on every platform" OFF)

if(UMARIO_FORCE_TOUCH_CONTROLS)
    target_compile_definitions(uMario PRIVATE UMARIO_FORCE_TOUCH_CONTROLS)
endif()

if(MSVC)
    target_compile_options(uMario PRIVATE /W4)
else()
    target_compile_options(uMario PRIVATE -Wall -Wextra
        -Wshadow -Wimplicit-fallthrough)
endif()

# The web build: uMario.js (the wasm embedded in it, as eacp links every web app
# single-file by default) with eacp's own uMario.html beside it, and the page the
# site deploys - web/index.html, the game's own shell - laid out with the script
# in <build>/site, ready for any static host (eacp's Docs/Web.md, "The host page").
# The images and sounds need no packaging: res_embed_add compiles them in.
if(EMSCRIPTEN)
    eacp_web_executable(uMario
            DESCRIPTION "Lukasz Jakowski's uMario on EACP and MakeASound.")

    set(uMario_SITE_DIR "${CMAKE_BINARY_DIR}/site")
    set(uMario_SITE_COMMANDS
            COMMAND ${CMAKE_COMMAND} -E make_directory "${uMario_SITE_DIR}"
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
                    "${CMAKE_CURRENT_SOURCE_DIR}/web/index.html"
                    "$<TARGET_FILE:uMario>"
                    "${uMario_SITE_DIR}")

    if(NOT EACP_WEB_SINGLE_FILE)
        list(APPEND uMario_SITE_COMMANDS
                COMMAND ${CMAKE_COMMAND} -E copy_if_different
                        "$<TARGET_FILE_DIR:uMario>/$<TARGET_FILE_BASE_NAME:uMario>.wasm"
                        "${uMario_SITE_DIR}")
    endif()

    add_custom_target(uMario-site ALL
            ${uMario_SITE_COMMANDS}
            DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/web/index.html"
            COMMENT "Laying out the web site in ${uMario_SITE_DIR}"
            VERBATIM)
    add_dependencies(uMario-site uMario)
endif()

# Eyeball testbed for the EACP sprite renderer; stays useful after the cutover
# as an isolated rendering sandbox. Desktop only: the web build is the game.
if(NOT EMSCRIPTEN)
    add_executable(MarioGfxDemo
            Demo/Main.cpp
            src/Renderer.cpp
            src/Renderer.h
            src/Gpu/GameTexture.cpp
            src/Gpu/GameTexture.h)

    target_compile_features(MarioGfxDemo PRIVATE cxx_std_20)
    target_include_directories(MarioGfxDemo PRIVATE src)

    res_embed_add(MarioGfxDemo
            DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/assets/images"
            BASE_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/assets/images"
            NAMESPACE Images
            CATEGORY Images)

    target_link_libraries(MarioGfxDemo PRIVATE eacp-sprites)
endif()
