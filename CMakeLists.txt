cmake_minimum_required(VERSION 3.15)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
project(Minesweeper LANGUAGES CXX)
set(EXECUTABLE_OUTPUT_PATH ${PROJECT_SOURCE_DIR}/bin)

set(SRC_LIST
    src/main.cpp
    src/core/board.cpp
    src/core/pos.cpp
    src/render/renderer.cpp
)

include_directories(include)

find_package(SDL3 REQUIRED)
find_package(SDL3_image REQUIRED)

add_executable(Minesweeper ${SRC_LIST})

target_link_libraries(Minesweeper PRIVATE
    SDL3::SDL3
    SDL3_image::SDL3_image
)