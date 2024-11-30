#include <stdlib.h>
#include <stdbool.h>
#include <stdio.h>
#include "game_struct.h"
#include "game_aux.h"

char* piece_to_char(shape s, direction d) {
    if (s == EMPTY) {
        return " ";
    } else if (s == ENDPOINT) {
        if (d == NORTH) return "^";
        else if (d == EAST) return ">";
        else if (d == SOUTH) return "v";
        else if (d == WEST) return "<";
    } else if (s == SEGMENT) {
        if (d == NORTH || d == SOUTH) return "|";
        else if (d == EAST || d == WEST) return "-";
    } else if (s == CORNER) {
        if (d == NORTH) return "└";
        else if (d == EAST) return "┌";
        else if (d == SOUTH) return "┐";
        else if (d == WEST) return "┘";
    } else if (s == TEE) {
        if (d == NORTH) return "┴";
        else if (d == EAST) return "├";
        else if (d == SOUTH) return "┬";
        else if (d == WEST) return "┤";
    }
    return "?"; //cas d'erreur 
}

void game_print(cgame g) {
    printf("   ");
    for (int x = 0; x < DEFAULT_SIZE; x++) {
        printf("%d ", x);
    }
    printf("\n   ");
    for (int x = 0; x < DEFAULT_SIZE; x++) {
        printf("--");
    }
    printf("-\n");
    for (int y = 0; y < DEFAULT_SIZE; y++) {

        printf("%d |", y);
        for (int x = 0; x < DEFAULT_SIZE; x++) {
            shape s = game_get_piece_shape(g, x, y); 
            direction d = game_get_piece_orientation(g, x, y); 
            printf("%s ", piece_to_char(s, d));
        }
        printf("|\n");
    }
    printf("   ");
    for (int x = 0; x < DEFAULT_SIZE; x++) {
        printf("--");
    }
    printf("-\n");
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

bool game_get_ajacent_square(cgame g, uint i, uint j, direction d, uint* pi_next, uint* pj_next) {
    if (g == NULL || i >= DEFAULT_SIZE || j >= DEFAULT_SIZE || pi_next == NULL || pj_next == NULL) {
        return false;
    }

    if (i >= DEFAULT_SIZE || j >= DEFAULT_SIZE) {
        return false;
    }

    uint next_i = i, next_j = j;

    if (d == NORTH) {
        if (i > 0) next_i = i - 1;
    } else if (d == SOUTH) {
        if (i < DEFAULT_SIZE - 1) next_i = i + 1;
    } else if (d == WEST) {
        if (j > 0) next_j = j - 1;
    } else if (d == EAST) {
        if (j < DEFAULT_SIZE - 1) next_j = j + 1;
    } else {
        return false;
    }
    if (next_i < DEFAULT_SIZE && next_j < DEFAULT_SIZE) {
        *pi_next = next_i;
        *pj_next = next_j;
        return true;
    }

    return false;
}

bool game_has_half_edge(cgame g, uint i, uint j, direction d){
    return true;
}



edge_status game_check_edge(cgame g, uint i, uint j, direction d){return 1;}

bool game_is_well_paired(cgame g){return true;}

bool game_is_connected(cgame g){return true;}