#include "game.h"

#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "game_aux.h"
#include "game_ext.h"
#include "game_struct.h"
#include "queue.h"

game game_new(shape *shapes, direction *orientations) {
  game g = (game)malloc(sizeof(struct game_s));
  if (g == NULL) {
    fprintf(stderr, "Error: Cannot allocate memory for game structure\n");
    return NULL;
  }
  g->nb_rows = 5;
  g->nb_cols = 5;

  g->direction = (direction **)calloc(g->nb_rows, sizeof(direction *));
  g->shape = (shape **)calloc(g->nb_rows, sizeof(shape *));
  if (g->direction == NULL || g->shape == NULL) {
    fprintf(stderr, "Error: Cannot allocate memory for board matrices\n");
    game_delete(g);
    return NULL;
  }

  for (uint i = 0; i < g->nb_rows; i++) {
    g->direction[i] = (direction *)calloc(g->nb_cols, sizeof(direction));
    g->shape[i] = (shape *)calloc(g->nb_cols, sizeof(shape));
    if (g->direction[i] == NULL || g->shape[i] == NULL) {
      fprintf(stderr, "Error: Memory allocation failed at row %u\n", i);
      game_delete(g);
      return NULL;
    }
  }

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
  game g = game_new(NULL, NULL);
  if (!g) return NULL;
  g->toundo = queue_new();
  g->toredo = queue_new();
  if (!g->toundo || !g->toredo) {
    if (g->toundo) queue_free(g->toundo);
    if (g->toredo) queue_free(g->toredo);
    game_delete(g);
    return NULL;
  }

  return g;
}
game game_copy(cgame g) {
  if (!g) {
    fprintf(stderr, "Erreur : le jeu source est NULL.\n");
    exit(EXIT_FAILURE);
  }

  // Allocation de la structure game
  game copie = malloc(sizeof(struct game_s));
  if (!copie) {
    fprintf(stderr, "Erreur : allocation mémoire échouée pour la copie.\n");
    exit(EXIT_FAILURE);
  }

  // Copie des attributs simples
  copie->nb_rows = g->nb_rows;
  copie->nb_cols = g->nb_cols;
  copie->wrapping = g->wrapping;

  // Allocation des tableaux direction et shape
  copie->direction = malloc(copie->nb_rows * sizeof(direction *));
  copie->shape = malloc(copie->nb_rows * sizeof(shape *));
  if (!copie->direction || !copie->shape) {
    fprintf(stderr, "Erreur : allocation mémoire échouée pour les tableaux.\n");
    free(copie->direction);
    free(copie->shape);
    free(copie);
    exit(EXIT_FAILURE);
  }

  // Allocation et copie des données dans les tableaux
  for (uint i = 0; i < copie->nb_rows; i++) {
    copie->direction[i] = malloc(copie->nb_cols * sizeof(direction));
    copie->shape[i] = malloc(copie->nb_cols * sizeof(shape));
    if (!copie->direction[i] || !copie->shape[i]) {
      fprintf(stderr, "Erreur : allocation mémoire échouée pour une ligne.\n");

      // Libération des ressources allouées en cas d'erreur
      for (uint j = 0; j <= i; j++) {
        free(copie->direction[j]);
        free(copie->shape[j]);
      }
      free(copie->direction);
      free(copie->shape);
      free(copie);
      exit(EXIT_FAILURE);
    }

    for (uint j = 0; j < copie->nb_cols; j++) {
      copie->direction[i][j] = g->direction[i][j];
      copie->shape[i][j] = g->shape[i][j];
    }
  }

  // Initialisation des piles à NULL
  copie->toundo = queue_new();
  copie->toredo = queue_new();

  return copie;
}

void game_delete(game g) {
  if (g == NULL) {
    return;
  }
  if (g->direction != NULL) {
    for (uint i = 0; i < g->nb_rows; i++) {
      if (g->direction[i] != NULL) {
        free(g->direction[i]);
      }
      if (g->shape[i]) {
        free(g->shape[i]);
      }
    }
    free(g->direction);
    free(g->shape);
  }

  if (g->toundo) {
    queue_free(g->toundo);
  }
  if (g->toredo) {
    queue_free(g->toredo);
  }

  free(g);
}

void game_set_piece_shape(game g, uint i, uint j, shape s) {
  if (g == NULL) {
    fprintf(stderr, "Error: NULL game pointer\n");
    return;
  }
  if (i >= g->nb_rows || j >= g->nb_cols) {
    fprintf(stderr, "Error: Invalid coordinates (i=%u, j=%u)\n", i, j);
    return;
  }

  g->shape[i][j] = s;
}

void game_set_piece_orientation(game g, uint i, uint j, direction o) {
  if (g == NULL) {
    fprintf(stderr, "Error: NULL game pointer\n");
    return;
  }
  if (i >= g->nb_rows || j >= g->nb_cols) {
    fprintf(stderr, "Error: Invalid coordinates (i=%u, j=%u)\n", i, j);
    return;
  }
  if (o < NORTH || o > WEST) {
    fprintf(stderr, "Error: Invalid direction (%d)\n", o);
    return;
  }

  g->direction[i][j] = o;
}
shape game_get_piece_shape(cgame g, uint i, uint j) {
  if (!g || i >= g->nb_rows || j >= g->nb_cols) exit(EXIT_FAILURE);
  return g->shape[i][j];
}

direction game_get_piece_orientation(cgame g, uint i, uint j) {
  if (!g || i >= g->nb_rows || j >= g->nb_cols) exit(EXIT_FAILURE);
  return g->direction[i][j];
}

void game_play_move(game g, uint i, uint j, int nb_quarter_turns) {
  if (!g || i >= g->nb_rows || j >= g->nb_cols) return;

  int new_orientation = (g->direction[i][j] + nb_quarter_turns) % 4;
  if (new_orientation < 0) new_orientation += 4;

  move *mv = malloc(sizeof(move));
  if (!mv) exit(EXIT_FAILURE);

  mv->i = i;
  mv->j = j;
  mv->prevor = g->direction[i][j];

  g->direction[i][j] = new_orientation;
  if (g->toundo != NULL) {
    queue_push_head(g->toundo, mv);
  } else {
    free(mv);
  }
  if (g->toredo) queue_clear_full(g->toredo, free);
}

bool game_won(cgame g) {
  if (g == NULL) {
    exit(EXIT_FAILURE);
  }
  if (!game_is_connected(g) || !game_is_well_paired(g)) {
    return false;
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

bool game_equal(cgame game1, cgame game2, bool ignore_orientation) {
  if (!game1 || !game2) return false;

  if (game1->nb_rows != game2->nb_rows || game1->nb_cols != game2->nb_cols) {
    return false;
  }
  if (game1->wrapping != game2->wrapping) {
    return false;
  }
  for (uint i = 0; i < game1->nb_rows; i++) {
    for (uint j = 0; j < game1->nb_cols; j++) {
      if (game1->shape[i][j] != game2->shape[i][j]) {
        return false;
      }
      if (!ignore_orientation &&
          game1->direction[i][j] != game2->direction[i][j]) {
        return false;
      }
    }
  }

  return true;
}
