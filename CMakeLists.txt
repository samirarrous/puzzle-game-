link_directories(${CMAKE_SOURCE_DIR})
cmake_minimum_required(VERSION 3.3)
project(game_text)
include(CTest)

enable_testing() 


add_executable(game_test_isidali game_test_isidali.c)
add_executable(game_test_saarous game_test_saarous.c)
add_executable(game_test_mamontet game_test_mamontet.c)
target_link_libraries(game_test_isidali libgame.a)
target_link_libraries(game_test_saarous libgame.a)
add_test(test_mamontet_dummy ./game_test_mamontet dummy)
add_test(test_isidali_dummy ./game_test_isidali dummy)
add_test(test_saarous_dummy ./game_test_saarous dummy) #test

set(CMAKE_C_FLAGS "-std=c99 -g -Wall")
add_executable(game_text game_text.c)
target_link_libraries(game_text libgame.a)
add_custom_target(delete_all_temp_files
    COMMAND ${CMAKE_COMMAND} -E remove_directory ${CMAKE_BINARY_DIR}/CMakeFiles
    COMMAND ${CMAKE_COMMAND} -E remove -f
        ${CMAKE_BINARY_DIR}/CMakeCache.txt
        ${CMAKE_BINARY_DIR}/cmake_install.cmake
        ${CMAKE_BINARY_DIR}/Makefile
    COMMENT "Suppression de tous les fichiers temporaires"
)

add_custom_command(TARGET game_text POST_BUILD
    COMMAND ${CMAKE_COMMAND} --build . --target delete_all_temp_files
 COMMENT "Suppression des fichiers temporaires après 'make'."
)