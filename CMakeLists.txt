link_directories(${CMAKE_SOURCE_DIR})
cmake_minimum_required(VERSION 3.3)
project(game_text C)
include(CTest)
enable_testing() 

set(CMAKE_C_FLAGS "-std=c99 -g -Wall")

add_executable(game_text game.c game_aux.c)
