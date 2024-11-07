#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "game.h"
#include "game_aux.h"

//test
int test_dummy(char arg[]) {
    if (strcmp(arg, "dummy") == 0) {
        return 1;
    }
    return 0;
}

int test_game_get_piece_orientation() {
    game g = game_default();
    for (int i = 0; i < DEFAULT_SIZE; i++) {
        for (int j = 0; j < DEFAULT_SIZE; j++) {
            game_set_piece_orientation(g, i, j, NORTH);
            if (game_get_piece_orientation(g, i, j) != NORTH) {
                return 1;
            }
        }
    }
    for (int i = 0; i < DEFAULT_SIZE; i++) {
        for (int j = 0; j < DEFAULT_SIZE; j++) {
            game_set_piece_orientation(g, i, j, EAST);
            if (game_get_piece_orientation(g, i, j) != EAST) {
                return 1;
            }
        }
    }
    for (int i = 0; i < DEFAULT_SIZE; i++) {
        for (int j = 0; j < DEFAULT_SIZE; j++) {
            game_set_piece_orientation(g, i, j, SOUTH);
            if (game_get_piece_orientation(g, i, j) != SOUTH) {
                return 1;
            }
        }
    }
    for (int i = 0; i < DEFAULT_SIZE; i++) {
        for (int j = 0; j < DEFAULT_SIZE; j++) {
            game_set_piece_orientation(g, i, j, WEST);
            if (game_get_piece_orientation(g, i, j) != WEST) {
                return 1;
            }
        }
    }
    return 0;
}

int test_game_play_move(){
    game g = game_new_empty();
    for(int i = 0; i < DEFAULT_SIZE; i++){
        for(int j = 0; j < DEFAULT_SIZE; j++){
             game_set_piece_orientation(g, j, i, NORTH);
             game_play_move(g, j, i, 1);
                if(game_get_piece_orientation(g, j, i) != EAST){
                    return 1;
                }
        }

      }
    return 0;
}  

int test_game_get_piece_shape(){
    game g = game_default();
    for(int i = 0; i < DEFAULT_SIZE; i++){
        for(int j = 0; j < DEFAULT_SIZE; j++){
            game_set_piece_shape(g, j, i, CORNER);
            if(game_get_piece_shape(g, j, i) != CORNER){
                return 1;
            }
        }
    }
    return 0;
}
int test_game_won(){
    game g = game_default_solution();
    game_print(g);
    if(game_won(g) == false){
        return 1;
    }
    g= game_default();
    if(game_won(g) == true){
        return 1;
    }
    return 0;
}
int test_game_reset_orientation(){
    game g =game_default();
    game_reset_orientation(g);
    for (int i = 0; i < DEFAULT_SIZE; i++){
        for(int j = 0; j < DEFAULT_SIZE; j++){
            if(game_get_piece_orientation(g, j, i) != NORTH){
                return 1;
            }
        }
    } 
    return 0;
}
int test_game_shuffle_orientation() {
    game g = game_default();
    if (g == NULL) {
        return EXIT_FAILURE;
    }
    direction old_orientations[DEFAULT_SIZE][DEFAULT_SIZE];
    for (uint i = 0; i < DEFAULT_SIZE; i++) {
        for (uint j = 0; j < DEFAULT_SIZE; j++) {
            old_orientations[i][j] = game_get_piece_orientation(g, i, j);
        }
    }

    game_shuffle_orientation(g);

   
    bool isNewOrientation = false;
    for (uint i = 0; i < DEFAULT_SIZE && !isNewOrientation; i++) {
        for (uint j = 0; j < DEFAULT_SIZE; j++) {
            if (game_get_piece_orientation(g, i, j) != old_orientations[i][j]) {
                isNewOrientation= true;
                break;
            }
        }
    }

    game_delete(g);

    if (isNewOrientation) {
        return EXIT_SUCCESS;
    } else {
        return EXIT_FAILURE;
    }
}
int test_game_print(){
    game g = game_new_empty();
    game_print(g);
    return 0;
}

int main(int argc, char *argv[]) {
    fprintf(stderr, "=> Start test \"%s\"\n", argv[1]);
    bool ok = false;

    if (strcmp(argv[1], "dummy") == 0) {
        ok = test_dummy(argv[1]);
    } else if (strcmp(argv[1], "test_game_get_piece_orientation") == 0) {
        ok = test_game_get_piece_orientation() == 0;
    } else if (strcmp(argv[1], "test_game_play_move") == 0) {
        ok = test_game_play_move() == 0;
    } else if (strcmp(argv[1], "test_game_get_piece_shape") == 0) {
        ok = test_game_get_piece_shape() == 0;
    } else if (strcmp(argv[1], "test_game_won") == 0) {
        ok = test_game_won() == 0;
    } else if (strcmp(argv[1], "test_game_reset_orientation") == 0) {
        ok = test_game_reset_orientation() == 0;
    } else if (strcmp(argv[1], "test_game_shuffle_orientation") == 0) {
        ok = test_game_shuffle_orientation() == 0;
    } else if (strcmp(argv[1], "test_game_print") == 0) {
        ok = test_game_print() == 0;
    } else {
        fprintf(stderr, "Error: test \"%s\" not found!\n", argv[1]);
        exit(EXIT_FAILURE);
    }

    if (ok) {
        fprintf(stderr, "Test \"%s\" finished: SUCCESS\n", argv[1]);
        return EXIT_SUCCESS;
    } else {
        fprintf(stderr, "Test \"%s\" finished: FAILURE\n", argv[1]);
        return EXIT_FAILURE;
    }
}


