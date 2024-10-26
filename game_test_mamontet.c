#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "game.h"
#include "game_aux.h"


int test_dummy(char arg[]) {
    if (strcmp(arg, "dummy") == 0) {
        return 1;
    }
    return 0;
}

int test_game_get_piece_orientation() {
    game g = game_default(); 
    for(int i = 0; i < DEFAULT_SIZE; i++){
        for (int j = 0; j < DEFAULT_SIZE; j++){ 
        game_play_move(g, j, i, 1);
        if(game_get_piece_orientation(g, j, i) != 1){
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
    game g = game_new_empty();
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
    game g =game_new_empty();
    for (int i = 0; i < DEFAULT_SIZE; i++){
        for(int j = 0; j < DEFAULT_SIZE; j++){
            game_set_piece_orientation(g, j, i, NORTH);
            game_play_move(g, j, i, 1);
            game_reset_orientation(g);
            if(game_get_piece_orientation(g, j, i) != NORTH){
                return 1;
            }
        }
    } 
    return 0;
}
int test_game_shuffle_orientation(){
    game g = game_new_empty();
    for(int i = 0; i < DEFAULT_SIZE; i++){
        for(int j = 0; j < DEFAULT_SIZE; j++){
            game_set_piece_orientation(g, j, i, NORTH);
        }
    }
    game_shuffle_orientation(g);
    for(int i = 0; i < DEFAULT_SIZE; i++){
        for(int j = 0; j < DEFAULT_SIZE; j++){
            if(game_get_piece_orientation(g, j, i) == NORTH){
                return 1;
            }
        }
    }
    return 0;
}
int test_game_print(){
    game g = game_new_empty();
    game_print(g);
    return 0;
}

int main(int argc, char *argv[]) {
    
        if (strcmp(argv[1], "dummy") == 0) {
            test_dummy(argv[1]);
        } else if (strcmp(argv[1], "test_game_get_piece_orientation") == 0) {
            test_game_get_piece_orientation();
        }
         else if (strcmp (argv[1], "test_game_play_move") == 0){
           test_game_play_move();
    } 
    else if (strcmp (argv[1], "test_game_get_piece_shape") == 0){
        test_game_get_piece_shape();
    }
    else if(strcmp(argv[1], "test_game_won") == 0){
        test_game_won();
    }
    else if(strcmp(argv[1], "test_game_reset_orientation") == 0){
        test_game_reset_orientation();
    }
    else if(strcmp(argv[1], "test_game_shuffle_orientation") == 0){
        test_game_shuffle_orientation();
    }
    else if(strcmp(argv[1], "test_game_print") == 0){
        test_game_print();
    }
    else {
        printf("No argument provided.\n");
    }

    return 0;
}

