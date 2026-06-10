cmake_minimum_required(VERSION 3.25)

project(uMario LANGUAGES CXX)

find_package(SDL2 CONFIG REQUIRED)
find_package(SDL2_image CONFIG REQUIRED)
find_package(SDL2_mixer CONFIG REQUIRED)

file(GLOB uMario_SOURCES CONFIGURE_DEPENDS src/*.cpp src/*.h)
add_executable(uMario ${uMario_SOURCES})

target_compile_features(uMario PRIVATE cxx_std_17)

target_link_libraries(uMario PRIVATE
    SDL2::SDL2
    SDL2_image::SDL2_image
    SDL2_mixer::SDL2_mixer)

if(TARGET SDL2::SDL2main)
    target_link_libraries(uMario PRIVATE SDL2::SDL2main)
endif()

if(MSVC)
    target_compile_options(uMario PRIVATE /W4)
else()
    target_compile_options(uMario PRIVATE -Wall -Wextra)
endif()

# Make assets reachable from the build dir without duplicating them.
# Symlinks need elevated privileges on Windows, so copy there instead.
set(assets_link ${CMAKE_CURRENT_BINARY_DIR}/assets)
if(NOT EXISTS ${assets_link})
    if(CMAKE_HOST_WIN32)
        file(COPY ${CMAKE_CURRENT_SOURCE_DIR}/assets DESTINATION ${CMAKE_CURRENT_BINARY_DIR})
    else()
        file(CREATE_LINK ${CMAKE_CURRENT_SOURCE_DIR}/assets ${assets_link} SYMBOLIC)
    endif()
endif()
