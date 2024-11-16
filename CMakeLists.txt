ink_directories(${CMAKE_SOURCE_DIR})
cmake_minimum_required(VERSION 3.3)
project(game_text C)
include(CTest)
enable_testing() 

set(CMAKE_C_FLAGS "-std=c99 -g -Wall")

add_library(game STATIC game.c game_aux.c)

add_executable(game_text game_text.c game.c game_aux.c)
add_executable(game_test_isidali game_test_isidali.c game.c game_aux.c)
add_executable(game_test_saarous game_test_saarous.c game.c game_aux.c)
add_executable(game_test_mamontet game_test_mamontet.c game.c game_aux.c)

target_link_libraries(game_test_isidali game)
target_link_libraries(game_test_saarous game)
target_link_libraries(game_test_mamontet game)
target_link_libraries(game_text game)

add_test(test_mamontet_dummy ./game_test_mamontet dummy)
add_test(test_mamontet_get_piece_orientation ./game_test_mamontet test_game_get_piece_orientation)
add_test(test_mamontet_play_move ./game_test_mamontet test_game_play_move)
add_test(test_mamontet_get_piece_shape ./game_test_mamontet test_game_get_piece_shape)
add_test(test_mamontet_game_won ./game_test_mamontet test_game_won)
add_test(test_mamontet_game_shuffle ./game_test_mamontet test_game_shuffle_orientation)
add_test(test_mamontet_reset_orientation ./game_test_mamontet test_game_reset_orientation)
add_test(test_mamontet_game_print ./game_test_mamontet test_game_print)

add_test(test_isidali_dummy ./game_test_isidali dummy)
add_test(test_isidali_game_new_empty ./game_test_isidali game_new_empty)
add_test(test_isidali_game_copy ./game_test_isidali game_copy)
add_test(test_isidali_game_new ./game_test_isidali game_new)
add_test(test_isidali_game_equal ./game_test_isidali game_equal)
add_test(test_isidali_game_delete ./game_test_isidali game_delete)
add_test(test_isidali_game_set_piece_shape ./game_test_isidali game_set_piece_shape)
add_test(test_isidali_game_set_piece_orientation ./game_test_isidali game_set_piece_orientation)


add_test(test_saarous_dummy ./game_test_saarous dummy)
add_test(test_saarous_is_connected ./game_test_saarous is_connected)
add_test(test_saarous_default ./game_test_saarous default)
add_test(test_saarous_default_solution ./game_test_saarous default_solution)
add_test(test_saarous_is_well_peired ./game_test_saarous is_well_paired)
add_test(test_saarous_check_edge ./game_test_saarous check_edge)
add_test(test_saarous_get_ajacent_square ./game_test_saarous get_ajacent_square)
add_test(test_saarous_has_half_edge ./game_test_saarous has_half_edge)



