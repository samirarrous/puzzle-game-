#include "game.h"

#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "game_aux.h"
#include "game_ext.h"

#include "game_struct.h"
#include "queue.h"

void check_game_exists(cgame g) {
  if (g == NULL) {
    fprintf(stderr, "Error: game does not exist\n");
    exit(EXIT_FAILURE);
  }
}
void check_indices(cgame g, uint i, uint j) {
  if (!g) {
    fprintf(stderr, "Error: game object is NULL\n");
    exit(EXIT_FAILURE);
  }

  if (i >= g->nb_rows || j >= g->nb_cols) {
    fprintf(stderr,
            "Error: i (%u) or j (%u) is out of bounds (nb_rows = %u, nb_cols = "
            "%u)\n",
            i, j, g->nb_rows, g->nb_cols);
    exit(EXIT_FAILURE);
  }
}

game game_new(shape *shapes, direction *orientations) {
  // Allouer la structure du jeu
  game g = (game)malloc(sizeof(struct game_s));
  if (g == NULL) {
    fprintf(stderr, "Error: Cannot allocate memory for game structure\n");
    return NULL;
  }

  // Initialiser les dimensions du jeu
  g->nb_rows = 5;
  g->nb_cols = 5;

  // Allouer les matrices
  g->direction = (direction **)calloc(g->nb_rows, sizeof(direction *));
  g->shape = (shape **)calloc(g->nb_rows, sizeof(shape *));
  if (g->direction == NULL || g->shape == NULL) {
    fprintf(stderr, "Error: Cannot allocate memory for board matrices\n");
    game_delete(g);  // Libérer toute la mémoire
    return NULL;
  }

  for (uint i = 0; i < g->nb_rows; i++) {
    g->direction[i] = (direction *)calloc(g->nb_cols, sizeof(direction));
    g->shape[i] = (shape *)calloc(g->nb_cols, sizeof(shape));
    if (g->direction[i] == NULL || g->shape[i] == NULL) {
      fprintf(stderr, "Error: Memory allocation failed at row %u\n", i);
      game_delete(g);  // Libérer toute la mémoire
      return NULL;
    }
  }

  // Initialiser les matrices avec les données fournies ou des valeurs par
  // défaut
  for (uint i = 0; i < g->nb_rows; i++) {
    for (uint j = 0; j < g->nb_cols; j++) {
      uint index = i * g->nb_cols + j;
      g->shape[i][j] = (shapes != NULL) ? shapes[index] : EMPTY;
      g->direction[i][j] = (orientations != NULL) ? orientations[index] : NORTH;
    }
  }

  return g;
}

game game_new_empty(void) {
  // Créer un nouveau jeu avec des valeurs par défaut (vide)
  game g = game_new(NULL, NULL);
  if (!g) return NULL;

  // Allouer des files pour l'historique et l'historique des redos
  g->toundo = queue_new();
  g->toredo = queue_new();

  // Vérifier si l'allocation des files a échoué
  if (!g->toundo || !g->toredo) {
    if (g->toundo) queue_free(g->toundo);
    if (g->toredo) queue_free(g->toredo);
    game_delete(g);
    return NULL;
  }

  return g;
}
game game_copy(cgame g) {
  if (g == NULL) {
    exit(EXIT_FAILURE);
  }
  game copie = game_new_empty_ext(g->nb_rows, g->nb_cols, g->wrapping);
  if (copie == NULL) {
    exit(EXIT_FAILURE);
  }

  for (uint i = 0; i < g->nb_cols; i++) {
    for (uint j = 0; j < g->nb_rows; j++) {
      copie->shape[i][j] = g->shape[i][j];
      copie->direction[i][j] = g->direction[i][j];
    }
  }

  return copie;
}

bool game_equal(cgame g1, cgame g2, bool ignore_orientation) {
  if (g1 == NULL || g2 == NULL) {
    return false;  // Retourne false, pas exit(EXIT_FAILURE)
  }
  if (g1->nb_cols != g2->nb_cols || g1->nb_rows != g2->nb_rows ||
      g1->wrapping != g2->wrapping) {
    return false;
  }

  for (uint i = 0; i < g1->nb_cols; i++) {
    for (uint j = 0; j < g1->nb_rows; j++) {
      if (game_get_piece_shape(g1, i, j) != game_get_piece_shape(g2, i, j)) {
        return false;
      }
      if (!ignore_orientation) {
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
  for (uint i = 0; i < game_nb_rows(g); i++) {
    free(g->shape[i]);
    free(g->direction[i]);
  }
  queue_free(g->toundo);
  queue_free(g->toredo);
  free(g->shape);
  free(g->direction);
  free(g);
}

void game_set_piece_shape(game g, uint i, uint j, shape s) {
  if (g == NULL) {
    fprintf(stderr, "error, pointer is not valid\n");
    exit(EXIT_FAILURE);
  }
  if (i >= g->nb_cols || j >= g->nb_rows) {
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
  if (i >= g->nb_cols || j >= g->nb_rows) {
    fprintf(stderr, "Invalid coordinates\n");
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

  if (g->toundo == NULL || g->toredo == NULL) {
    fprintf(stderr, "Undo/Redo queues not initialized\n");
    return;
  }

  if (!queue_is_empty(g->toundo)) {
    move* last_move = queue_pop_head(g->toundo);
    queue_push_head(g->toredo, last_move);
  }

  if (i >= g->nb_cols || j >= g->nb_rows) {
    fprintf(stderr, "Invalid coordinates\n");
    return;
  }

  int new_orientation = (g->direction[i][j] + nb_quarter_turns) % NB_DIRS;
  move* move = malloc(sizeof(move));
  if (move == NULL) {
    fprintf(stderr, "Memory allocation error\n");
    exit(EXIT_FAILURE);
  }
  move->i = i;
  move->j = j;
  move->prevor = g->direction[i][j];

  g->direction[i][j] = new_orientation;
  queue_push_head(g->toundo, move);
  queue_clear(g->toredo);
  free(move);
}

bool game_won(cgame g) {
  if (g == NULL) {
    fprintf(stderr, "error, pointer is not valid\n");
    return false;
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
  for (uint i = 0; i < g->nb_cols; i++) {
    for (uint j = 0; j < g->nb_rows; j++) {
      g->direction[i][j] = NORTH;
    }
  }
}

void game_shuffle_orientation(game g) {
  if (g == NULL) {
    exit(EXIT_FAILURE);
  }
  for (uint i = 0; i < g->nb_cols; i++) {
    for (uint j = 0; j < g->nb_rows; j++) {
      g->direction[i][j] = rand() % NB_DIRS;
    }
  }
}

