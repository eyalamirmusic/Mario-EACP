cmake_minimum_required(VERSION 3.31)

project(uMario LANGUAGES C CXX)

list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/CMake")

include(CPM)

find_package(eacp REQUIRED)
find_package(EADataStructures REQUIRED)

find_package(SDL2 CONFIG REQUIRED)
find_package(SDL2_image CONFIG REQUIRED)
find_package(SDL2_mixer CONFIG REQUIRED)

file(GLOB uMario_SOURCES CONFIGURE_DEPENDS src/*.cpp src/*.h)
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
    SDL2::SDL2
    SDL2_image::SDL2_image
    SDL2_mixer::SDL2_mixer)

if(TARGET SDL2::SDL2main)
    target_link_libraries(uMario PRIVATE SDL2::SDL2main)
endif()

if(MSVC)
    target_compile_options(uMario PRIVATE /W4)
else()
    target_compile_options(uMario PRIVATE -Wall -Wextra
        -Wsuggest-override -Wnon-virtual-dtor)
endif()
