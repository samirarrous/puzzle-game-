#include "game_ext.h"

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "game.h"
#include "game_aux.h"
#include "game_struct.h"
#include "queue.h"

bool game_is_wrapping(cgame g) {
  if (g == NULL) {
    exit(EXIT_FAILURE);
  }
  return g->is_wrapping;
}

uint game_nb_cols(cgame g) {
  if (g == NULL) {
    exit(EXIT_FAILURE);
  }
  return g->nb_cols;
}

uint game_nb_rows(cgame g) {
  if (g == NULL) {
    exit(EXIT_FAILURE);
  }
  return g->nb_rows;
}

game game_new_empty_ext(uint nb_rows, uint nb_cols, bool wrapping) {
  game g = malloc(sizeof(struct game_s));
  if (g == NULL) {
    return NULL;
  }

  g->nb_rows = nb_rows;
  g->nb_cols = nb_cols;
  g->is_wrapping = wrapping;
  g->toundo = queue_new();
  g->toredo = queue_new();

  g->shape = malloc(nb_rows * sizeof(shape *));
  g->direction = malloc(nb_rows * sizeof(direction *));
  if (g->shape == NULL || g->direction == NULL) {
    free(g);
    exit(EXIT_FAILURE);
  }

  for (uint i = 0; i < nb_rows; i++) {
    g->shape[i] = malloc(nb_cols * sizeof(shape));
    g->direction[i] = malloc(nb_cols * sizeof(direction));
    if (g->shape[i] == NULL || g->direction[i] == NULL) {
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

  for (uint i = 0; i < nb_rows; i++) {
    for (uint j = 0; j < nb_cols; j++) {
      g->shape[i][j] = EMPTY;
      g->direction[i][j] = NORTH;
    }
  }

  return g;
}

game game_new_ext(uint nb_rows, uint nb_cols, shape *shapes,
                  direction *orientations, bool wrapping) {
  if (nb_rows == 0 || nb_cols == 0) {
    fprintf(stderr, "Invalid dimensions: nb_rows and nb_cols must be greater than 0\n");
    exit(EXIT_FAILURE);
  }
  game g = (game)malloc(sizeof(struct game_s));
  if (g == NULL) {
    fprintf(stderr, "Memory allocation error: game structure\n");
    exit(EXIT_FAILURE);
  }

  g->nb_rows = nb_rows;
  g->nb_cols = nb_cols;
  g->is_wrapping = wrapping;

  g->shape = (shape **)malloc(nb_rows * sizeof(shape *));
  g->direction = (direction **)malloc(nb_rows * sizeof(direction *));
  if (g->shape == NULL || g->direction == NULL) {
    fprintf(stderr, "Memory allocation error: shape or direction arrays\n");
    free(g);
    exit(EXIT_FAILURE);
  }

  for (uint i = 0; i < nb_rows; i++) {
    g->shape[i] = (shape *)malloc(nb_cols * sizeof(shape));
    g->direction[i] = (direction *)malloc(nb_cols * sizeof(direction));
    if (g->shape[i] == NULL || g->direction[i] == NULL) {
      fprintf(stderr, "Memory allocation error: shape[%u] or direction[%u]\n", i, i);
      
      for (uint k = 0; k < i; k++) {
        free(g->shape[k]);
        free(g->direction[k]);
      }
      free(g->shape);
      free(g->direction);
      free(g);
      exit(EXIT_FAILURE);
    }
  }
  for (uint i = 0; i < nb_rows; i++) {
    for (uint j = 0; j < nb_cols; j++) {
      uint index = i * nb_cols + j;
      g->shape[i][j] = (shapes != NULL) ? shapes[index] : EMPTY;
      g->direction[i][j] = (orientations != NULL) ? orientations[index] : NORTH;
    }
  }

  g->toundo = queue_new();
  if (g->toundo == NULL) {
    fprintf(stderr, "Memory allocation error\n");
    for (uint i = 0; i < nb_rows; i++) {
      free(g->shape[i]);
      free(g->direction[i]);
    }
    free(g->shape);
    free(g->direction);
    free(g);
    exit(EXIT_FAILURE);
  }

  g->toredo = queue_new();
  if (g->toredo == NULL) {
    fprintf(stderr, "Memory allocation error\n");
    queue_free(g->toundo); 
    for (uint i = 0; i < nb_rows; i++) {
      free(g->shape[i]);
      free(g->direction[i]);
    }
    free(g->shape);
    free(g->direction);
    free(g);
    exit(EXIT_FAILURE);
  }

  return g;
}

void game_undo(game g) {
  if (g == NULL || queue_is_empty(g->toundo)) {
    fprintf(stderr, "Aucun coup à annuler\n");
    return;
  }
  move *last_move = queue_pop_head(g->toundo);
  if (last_move == NULL) {
    fprintf(stderr, "Erreur : aucun coup disponible\n");
    return;
  }
  move *redo_move = malloc(sizeof(move));
  if (redo_move == NULL) {
    fprintf(stderr, "Erreur d'allocation mémoire\n");
    exit(EXIT_FAILURE);
  }
  redo_move->i = last_move->i;
  redo_move->j = last_move->j;
  redo_move->prevor = g->direction[last_move->i][last_move->j];  // État actuel
  g->direction[last_move->i][last_move->j] = last_move->prevor;
  queue_push_head(g->toredo, redo_move);

  free(last_move);
}
void game_redo(game g) {
  if (g == NULL || queue_is_empty(g->toredo)) {
    fprintf(stderr, "Aucun coup à rejouer\n");
    return;
  }
  move *last_undone_move = queue_pop_head(g->toredo);
  if (last_undone_move == NULL) {
    fprintf(stderr, "Erreur : aucun coup disponible\n");
    return;
  }
  move *undo_move = malloc(sizeof(move));
  if (undo_move == NULL) {
    fprintf(stderr, "Erreur d'allocation mémoire\n");
    exit(EXIT_FAILURE);
  }
  undo_move->i = last_undone_move->i;
  undo_move->j = last_undone_move->j;
  undo_move->prevor =
      g->direction[last_undone_move->i]
                  [last_undone_move->j];  // Sauvegarder l'état actuel
  g->direction[last_undone_move->i][last_undone_move->j] =
      last_undone_move->prevor;
  queue_push_head(g->toundo, undo_move);
  free(last_undone_move);
}