#include "game.h"

#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "game_aux.h"
#include "game_ext.h"
#include "game_struct.h"
#include "queue.h"

// Crée un nouveau jeu avec des formes et orientations spécifiées.
game game_new(shape *shapes, direction *orientations) {
  game g = (game)malloc(sizeof(struct game_s));
  if (g == NULL) {
    fprintf(stderr,
            "Erreur : Impossible d'allouer de la mémoire pour la structure du "
            "jeu\n");
    exit(EXIT_FAILURE);
  }
  g->nb_rows = 5;  // Nombre de lignes.
  g->nb_cols = 5;  // Nombre de colonnes.

  // Allocation des tableaux pour les directions et les formes.
  g->direction = malloc(game_nb_rows(g) * sizeof(direction *));
  g->shape = malloc(game_nb_rows(g) * sizeof(shape *));
  if (g->direction == NULL || g->shape == NULL) {
    fprintf(stderr,
            "Erreur : Impossible d'allouer de la mémoire pour les matrices du "
            "plateau\n");
    game_delete(g);
    exit(EXIT_FAILURE);
  }

  // Allocation pour chaque ligne.
  for (uint i = 0; i < game_nb_rows(g); i++) {
    g->direction[i] = malloc(game_nb_cols(g) * sizeof(direction));
    g->shape[i] = malloc(game_nb_cols(g) * sizeof(shape));
    if (g->direction[i] == NULL || g->shape[i] == NULL) {
      fprintf(stderr, "Erreur : Allocation mémoire échouée à la ligne %u\n", i);
      game_delete(g);
      exit(EXIT_FAILURE);
    }
  }

  // Initialisation des formes et orientations.
  for (uint i = 0; i < game_nb_rows(g); i++) {
    for (uint j = 0; j < game_nb_cols(g); j++) {
      uint index = i * game_nb_cols(g) + j;
      g->shape[i][j] =
          (shapes != NULL) ? shapes[index] : EMPTY;  // Défaut : EMPTY.
      g->direction[i][j] = (orientations != NULL) ? orientations[index]
                                                  : NORTH;  // Défaut : NORTH.
    }
  }

  return g;
}

// Crée un jeu vide.
game game_new_empty(void) {
  game g = game_new(NULL, NULL);
  if (g == NULL) {
    exit(EXIT_FAILURE);
  }
  g->toundo = queue_new();
  g->toredo = queue_new();
  if (!g->toundo || !g->toredo) {
    game_delete(g);
    exit(EXIT_FAILURE);
  }

  return g;
}

// Copie un jeu.
game game_copy(cgame g) {
  if (!g) {
    fprintf(stderr, "Erreur : Le jeu source est NULL.\n");
    exit(EXIT_FAILURE);
  }

  game copie = malloc(sizeof(struct game_s));
  if (!copie) {
    fprintf(stderr, "Erreur : Allocation mémoire échouée pour la copie.\n");
    exit(EXIT_FAILURE);
  }

  // Copie des dimensions et des attributs.
  copie->nb_rows = game_nb_rows(g);
  copie->nb_cols = game_nb_cols(g);
  copie->wrapping = game_is_wrapping(g);

  // Allocation des tableaux direction et shape.
  copie->direction = malloc(copie->nb_rows * sizeof(direction *));
  copie->shape = malloc(copie->nb_rows * sizeof(shape *));
  if (!copie->direction || !copie->shape) {
    fprintf(stderr, "Erreur : Allocation mémoire échouée pour les tableaux.\n");
    game_delete(copie);
    exit(EXIT_FAILURE);
  }

  // Copie des données des tableaux.
  for (uint i = 0; i < copie->nb_rows; i++) {
    copie->direction[i] = malloc(copie->nb_cols * sizeof(direction));
    copie->shape[i] = malloc(copie->nb_cols * sizeof(shape));
    if (!copie->direction[i] || !copie->shape[i]) {
      fprintf(stderr, "Erreur : Allocation mémoire échouée pour une ligne.\n");
      game_delete(copie);
      exit(EXIT_FAILURE);
    }

    for (uint j = 0; j < copie->nb_cols; j++) {
      copie->direction[i][j] = g->direction[i][j];
      copie->shape[i][j] = g->shape[i][j];
    }
  }

  copie->toundo = queue_new();
  copie->toredo = queue_new();

  return copie;
}

// Supprime un jeu et libère la mémoire.
void game_delete(game g) {
  if (g == NULL) {
    exit(EXIT_FAILURE);
  }
  if (g->direction != NULL) {
    for (uint i = 0; i < game_nb_rows(g); i++) {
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

// Définit la forme d'une pièce.
void game_set_piece_shape(game g, uint i, uint j, shape s) {
  if (g == NULL) {
    fprintf(stderr, "Erreur : Pointeur de jeu NULL\n");
    return;
  }
  if (i >= game_nb_rows(g) || j >= game_nb_cols(g)) {
    fprintf(stderr, "Erreur : Coordonnées invalides (i=%u, j=%u)\n", i, j);
    return;
  }

  g->shape[i][j] = s;
}

// Définit l'orientation d'une pièce.
void game_set_piece_orientation(game g, uint i, uint j, direction o) {
  if (g == NULL) {
    fprintf(stderr, "Erreur : Pointeur de jeu NULL\n");
    exit(EXIT_FAILURE);
  }
  if (i >= game_nb_rows(g) || j >= game_nb_cols(g)) {
    fprintf(stderr, "Erreur : Coordonnées invalides\n");
    exit(EXIT_FAILURE);
  }
  if (o < NORTH || o > WEST) {
    fprintf(stderr, "Erreur : Orientation invalide (%d)\n", o);
    exit(EXIT_FAILURE);
  }

  g->direction[i][j] = o;
}

// Récupère la forme d'une pièce.
shape game_get_piece_shape(cgame g, uint i, uint j) {
  if (!g || i >= game_nb_rows(g) || j >= game_nb_cols(g)) exit(EXIT_FAILURE);
  return g->shape[i][j];
}

// Récupère l'orientation d'une pièce.
direction game_get_piece_orientation(cgame g, uint i, uint j) {
  if (!g || i >= game_nb_rows(g) || j >= game_nb_cols(g)) exit(EXIT_FAILURE);
  return g->direction[i][j];
}

// Joue un mouvement.
void game_play_move(game g, uint i, uint j, int nb_quarter_turns) {
  if (!g || i >= game_nb_rows(g) || j >= game_nb_cols(g)) return;

  int new_orientation = (g->direction[i][j] + nb_quarter_turns) % 4;
  if (new_orientation < 0) new_orientation += 4;
  // stocker le mouvement dans la pile undo.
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

// Vérifie si le jeu est gagné.
bool game_won(cgame g) {
  if (g == NULL) {
    exit(EXIT_FAILURE);
  }
  if (!game_is_connected(g) || !game_is_well_paired(g)) {
    return false;
  }
  return true;
}

// Réinitialise les orientations.
void game_reset_orientation(game g) {
  if (g == NULL) {
    exit(EXIT_FAILURE);
  }
  for (uint i = 0; i < game_nb_cols(g); i++) {
    for (uint j = 0; j < game_nb_rows(g); j++) {
      g->direction[i][j] = NORTH;
    }
  }
}

// Mélange les orientations.
void game_shuffle_orientation(game g) {
  if (g == NULL) {
    fprintf(stderr,
            "Erreur : pointeur NULL passé à game_shuffle_orientation.\n");
    exit(EXIT_FAILURE);
  }

  // Parcourir chaque cellule du jeu
  for (uint i = 0; i < game_nb_rows(g); i++) {    // Boucle sur les lignes
    for (uint j = 0; j < game_nb_cols(g); j++) {  // Boucle sur les colonnes
      g->direction[i][j] =
          rand() % NB_DIRS;  // Assigner une direction aléatoire
    }
  }
}

// Compare deux jeux pour vérifier s'ils sont identiques.
bool game_equal(cgame game1, cgame game2, bool ignore_orientation) {
  if (!game1 || !game2) return false;

  if (game_nb_rows(game1) != game_nb_rows(game2) ||
      game_nb_cols(game1) != game_nb_cols(game2) ||
      game_is_wrapping(game1) != game_is_wrapping(game2)) {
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
