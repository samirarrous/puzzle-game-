#include "game_ext.h"

#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "game.h"
#include "game_aux.h"
#include "game_ext.h"
#include "game_struct.h"

/**
 * Crée une nouvelle instance de jeu, alloue la mémoire nécessaire pour les
 * structures, initialise les formes et orientations des pièces, et gère les cas
 * d'erreur. Utilise des valeurs par défaut si les données ne sont pas fournies.
 */
game game_new_ext(uint nb_rows, uint nb_cols, shape *shapes,
                  direction *orientations, bool wrapping) {
  if (nb_rows == 0 || nb_cols == 0) {
    fprintf(stderr, "Erreur : Les dimensions sont invalides.\n");
    exit(EXIT_FAILURE);
  }

  // Allocation de la structure principale du jeu.
  game g = malloc(sizeof(struct game_s));
  if (g == NULL) {
    exit(EXIT_FAILURE);
  }

  // Initialisation des dimensions et du mode wrapping.
  g->nb_rows = nb_rows;
  g->nb_cols = nb_cols;
  g->wrapping = wrapping;

  // Allocation des tableaux pour les directions et les formes des pièces.
  g->direction = malloc(nb_rows * sizeof(direction *));
  if (g->direction == NULL) {
    free(g);
    exit(EXIT_FAILURE);
  }

  g->shape = malloc(nb_rows * sizeof(shape *));
  if (g->shape == NULL) {
    free(g->direction);
    free(g);
    exit(EXIT_FAILURE);
  }

  // Initialisation des tableaux pour chaque ligne.
  for (uint i = 0; i < nb_rows; i++) {
    g->direction[i] = malloc(nb_cols * sizeof(direction));
    if (g->direction[i] == NULL) {
      for (uint j = 0; j < i; j++) {
        free(g->direction[j]);
      }
      free(g->direction);
      free(g->shape);
      free(g);
      exit(EXIT_FAILURE);
    }
    g->shape[i] = malloc(nb_cols * sizeof(shape));
    if (g->shape[i] == NULL) {
      for (uint j = 0; j < i; j++) {
        free(g->shape[j]);
      }
      for (uint i = 0; i < nb_rows; i++) {
        if (g->direction[i] != NULL) {
          free(g->direction[i]);
        }
      }
      free(g->direction);
      free(g->shape);
      free(g);
      exit(EXIT_FAILURE);
    }

    // Remplissage des tableaux avec les formes et orientations par défaut ou
    // fournies.
    for (uint j = 0; j < nb_cols; j++) {
      g->shape[i][j] = shapes ? shapes[i * nb_cols + j] : EMPTY;
      g->direction[i][j] = orientations ? orientations[i * nb_cols + j] : NORTH;
    }
  }

  // Initialisation des piles pour gérer les coups annulés/refaits.
  g->toundo = queue_new();
  if (g->toundo == NULL) {
    game_delete(g);
    exit(EXIT_FAILURE);
  }

  g->toredo = queue_new();
  if (g->toredo == NULL) {
    game_delete(g);
    exit(EXIT_FAILURE);
  }

  return g;
}

/**
 * Crée une instance de jeu vide en utilisant des valeurs par défaut pour les
 * formes et orientations.
 */
game game_new_empty_ext(uint nb_rows, uint nb_cols, bool wrapping) {
  return game_new_ext(nb_rows, nb_cols, NULL, NULL, wrapping);
}

/**
 * Retourne si le jeu utilise le mode wrapping ou non.
 */
bool game_is_wrapping(cgame g) {
  if (g == NULL) {
    exit(EXIT_FAILURE);
  }
  return g->wrapping;
}

/**
 * Retourne le nombre de colonnes du jeu.
 */
uint game_nb_cols(cgame g) {
  if (g == NULL) {
    exit(EXIT_FAILURE);
  }
  return g->nb_cols;
}

/**
 * Retourne le nombre de lignes du jeu.
 */
uint game_nb_rows(cgame g) {
  if (g == NULL) {
    exit(EXIT_FAILURE);
  }
  return g->nb_rows;
}

/**
 * Annule le dernier coup effectué, restaure l'état précédent et enregistre ce
 * coup dans la pile des coups refaits.
 */
void game_undo(game g) {
  if (g == NULL || queue_is_empty(g->toundo)) {
    return;
  }

  // Récupération du dernier coup effectué.
  move *last_move = queue_pop_head(g->toundo);
  if (last_move == NULL) {
    return;
  }

  // Création d'un mouvement pour sauvegarder l'état avant restauration.
  move *redo_move = malloc(sizeof(move));
  if (redo_move == NULL) {
    free(last_move);  // Libération de `last_move` en cas d'échec d'allocation
                      // pour `redo_move`.
    return;
  }

  // Mise à jour de l'orientation et enregistrement dans la pile redo.
  redo_move->i = last_move->i;
  redo_move->j = last_move->j;
  redo_move->prevor = g->direction[last_move->i][last_move->j];
  g->direction[last_move->i][last_move->j] = last_move->prevor;

  queue_push_head(g->toredo, redo_move);

  // Libération du mouvement précédent.
  free(last_move);  // Libération de `last_move` après avoir effectué l'undo.
}

/**
 * Rejoue le dernier coup annulé, restaure l'état précédent et enregistre ce
 * coup dans la pile des coups annulés.
 */
void game_redo(game g) {
  if (g == NULL || g->toredo == NULL) {
    fprintf(stderr, "Aucun coup à rejouer\n");
    return;
  }

  // Récupération du dernier coup annulé.
  move *last_undone_move = queue_pop_head(g->toredo);
  if (last_undone_move == NULL) {
    fprintf(stderr, "Erreur : aucun coup disponible\n");
    return;
  }

  // Vérification de la validité des indices du mouvement.
  if (last_undone_move->i >= game_nb_rows(g) ||
      last_undone_move->j >= game_nb_cols(g) || last_undone_move->i < 0 ||
      last_undone_move->j < 0) {
    fprintf(stderr, "Erreur : indices de mouvement invalides\n");
    free(last_undone_move);  // Libération de `last_undone_move` en cas d'erreur
                             // d'indice.
    return;
  }

  // Création d'un mouvement pour sauvegarder l'état avant restauration.
  move *undo_move = malloc(sizeof(move));
  if (undo_move == NULL) {
    fprintf(stderr, "Erreur d'allocation mémoire\n");
    free(last_undone_move);  // Libération de `last_undone_move` en cas d'erreur
                             // d'allocation.
    exit(EXIT_FAILURE);
  }

  undo_move->i = last_undone_move->i;
  undo_move->j = last_undone_move->j;
  undo_move->prevor = g->direction[last_undone_move->i][last_undone_move->j];

  // Mise à jour de l'orientation et enregistrement dans la pile undo.
  g->direction[last_undone_move->i][last_undone_move->j] =
      last_undone_move->prevor;
  queue_push_head(g->toundo, undo_move);

  // Libération des mouvements.
  free(last_undone_move);  // Libération du mouvement annulé après l'avoir
                           // refait.
  free(undo_move);         // Libération du mouvement enregistré dans l'undo.
}
