#include <stdbool.h>
#include <stdio.h>
#include "game_struct.h"
#include "game_aux.h"

void game_print(cgame g){
    for (int i = 0; i < DEFAULT_SIZE; i++){
        for(int j = 0; j < DEFAULT_SIZE; j++){
            printf("%d",game_get_piece_shape(g, j, i));
        }
        printf("\n");
    }
}

game game_default(void){
    game g = game_new_empty();
    for (int i = 0; i < DEFAULT_SIZE; i++){
        for(int j = 0; j < DEFAULT_SIZE; j++){
            game_set_piece_shape(g, j, i, EMPTY);
        }
    }
    game_set_piece_shape(g, 0, 0, ENDPOINT);
    game_set_piece_shape(g, 4, 4, ENDPOINT);
    game_set_piece_shape(g, 0, 4, ENDPOINT);
    game_set_piece_shape(g, 4, 0, ENDPOINT);
    game_set_piece_shape(g, 2, 2, SEGMENT);
    game_set_piece_shape(g, 1, 1, CORNER);
    game_set_piece_shape(g, 3, 3, CORNER);
    game_set_piece_shape(g, 1, 3, CORNER);
    game_set_piece_shape(g, 3, 1, CORNER);
    game_set_piece_shape(g, 1, 2, TEE);
    game_set_piece_shape(g, 2, 1, TEE);
    game_set_piece_shape(g, 3, 2, TEE);
    game_set_piece_shape(g, 2, 3, TEE);
    return g;
}

game game_default_solution(void){
    game g = game_new_empty();
    for (int i = 0; i < DEFAULT_SIZE; i++){
        for(int j = 0; j < DEFAULT_SIZE; j++){
            game_set_piece_shape(g, j, i, EMPTY);
        }
    }
    game_set_piece_shape(g, 0, 0, ENDPOINT);
    game_set_piece_shape(g, 4, 4, ENDPOINT);
    game_set_piece_shape(g, 0, 4, ENDPOINT);
    game_set_piece_shape(g, 4, 0, ENDPOINT);
    game_set_piece_shape(g, 2, 2, SEGMENT);
    game_set_piece_shape(g, 1, 1, CORNER);
    game_set_piece_shape(g, 3, 3, CORNER);
    game_set_piece_shape(g, 1, 3, CORNER);
    game_set_piece_shape(g, 3, 1, CORNER);
    game_set_piece_shape(g, 1, 2, TEE);
    game_set_piece_shape(g, 2, 1, TEE);
    game_set_piece_shape(g, 3, 2, TEE);
    game_set_piece_shape(g, 2, 3, TEE);
    return g;
}

bool game_get_ajacent_square(cgame g, uint i, uint j, direction d,uint* pi_next, uint* pj_next){
    return true;
}

bool game_has_half_edge(cgame g, uint i, uint j, direction d){return true;}

edge_status game_check_edge(cgame g, uint i, uint j, direction d){return 1;}

bool game_is_well_paired(cgame g){return true;}

bool game_is_connected(cgame g){return true;}