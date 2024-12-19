#include "game.h"

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "game_aux.h"
#include "game_ext.h"
#include "game_struct.h"
#include "queue.h"

game game_new_empty(void) {
  game g = malloc(sizeof(struct game_s));
  if (g == NULL) {
    fprintf(stderr, "Memory allocation error\n");
    free(g);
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

game game_new(shape* shapes, direction* orientations) {
  game g = (game)malloc(sizeof(struct game_s));
  if (g == NULL) {
    fprintf(stderr, "Memory allocation error \n");
    exit(EXIT_FAILURE);
  }
  g->direction = malloc(DEFAULT_SIZE * sizeof(direction*));
  g->shape = malloc(DEFAULT_SIZE * sizeof(shape*));
  if (g->direction == NULL || g->shape == NULL) {
    fprintf(stderr, "Memory allocation error\n");
    free(g);
    exit(EXIT_FAILURE);
  }
  for (int i = 0; i < DEFAULT_SIZE; i++) {
    g->direction[i] = malloc(DEFAULT_SIZE * sizeof(direction));
    g->shape[i] = malloc(DEFAULT_SIZE * sizeof(shape));

    if (g->direction[i] == NULL || g->shape[i] == NULL) {
      fprintf(stderr, "Memory allocation error\n");
      exit(EXIT_FAILURE);
    }
  }
  for (int i = 0; i < DEFAULT_SIZE; i++) {
    for (int j = 0; j < DEFAULT_SIZE; j++) {
      int index = i * DEFAULT_SIZE + j;
      g->shape[i][j] = (shapes != NULL) ? shapes[index] : EMPTY;
      g->direction[i][j] = (orientations != NULL) ? orientations[index] : NORTH;
    }
  }

  return g;
}

game game_copy(cgame g) {
  if (g == NULL) {
    exit(EXIT_FAILURE);
  }
  game copie = game_new_empty();
  for (uint i = 0; i < DEFAULT_SIZE; i++) {
    for (uint j = 0; j < DEFAULT_SIZE; j++) {
      game_set_piece_shape(copie, i, j, g->shape[i][j]);
      game_set_piece_orientation(copie, i, j, g->direction[i][j]);
    }
  }
  return copie;
}

bool game_equal(cgame g1, cgame g2, bool ignore_orientation) {
  if (g1 == NULL || g2 == NULL) {
    exit(EXIT_FAILURE);
  }
  for (uint i = 0; i < DEFAULT_SIZE; i++) {
    for (uint j = 0; j < DEFAULT_SIZE; j++) {
      if (game_get_piece_shape(g1, i, j) != game_get_piece_shape(g2, i, j)) {
        return false;
      }
      if (ignore_orientation != false) {
        if (game_get_piece_orientation(g1, i, j) !=
            game_get_piece_orientation(g2, i, j)) {
          return false;
        }
      }
    }
  }
  return true;
}

void game_delete(game g) {
  if (g == NULL) {
    exit(EXIT_FAILURE);
  }
  for (uint i = 0; i < DEFAULT_SIZE; i++) {
    free(g->shape[i]);
    free(g->direction[i]);
  }
  free(g->shape);
  free(g->direction);
  free(g);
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

direction game_get_piece_orientation(cgame g, uint i, uint j) {
  if (g == NULL) {
    exit(EXIT_FAILURE);
  }
  if (i >= DEFAULT_SIZE || j >= DEFAULT_SIZE) {
    fprintf(stderr, "Cordonnées invalides\n");
    return 0;
  }
  return g->direction[i][j];
}

shape game_get_piece_shape(cgame g, uint i, uint j) {
  if (g == NULL) {
    fprintf(stderr, "error, pointer is not valid\n");
    exit(EXIT_FAILURE);
  }
  return g->shape[i][j];
}

void game_play_move(game g, uint i, uint j, int nb_quarter_turns) {
  if (g == NULL) {
    exit(EXIT_FAILURE);
  }
  if (!queue_is_empty(g->toundu)) {
    move* last_move = queue_pop_head(g->toundu);
    queue_push_head(g->toredo, last_move);  // adding the last move in the queue
                                            // if the player want to redo it
  }
  if (i >= DEFAULT_SIZE || j >= DEFAULT_SIZE) {
    fprintf(stderr, "Cordonnées invalides\n");
    return;
  }
  int new_orientation = g->direction[i][j] + nb_quarter_turns;
  move* move = malloc(sizeof(move));
  if (move == NULL) {
    fprintf(stderr, "Erreur d'allocation mémoire\n");
    exit(EXIT_FAILURE);
  }
  move->i = i;
  move->j = j;
  move->prevor = g->direction[i][j];

  if (new_orientation < 0) {
    new_orientation += NB_DIRS;
  } else if (new_orientation >= NB_DIRS) {
    new_orientation -= NB_DIRS;
  }
  g->direction[i][j] = new_orientation;
  queue_push_head(g->toundu, move);  // adding the played move to the undo queue
  queue_clear(g->toredo);            // clearing the redo queue
}

bool game_won(cgame g) {
  if (g == NULL) {
    fprintf(stderr, "error, pointer is not valid\n");
    exit(EXIT_FAILURE);
  }
  shape final_shape = g->shape[0][0];
  direction final_direction = g->direction[0][0];
  for (uint i = 0; i < g->nb_rows; i++) {
    for (uint j = 0; j < g->nb_cols; j++) {
      if (g->shape[i][j] != final_shape ||
          g->direction[i][j] != final_direction) {
        return false;
      }
    }
  }

  return true;
}

void game_reset_orientation(game g) {
  if (g == NULL) {
    exit(EXIT_FAILURE);
  }
  for (uint i = 0; i < DEFAULT_SIZE; i++) {
    for (uint j = 0; j < DEFAULT_SIZE; j++) {
      g->direction[i][j] = NORTH;
    }
  }
}

void game_shuffle_orientation(game g) {
  if (g == NULL) {
    exit(EXIT_FAILURE);
  }
  for (uint i = 0; i < DEFAULT_SIZE; i++) {
    for (uint j = 0; j < DEFAULT_SIZE; j++) {
      g->direction[i][j] = rand() % NB_DIRS;
    }
  }
}
