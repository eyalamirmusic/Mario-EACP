cmake_minimum_required(VERSION 3.31)

project(uMario LANGUAGES C CXX)

list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/CMake")

include(CPM)

find_package(eacp REQUIRED)
find_package(EADataStructures REQUIRED)

# SDL remains for audio only (SDL_mixer); EACP drives window, input and
# rendering.
find_package(SDL2 CONFIG REQUIRED)
find_package(SDL2_mixer CONFIG REQUIRED)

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
    eacp-gpu
    SDL2::SDL2
    SDL2_mixer::SDL2_mixer)

# eacp::Apps::run owns main(); SDL2main must not hijack it on Windows
target_compile_definitions(uMario PRIVATE SDL_MAIN_HANDLED)

if(MSVC)
    target_compile_options(uMario PRIVATE /W4)
else()
    target_compile_options(uMario PRIVATE -Wall -Wextra
        -Wsuggest-override -Wnon-virtual-dtor)
endif()

# Eyeball testbed for the EACP sprite renderer; stays useful after the cutover
# as an isolated rendering sandbox.
add_executable(MarioGfxDemo
        Demo/Main.cpp
        src/Gpu/GameTexture.cpp
        src/Gpu/GameTexture.h
        src/Gpu/SpriteRenderer.cpp
        src/Gpu/SpriteRenderer.h)

target_compile_features(MarioGfxDemo PRIVATE cxx_std_20)
target_include_directories(MarioGfxDemo PRIVATE src)

res_embed_add(MarioGfxDemo
        DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/assets/images"
        BASE_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/assets/images"
        NAMESPACE Images
        CATEGORY Images)

target_link_libraries(MarioGfxDemo PRIVATE eacp-gpu)
