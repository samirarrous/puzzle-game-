#ifndef GAME_STRUCT_H
#define GAME_STRUCT_H

#include <stdbool.h>
#include <stdint.h>

#include "game.h"
#include "game_aux.h"
#include "queue.h"

// Definition de la structure principale du jeu
typedef struct game_s {
  shape **shape;          // Tableau 2D contenant les formes du jeu (chaque case
                          // represente une forme)
  direction **direction;  // Tableau 2D contenant les directions associees aux
                          // formes du jeu
  uint nb_rows;           // Nombre de lignes dans la grille du jeu
  uint nb_cols;           // Nombre de colonnes dans la grille du jeu
  bool wrapping;  // Indicateur pour savoir si la grille du jeu est "wrapping"
                  // (c'est-a-dire si elle se boucle sur elle-meme)
  queue *
      toundo;  // Pointeur vers une pile pour gerer les actions a annuler (undo)
  queue *
      toredo;  // Pointeur vers une pile pour gerer les actions a refaire (redo)
} game_s;

#endif
