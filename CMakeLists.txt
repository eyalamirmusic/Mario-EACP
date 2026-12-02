cmake_minimum_required(VERSION 3.31)

project(uMario LANGUAGES C CXX)

list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/CMake")

include(CPM)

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

if(MSVC)
    target_compile_options(uMario PRIVATE /W4)
else()
    target_compile_options(uMario PRIVATE -Wall -Wextra
        -Wshadow -Wimplicit-fallthrough)
endif()

# Eyeball testbed for the EACP sprite renderer; stays useful after the cutover
# as an isolated rendering sandbox.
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
