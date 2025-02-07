#define _GNU_SOURCE /* for getline */

#include "game_tools.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <assert.h>
#include "game.h"
#include "game_aux.h"
#include "game_ext.h"
#include "game_struct.h"
#include "queue.h"
#include "add_edge.c"


static shape char_to_shape(char c) {
  switch (c) {
    case 'E':
      return EMPTY;
    case 'N':
      return ENDPOINT;
    case 'S':
      return SEGMENT;
    case 'C':
      return CORNER;
    case 'T':
      return TEE;
    case 'X':
      return CROSS;
    default:
      return EMPTY;
  }
}

static char shape_to_char(shape s) {
  switch (s) {
    case EMPTY:
      return 'E';
    case ENDPOINT:
      return 'N';
    case SEGMENT:
      return 'S';
    case CORNER:
      return 'C';
    case TEE:
      return 'T';
    case CROSS:
      return 'X';
    default:
      return 'E';
  }
}

static char direction_to_char(direction d) {
  switch (d) {
    case NORTH:
      return 'N';
    case EAST:
      return 'E';
    case SOUTH:
      return 'S';
    case WEST:
      return 'W';
    default:
      return 'N';
  }
}

static direction char_to_direction(char c) {
  switch (c) {
    case 'N':
      return NORTH;
    case 'E':
      return EAST;
    case 'S':
      return SOUTH;
    case 'W':
      return WEST;
    default:
      return NORTH;
  }
}

game game_load(char* filename) {
 FILE* file = fopen(filename, "r");
 if (!file) {
 fprintf(stderr, "Error: Cannot open file %s\n", filename);
 exit(EXIT_FAILURE);
 }

 uint nb_rows, nb_cols, wrapping;
 int ret = fscanf(file, "%u %u %u", &nb_rows, &nb_cols, &wrapping);
 assert(ret == 3);
 bool res_wrapping = (wrapping != 0);

 shape* shapes = malloc(nb_rows * nb_cols * sizeof(shape));
 direction* dirs = malloc(nb_rows * nb_cols * sizeof(direction));

 // Correction 3: Appel des fonctions renommées
 for (uint i = 0; i < nb_rows; i++) {
 for (uint j = 0; j < nb_cols; j++) {
 char s, d;
 ret = fscanf(file, " %c%c", &s, &d);
 assert(ret == 2);
 shapes[i * nb_cols + j] = char_to_shape(s);
 dirs[i * nb_cols + j] = char_to_direction(d);
 }
 }

 fclose(file);
 game g = game_new_ext(nb_rows, nb_cols, shapes, dirs, res_wrapping);
 free(shapes);
 free(dirs);
 return g;
}


void game_save(cgame g, char* filename) {
 FILE* file = fopen(filename, "w");
 if (!file) {
 fprintf(stderr, "Erreur : Impossible de créer le fichier %s\n", filename);
 exit(EXIT_FAILURE);
 }

 // Écrire les métadonnées (lignes, colonnes, wrapping)
 fprintf(file, "%u %u %u\n", 
 game_nb_rows(g), 
 game_nb_cols(g), 
 game_is_wrapping(g) ? 1 : 0); // Convertir bool → 0/1

 // Écrire la grille caractère par caractère
 for (uint i = 0; i < game_nb_rows(g); i++) {
 for (uint j = 0; j < game_nb_cols(g); j++) {
 // Récupérer la forme et l'orientation
 shape s = game_get_piece_shape(g, i, j);
 direction d = game_get_piece_orientation(g, i, j);

 // Écrire la paire de caractères (ex: "CW", "TN")
 fprintf(file, "%c%c", shape_to_char(s), direction_to_char(d));
 
 // Ajouter un espace sauf après la dernière colonne
 if (j < game_nb_cols(g) - 1) {
 fprintf(file, " ");
 }
 }
 fprintf(file, "\n"); // Nouvelle ligne après chaque ligne
 }

 fclose(file);
}

game game_random(uint nb_rows, uint nb_cols, bool wrapping, uint nb_empty,
                 uint nb_extra) {
  if (nb_rows * nb_cols < 2 || nb_empty > (nb_rows * nb_cols - 2)) return NULL;

  game g = game_new_empty_ext(nb_rows, nb_cols, wrapping);
  if (!g) return NULL;

  // Placement initial de deux endpoints
  uint i, j, ni, nj;
  direction d;
  bool placed = false;
  for (int attempts = 0; attempts < 100; attempts++) {
    i = rand() % nb_rows;
    j = rand() % nb_cols;
    d = rand() % NB_DIRS;
    if (game_get_ajacent_square(g, i, j, d, &ni, &nj)) {
      game_set_piece_shape(g, i, j, ENDPOINT);
      game_set_piece_orientation(g, i, j, d);
      game_set_piece_shape(g, ni, nj, ENDPOINT);
      game_set_piece_orientation(g, ni, nj, OPPOSITE_DIR(d));
      placed = true;
      break;
    }
  }
  if (!placed) {
    game_delete(g);
    return NULL;
  }

  // Expansion
  int desired = nb_rows * nb_cols - nb_empty;
  int current = 2;
  while (current < desired) {
    // Collecte des candidats
    typedef struct {
      uint i, j;
      direction d;
    } Candidate;
    Candidate *candidates = NULL;
    size_t count = 0;

    for (uint x = 0; x < nb_rows; x++)
      for (uint y = 0; y < nb_cols; y++)
        if (game_get_piece_shape(g, x, y) != EMPTY)
          for (direction dir = 0; dir < NB_DIRS; dir++)
            if (!game_has_half_edge(g, x, y, dir)) {
              uint adj_i, adj_j;
              if (game_get_ajacent_square(g, x, y, dir, &adj_i, &adj_j) &&
                  game_get_piece_shape(g, adj_i, adj_j) == EMPTY) {
                candidates =
                    realloc(candidates, (count + 1) * sizeof(Candidate));
                candidates[count++] = (Candidate){x, y, dir};
              }
            }

    if (count == 0) {
      game_delete(g);
      free(candidates);
      return NULL;
    }
    size_t idx = rand() % count;
    Candidate sel = candidates[idx];
    if (_add_edge(g, sel.i, sel.j, sel.d))
      current++;
    else {
      game_delete(g);
      free(candidates);
      return NULL;
    }
    free(candidates);
  }

  // Ajout de cycles
  for (uint e = 0; e < nb_extra; e++) {
    typedef struct {
      uint i, j;
      direction d;
    } ExtraCandidate;
    ExtraCandidate *extras = NULL;
    size_t count = 0;

    for (uint x = 0; x < nb_rows; x++)
      for (uint y = 0; y < nb_cols; y++)
        if (game_get_piece_shape(g, x, y) != EMPTY)
          for (direction dir = 0; dir < NB_DIRS; dir++)
            if (!game_has_half_edge(g, x, y, dir)) {
              uint adj_i, adj_j;
              if (game_get_ajacent_square(g, x, y, dir, &adj_i, &adj_j) &&
                  game_get_piece_shape(g, adj_i, adj_j) != EMPTY &&
                  !game_has_half_edge(g, adj_i, adj_j, OPPOSITE_DIR(dir))) {
                extras = realloc(extras, (count + 1) * sizeof(ExtraCandidate));
                extras[count++] = (ExtraCandidate){x, y, dir};
              }
            }

    if (count == 0) break;
    size_t idx = rand() % count;
    ExtraCandidate sel = extras[idx];
    _add_edge(g, sel.i, sel.j, sel.d);
    free(extras);
  }

  return g;
}