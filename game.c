#include <stdlib.h>
#include <stdbool.h>
#include <stdio.h>
#include "game.h"
#include "game_struct.h"

game game_new_empty(void) { 
    game g = malloc(sizeof(struct game_s));
    if (g == NULL) {
        fprintf(stderr, "Memory allocation error\n");
        return NULL;
    }
    g->shape = malloc(DEFAULT_SIZE * sizeof(shape *));
    if (g->shape == NULL ) {
        fprintf(stderr, "Memory allocation error\n");
        free(g);
        exit(EXIT_FAILURE);
    }
    g->direction = malloc(DEFAULT_SIZE * sizeof(direction *));
    if (g->direction==NULL) {
        fprintf(stderr, "Memory allocation error\n");
        free(g->shape);
        free(g);
        exit(EXIT_FAILURE);
    }

    for (uint i = 0; i < DEFAULT_SIZE; i++) {

        g->shape[i] = malloc(DEFAULT_SIZE * sizeof(shape));
        g->direction[i] = malloc(DEFAULT_SIZE * sizeof(direction));
        if (g->shape[i] == NULL || g->direction[i] == NULL) {
            fprintf(stderr, "Memory allocation error\n");
            for (uint k = 0; k < i; k++) {
                free(g->shape[k]);
                free(g->direction[k]);
            }
            free(g->shape);
            free(g->direction);
            free(g);
            return NULL;
        }
    }
    for (uint i = 0; i < DEFAULT_SIZE; i++) {
        for (uint j = 0; j < DEFAULT_SIZE; j++) {
            g->shape[i][j] = 0;
            g->direction[i][j] = NORTH;
        }
    }

    return g;
}

game game_new(shape* shapes, direction* orientations) {
    if (shapes == NULL || orientations == NULL) {
        fprintf(stderr, "Error: Null pointer\n");
        exit(EXIT_FAILURE);
    }

    game g = (game)malloc(sizeof(struct game_s));
    if (g == NULL) {
        fprintf(stderr, "Error: Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }

    g->shape = (shape**)malloc(DEFAULT_SIZE * sizeof(shape*));
    g->direction = (direction**)malloc(DEFAULT_SIZE * sizeof(direction*));

    if (g->shape == NULL || g->direction == NULL) {
        fprintf(stderr, "Error: Cannot allocate memory \n");
        free(g);
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < DEFAULT_SIZE; i++) {
        g->shape[i] = (shape*)malloc(DEFAULT_SIZE * sizeof(shape));
        g->direction[i] = (direction*)malloc(DEFAULT_SIZE * sizeof(direction));

        if (g->shape[i] == NULL || g->direction[i] == NULL) {
            fprintf(stderr, "Error: Cannot allocate");
            for (int k = 0; k < i; k++) {
                free(g->shape[k]);
                free(g->direction[k]);
            }
            free(g->shape);
            free(g->direction);
            free(g);
            exit(EXIT_FAILURE);
        }
    }

    for (int i = 0; i < DEFAULT_SIZE; i++) {
        for (int j = 0; j < DEFAULT_SIZE; j++) {
            int ind = i * DEFAULT_SIZE + j;
            g->shape[i][j] = shapes[ind];
            g->direction[i][j] = orientations[ind];
        }
    }
    return g;
}


game game_copy(cgame g) {
    if (g == NULL) {
        fprintf(stderr, "Error: NULL pointer provided to game_copy\n");
        exit(EXIT_FAILURE);
    }
    game copy = game_new_empty();
    for (uint i = 0; i < DEFAULT_SIZE; i++) {
        for (uint j = 0; j < DEFAULT_SIZE; j++) {
            game_set_piece_shape(copy, i, j, game_get_piece_shape(g, i, j));
            game_set_piece_orientation(copy, i, j, game_get_piece_orientation(g, i, j));
        }
    }
    return copy;
}
bool game_equal(cgame g1, cgame g2, bool ignore_orientation) {
    if (g1 == NULL || g2==NULL) {
        fprintf(stderr, "error, pointer is not valid\n");
        exit(EXIT_FAILURE);
    }
    if (ignore_orientation) {
        for (int i = 0; i < DEFAULT_SIZE; i++) {
            if (g1->shape[i] != g2->shape[i]) {
                return false;
            }
        }
    } else {
        for (int i = 0; i < DEFAULT_SIZE; i++) {
            if (g1->shape[i] != g2->shape[i] ||
                g1->direction[i] != g2->direction[i]) {
                return false;
            }
        }
    }
    return true;
}

void game_delete(game g) {
    if (g == NULL) {
        fprintf(stderr,"error, pointer is null\n");
        exit (EXIT_FAILURE);
    }
    for (int i = 0; i < DEFAULT_SIZE; i++) {
        free(g->shape[i]);
        free(g->direction[i]);
    }
    free(g->shape);
    free(g->direction);
    free(g);
    printf("Game deleted\n");
}

void game_set_piece_shape(game g, uint i, uint j, shape s) {
    if (g == NULL) {
        fprintf(stderr, "error, pointer is not valid\n");
        exit(EXIT_FAILURE);
    }
    if (i >= DEFAULT_SIZE || j >= DEFAULT_SIZE) {
        fprintf(stderr, "Index out of bounds\n");
        exit(EXIT_FAILURE);
    }
    g->shape[i][j] = s;
}

void game_set_piece_orientation(game g, uint i, uint j, direction o) {
    if (g == NULL) {
        fprintf(stderr, "error, pointer is not valid\n");
        exit(EXIT_FAILURE);
    }
    g->direction[i][j] = o;
    
}

shape game_get_piece_shape(cgame g, uint i, uint j) {
    if (g == NULL) {
        fprintf(stderr, "error, pointer is not valid\n");
        exit(EXIT_FAILURE);
    }
    return g->shape[i][j]; }

direction game_get_piece_orientation(cgame g, uint i, uint j) {
    if (g == NULL) {
        fprintf(stderr, "error, pointer is not valid\n");
        exit(EXIT_FAILURE);
    }
    return g->direction[i][j];
}

void game_play_move(game g, uint i, uint j, int nb_quarter_turns) {
    if (g == NULL) {
        fprintf(stderr, "error, pointer is not valid\n");
        exit(EXIT_FAILURE);
    }
    if (nb_quarter_turns == 1) {
        g->direction[i][j] = (g->direction[i][j] + 1) % NB_DIRS;
        
    } else if (nb_quarter_turns == -1){
        g->direction[i][j] = (g->direction[i][j] + NB_DIRS - 1) % NB_DIRS;
    }
}

bool game_won(cgame g) {
    if (g == NULL) {
        fprintf(stderr, "error, pointer is not valid\n");
        exit(EXIT_FAILURE);
    }
    for (int i = 0; i < DEFAULT_SIZE; i++) {
        for (int j = 0; j < DEFAULT_SIZE; j++) {
            if (g->direction[i][j] != 0) {
                return false;
            }
        }
    }
    return true;
}

void game_reset_orientation(game g) {
    if (g == NULL) {
        fprintf(stderr, "error, pointer is not valid\n");
        exit(EXIT_FAILURE);
    }
    for (int i = 0; i < DEFAULT_SIZE; i++) {
        for (int j = 0; j < DEFAULT_SIZE; j++) {
            g->direction[i][j] = 0;
        }
    }
  
}

void game_shuffle_orientation(game g) {
    if (g == NULL) {
        fprintf(stderr, "error, pointer is not valid\n");
        exit(EXIT_FAILURE);
    }
    for (int i = 0; i < DEFAULT_SIZE; i++) {
        for (int j = 0; j < DEFAULT_SIZE; j++) {
            g->direction[i][j] = rand() % NB_DIRS;
        }
    }
  
}
