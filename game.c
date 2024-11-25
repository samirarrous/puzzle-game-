#include <stdlib.h>
#include <stdbool.h>
#include <stdio.h>
#include "game.h"
#include "game_struct.h"

game game_new_empty(void) { return NULL; }

game game_new(shape* shapes, direction* orientations) {
  game g = malloc(sizeof(struct game_s));
  if (g == NULL) {
    fprintf(stderr, "Memory allocation error\n");
    return NULL;
  }
  g->direction = malloc(DEFAULT_SIZE * sizeof(direction));
  g->shape = malloc(DEFAULT_SIZE * sizeof(shape));
  for (int i = 0; i < DEFAULT_SIZE; i++) {
    for (int j = 0; j < DEFAULT_SIZE; j++) {
      g->shape[i][j] = shapes[rand() % NB_SHAPES];
      g->direction[i][j] = orientations[rand() % NB_DIRS];
    }
  }
  return g;
}

game game_copy(cgame g) {
  game copy = malloc(sizeof(struct game_s));
  if (copy == NULL) {
    fprintf(stderr, "Memory allocation error\n");
    return NULL;
  }
  for (int i = 0; i < DEFAULT_SIZE; i++) {
    copy->shape[i] = g->shape[i];
    copy->direction[i] = g->direction[i];
  }
  return copy;
}

bool game_equal(cgame g1, cgame g2, bool ignore_orientation) {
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
  g->shape[i][j] = s;
  return;
}

void game_set_piece_orientation(game g, uint i, uint j, direction o) {
  g->direction[i][j] = o;
  return;
}

shape game_get_piece_shape(cgame g, uint i, uint j) { return g->shape[i][j]; }

direction game_get_piece_orientation(cgame g, uint i, uint j) {
  return g->direction[i][j];
}

void game_play_move(game g, uint i, uint j, int nb_quarter_turns) {
  if (nb_quarter_turns == 0) {
    return;
  }
  if (nb_quarter_turns < 0) {
    nb_quarter_turns = -nb_quarter_turns;
    for (int k = 0; k < nb_quarter_turns; k++) {
      g->direction[i][j] = (g->direction[i][j] + 1) % NB_DIRS;
    }
  } else {
    for (int k = 0; k < nb_quarter_turns; k++) {
      g->direction[i][j] = (g->direction[i][j] - 1) % NB_DIRS;
    }
  }
  return;
}

bool game_won(cgame g) {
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
  for (int i = 0; i < DEFAULT_SIZE; i++) {
    for (int j = 0; j < DEFAULT_SIZE; j++) {
      g->direction[i][j] = 0;
    }
  }
  return;
}

void game_shuffle_orientation(game g) {
  for (int i = 0; i < DEFAULT_SIZE; i++) {
    for (int j = 0; j < DEFAULT_SIZE; j++) {
      g->direction[i][j] = rand() % NB_DIRS;
    }
  }
  return;
}
