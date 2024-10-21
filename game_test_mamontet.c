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
    game_set_piece_orientation(g, 0, 0, NORTH);
    direction o = game_get_piece_orientation(g, 0, 0);
    if (o == NORTH) {
        return 1; 
    }
    return 0;  
}
int test_game_play_move(){
game g = game_default();
direction o = game_get_piece_orientation(g, 0, 0);
game_play_move(g, 0, 0, 1);
if(game_get_piece_orientation(g, 0, 0) == (o + 1) % 4){
    return 0;
}
  return 1;
}
int test_game_get_piece_shape(){
    game g = game_default();
   if(game_get_piece_shape(g, 0, 0) == 3){
       return 0;
   }
   return 1;
}
int test_game_won(){
    game g = game_default();
    if(game_is_over(g) == false){
        return 0;
    }
    return 1;
}
int test_game_reset_orientation(){
    game g = game_default();
    game_set_piece_orientation(g, 0, 0, NORTH);
    game_reset(g);
    if(game_get_piece_orientation(g, 0, 0) == 0){
        return 0;
    }
    return 1;
}
int test_game_shuffle_orientation(){
    game g = game_default();
    direction o = game_get_piece_orientation(g, 0, 0);
    game_shuffle(g);
    if(game_get_piece_orientation(g, 0, 0) != o){
        return 0;
    }
    return 1;
}
int testgame_print(){
    game g = game_default();
    game_print(g);
    return 0;
}

int main(int argc, char *argv[]) {
    if (argc > 1) {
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
    else if(strcmp(argv[1], "testgame_print") == 0){
        testgame_print();
    }
    else {
        printf("No argument provided.\n");
    }

    return 0;
}
}
