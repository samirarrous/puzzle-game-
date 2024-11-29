#include <stdlib.h>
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
game game_default(void) {
    game g = game_new_empty();
    if (g==NULL){
        exit (EXIT_FAILURE);
    }
    game_set_piece_shape(g, 0, 0, CORNER);
    game_set_piece_orientation(g, 0, 0, WEST);
    game_set_piece_shape(g, 0, 1, ENDPOINT);
    game_set_piece_orientation(g, 0, 1, NORTH);
    game_set_piece_shape(g, 0, 2, ENDPOINT);
    game_set_piece_orientation(g, 0, 2, WEST);
    game_set_piece_shape(g, 0, 3, CORNER);
    game_set_piece_orientation(g, 0, 3, NORTH);
    game_set_piece_shape(g, 0, 4, ENDPOINT);
    game_set_piece_orientation(g, 0, 4, SOUTH);
    game_set_piece_shape(g, 1, 0, TEE);
    game_set_piece_orientation(g, 1, 0, SOUTH);
    game_set_piece_shape(g, 1, 1, TEE);
    game_set_piece_orientation(g, 1, 1, WEST);
    game_set_piece_shape(g, 1, 2, TEE);
    game_set_piece_orientation(g, 1, 2, NORTH);
    game_set_piece_shape(g, 1, 3, TEE);
    game_set_piece_orientation(g, 1, 3, EAST);
    game_set_piece_shape(g, 1, 4, TEE);
    game_set_piece_orientation(g, 1, 4, EAST);
    game_set_piece_shape(g, 2, 0, ENDPOINT);
    game_set_piece_orientation(g, 2, 0, EAST);
    game_set_piece_shape(g, 2, 1, ENDPOINT);
    game_set_piece_orientation(g, 2, 1, NORTH);
    game_set_piece_shape(g, 2, 2, TEE);
    game_set_piece_orientation(g, 2, 2, WEST);
    game_set_piece_shape(g, 2, 3, ENDPOINT);
    game_set_piece_orientation(g, 2, 3, WEST);
    game_set_piece_shape(g, 2, 4, SEGMENT);
    game_set_piece_orientation(g, 2, 4, EAST);
    game_set_piece_shape(g, 3, 0, ENDPOINT);
    game_set_piece_orientation(g, 3, 0, SOUTH);
    game_set_piece_shape(g, 3, 1, TEE);
    game_set_piece_orientation(g, 3, 1, SOUTH);
    game_set_piece_shape(g, 3, 2, TEE);
    game_set_piece_orientation(g, 3, 2, NORTH);
    game_set_piece_shape(g, 3, 3, CORNER);
    game_set_piece_orientation(g, 3, 3, WEST);
    game_set_piece_shape(g, 3, 4, SEGMENT);
    game_set_piece_orientation(g, 3, 4, NORTH);
    game_set_piece_shape(g, 4, 0, ENDPOINT);
    game_set_piece_orientation(g, 4, 0, EAST);
    game_set_piece_shape(g, 4, 1, TEE);
    game_set_piece_orientation(g, 4, 1, WEST);
    game_set_piece_shape(g, 4, 2, ENDPOINT);
    game_set_piece_orientation(g, 4, 2, SOUTH);
    game_set_piece_shape(g, 4, 3, ENDPOINT);
    game_set_piece_orientation(g, 4, 3, EAST);
    game_set_piece_shape(g, 4, 4, ENDPOINT);
    game_set_piece_orientation(g, 4, 4, SOUTH);
    return g;
}



game game_default_solution(void){
    game g = game_new_empty();
    game_set_piece_shape(g, 0, 0, CORNER);
    game_set_piece_orientation(g, 0, 0, EAST);
    game_set_piece_shape(g, 0, 1, ENDPOINT);
    game_set_piece_orientation(g, 0, 1, WEST);
    game_set_piece_shape(g, 0, 2, ENDPOINT);
    game_set_piece_orientation(g, 0, 2, EAST);
    game_set_piece_shape(g, 0, 3, CORNER);
    game_set_piece_orientation(g, 0, 3, SOUTH);
    game_set_piece_shape(g, 0, 4, ENDPOINT);
    game_set_piece_orientation(g, 0, 4, SOUTH);
    game_set_piece_shape(g, 1, 0, TEE);
    game_set_piece_orientation(g, 1, 0, EAST);
    game_set_piece_shape(g, 1, 1, TEE);
    game_set_piece_orientation(g, 1, 1, SOUTH);
    game_set_piece_shape(g, 1, 2, TEE);
    game_set_piece_orientation(g, 1, 2, SOUTH);
    game_set_piece_shape(g, 1, 3, TEE);
    game_set_piece_orientation(g, 1, 3, NORTH);
    game_set_piece_shape(g, 1, 4, TEE);
    game_set_piece_orientation(g, 1, 4, WEST);
    game_set_piece_shape(g, 2, 0, ENDPOINT);
    game_set_piece_orientation(g, 2, 0, NORTH);
    game_set_piece_shape(g, 2, 1, ENDPOINT);
    game_set_piece_orientation(g, 2, 1, NORTH);
    game_set_piece_shape(g, 2, 2, TEE);
    game_set_piece_orientation(g, 2, 2, EAST);
    game_set_piece_shape(g, 2, 3, ENDPOINT);
    game_set_piece_orientation(g, 2, 3, WEST);
    game_set_piece_shape(g, 2, 4, SEGMENT);
    game_set_piece_orientation(g, 2, 4, NORTH);
    game_set_piece_shape(g, 3, 0, ENDPOINT);
    game_set_piece_orientation(g, 3, 0, EAST);
    game_set_piece_shape(g, 3, 1, TEE);
    game_set_piece_orientation(g, 3, 1, SOUTH);
    game_set_piece_shape(g, 3, 2, TEE);
    game_set_piece_orientation(g, 3, 2, NORTH);
    game_set_piece_shape(g, 3, 3, CORNER);
    game_set_piece_orientation(g, 3, 3, SOUTH);
    game_set_piece_shape(g, 3, 4, SEGMENT);
    game_set_piece_orientation(g, 3, 4, NORTH);
    game_set_piece_shape(g, 4, 0, ENDPOINT);
    game_set_piece_orientation(g, 4, 0, EAST);
    game_set_piece_shape(g, 4, 1, TEE);
    game_set_piece_orientation(g, 4, 1, NORTH);
    game_set_piece_shape(g, 4, 2, ENDPOINT);
    game_set_piece_orientation(g, 4, 2, WEST);
    game_set_piece_shape(g, 4, 3, ENDPOINT);
    game_set_piece_orientation(g, 4, 3, NORTH);
    game_set_piece_shape(g, 4, 4, ENDPOINT);
    game_set_piece_orientation(g, 4, 4, NORTH);
    return g;
}

bool game_get_ajacent_square(cgame g, uint i, uint j, direction d,uint* pi_next, uint* pj_next){
    if (g==NULL|| g->height<=0|| g->width<=0||i>=g->height || j>=g->width){
        return false;
    }
        if (d == NORTH) {
        *pi_next = i > 0 ? i - 1 : i;
        *pj_next = j;
        } else if (d == SOUTH) {
        *pi_next = i < g->height - 1 ? i + 1 : i;
        *pj_next = j;
        } else if (d == WEST) {
        *pi_next = i;
        *pj_next = j > 0 ? j - 1 : j;
        } else if (d == EAST) {
        *pi_next = i;
        *pj_next = j < g->width - 1 ? j + 1 : j;
        } else {
        return false;
        }
}

bool game_has_half_edge(cgame g, uint i, uint j, direction d){
    return true;
}



edge_status game_check_edge(cgame g, uint i, uint j, direction d){return 1;}

bool game_is_well_paired(cgame g){return true;}

bool game_is_connected(cgame g){return true;}