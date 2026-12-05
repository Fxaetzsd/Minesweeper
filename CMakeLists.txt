cmake_minimum_required(VERSION 3.15)

project(Minesweeper, LANGUAGES CXX)

set(EXECUTABLE_OUTPUT_PATH ${PROJECT_SOURCE_DIR}/bin)

aux_source_directory(src SRC_LIST)

include_directories(include)

add_executable(Minesweeper ${SRC_LIST})