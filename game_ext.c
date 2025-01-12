#include "game_ext.h"

#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "game.h"
#include "game_aux.h"
#include "game_struct.h"
#include "queue.h"

void game_free(game g) {
  if (g == NULL) return;

  for (uint i = 0; i < g->nb_rows; i++) {
    free(g->shape[i]);
    free(g->direction[i]);
  }

  free(g->shape);
  free(g->direction);
  queue_free(g->toundo);
  queue_free(g->toredo);
  free(g);
}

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
  if (nb_rows == 0 || nb_cols == 0) {
    return NULL;
  }

  game g = malloc(sizeof(struct game_s));
  if (!g) return NULL;

  g->shape = malloc(nb_rows * nb_cols * sizeof(shape));
  if (!g->shape) {
    free(g);
    return NULL;
  }

  g->direction = malloc(nb_rows * nb_cols * sizeof(direction));
  if (!g->direction) {
    free(g->shape);
    free(g);
    return NULL;
  }

  g->nb_cols = nb_cols;
  g->nb_rows = nb_rows;
  g->is_wrapping = wrapping;

  g->toundo = queue_new();
  if (!g->toundo) {
    free(g->direction);
    free(g->shape);
    free(g);
    return NULL;
  }

  g->toredo = queue_new();
  if (!g->toredo) {
    queue_free(g->toundo);
    free(g->direction);
    free(g->shape);
    free(g);
    return NULL;
  }

  // Initialize the game board
  for (uint i = 0; i < nb_rows; i++) {
    for (uint j = 0; j < nb_cols; j++) {
      game_set_piece_shape(g, i, j, EMPTY);
      game_set_piece_orientation(g, i, j, NORTH);
    }
  }
  return g;
}
game game_new_ext(uint nb_rows, uint nb_cols, shape *shapes,
                  direction *orientations, bool wrapping) {
  assert(shapes != NULL);  // Vérifie que shapes n'est pas NULL
  assert(orientations != NULL);
  if (nb_rows == 0 || nb_cols == 0) {
    free(shapes);
    free(orientations);
    return NULL;
  }

  game g = game_new_empty_ext(nb_rows, nb_cols, wrapping);
  if (g == NULL) {
    free(shapes);
    free(orientations);
    return NULL;
  }

  for (uint i = 0; i < nb_rows; i++) {
    for (uint j = 0; j < nb_cols; j++) {
      uint index = i * nb_cols + j;
      shape s = (shapes != NULL) ? shapes[index] : EMPTY;
      game_set_piece_shape(g, i, j, s);
      direction d = (orientations != NULL) ? orientations[index] : NORTH;
      game_set_piece_orientation(g, i, j, d);
    }
  }

  free(shapes);
  free(orientations);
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
