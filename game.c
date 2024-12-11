#include "game.h"

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "game_aux.h"
#include "game_struct.h"
#include "game_ext.h"



game game_new_empty(void) {
  game g = malloc(sizeof(struct game_s));
  if (g == NULL) {
    fprintf(stderr, "Memory allocation error\n");
    return NULL;
  }
  g->shape = malloc(DEFAULT_SIZE * sizeof(shape*));
  if (g->shape == NULL) {
    fprintf(stderr, "Memory allocation error\n");
    free(g);
    exit(EXIT_FAILURE);
  }
  g->direction = malloc(DEFAULT_SIZE * sizeof(direction*));
  if (g->direction == NULL) {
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


bool game_is_wrapping(cgame g) {
    return false;
}

uint game_nb_cols(cgame g) {
    return 0;
}

uint game_nb_rows(cgame g) {
    return 0;
}

game game_new_empty_ext(uint nb_rows, uint nb_cols, bool wrapping) {
    return NULL;
}

game game_new_ext(shape* shapes, direction* orientations, uint nb_rows, uint nb_cols, bool wrapping) { 
    return NULL;
}

void game_undo(game g) {
    
}

void game_redo(game g) {
    
}

