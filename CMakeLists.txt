cmake_minimum_required(VERSION 3.14)
project(sdl2_buttons_input)


add_executable(sdl2_app main.cpp)


set(SDL2_INCLUDE_DIR "${CMAKE_SOURCE_DIR}/sdl2/include/SDL2")
set(SDL2_INCLUDE_DIR1 "${CMAKE_SOURCE_DIR}/sdl2/include-config-/SDL2")
set(SDL2_LIBRARY      "${CMAKE_SOURCE_DIR}/sdl2/lib/libSDL2-2.0.so")  # или .so, как у вас


include_directories(${SDL2_INCLUDE_DIR})
include_directories(${SDL2_INCLUDE_DIR1})


target_link_libraries(sdl2_app ${SDL2_LIBRARY})