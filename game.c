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


void game_delete(game g) {
  if (!g) {
    return;
  }
  if (g->direction) {
    for (uint i = 0; i < g->nb_rows; i++) {
      if (g->direction[i]) {
        free(g->direction[i]);
      }
    }
    free(g->direction);
  }

  if (g->shape) {
    for (uint i = 0; i < g->nb_rows; i++) {
      if (g->shape[i]) {
        free(g->shape[i]);
      }
    }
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

direction game_get_piece_orientation(cgame g, uint i, uint j) {
  if (g == NULL) {
    exit(EXIT_FAILURE);
  }
  if (i >= g->nb_cols || j >= g->nb_rows) {
    fprintf(stderr, "Invalid coordinates\n");
    exit(EXIT_FAILURE);
  }
  return g->direction[i][j];
}

shape game_get_piece_shape(cgame g, uint i, uint j) {
  if (g == NULL) {
    fprintf(stderr, "error, pointer is not valid\n");
    exit(EXIT_FAILURE);
  }
  if (i >= g->nb_cols || j >= g->nb_rows) {
    fprintf(stderr, "Invalid coordinates\n");
    exit(EXIT_FAILURE);
  }
  return g->shape[i][j];
}

void game_play_move(game g, uint i, uint j, int nb_turns) {
  if (!g || i >= g->nb_rows || j >= g->nb_cols) return;
  // Vider l'historique redo car on ne peut plus l'utiliser
  if (g->toredo) {
    queue_clear_full(g->toredo, free);
  }

  // Appliquer le mouvement
  int new_orientation = (g->direction[i][j] + nb_turns) % 4;
  if (new_orientation < 0) new_orientation += 4;
  g->direction[i][j] = new_orientation;

  // Ajouter le mouvement à l'historique
  
}
// function made by anis
bool game_won(cgame g) {
  if (g == NULL) {
    fprintf(stderr, "game does not exist");
    exit(EXIT_FAILURE);
  }

  // Vérifie si toutes les pièces sont bien connectées
  if (!game_is_connected(g)) {
    return false;
  }

  // Vérifie si toutes les pièces sont bien appariées
  if (!game_is_well_paired(g)) {
    return false;
  }

  return true;
}

void game_reset_orientation(game g) {
  check_game_exists(g);

  for (int i = 0; i < g->nb_rows; i++) {
    for (int j = 0; j < g->nb_cols; j++) {
      g->direction[i][j] = NORTH;
    }
  }
}
void game_shuffle_orientation(game g) {
  check_game_exists(g);
  for (int i = 0; i < g->nb_rows; i++) {
    for (int j = 0; j < g->nb_cols; j++) {
      int random = rand() % 4;
      switch (random) {
        case 0:
          g->direction[i][j] = NORTH;
          break;
        case 1:
          g->direction[i][j] = EAST;
          break;
        case 2:
          g->direction[i][j] = SOUTH;
          break;
        case 3:
          g->direction[i][j] = WEST;
          break;
      }
    }
  }
}

bool game_equal(cgame game1, cgame game2, bool ignore_orientation) {
  if (!game1 || !game2) return false;

  // Vérifier les dimensions
  if (game1->nb_rows != game2->nb_rows || game1->nb_cols != game2->nb_cols) {
    return false;
  }
  if (game1->wrapping != game2->wrapping) {
    return false;
  }
  // Comparer chaque case
  for (uint i = 0; i < game1->nb_rows; i++) {
    for (uint j = 0; j < game1->nb_cols; j++) {
      // Vérifier les formes
      if (game1->shape[i][j] != game2->shape[i][j]) {
        return false;
      }

      // Vérifier les orientations si nécessaire
      if (!ignore_orientation && game1->direction[i][j] != game2->direction[i][j]) {
        return false;
      }
    }
  }

  return true;
}
