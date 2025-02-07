#define _GNU_SOURCE /* for getline */

#include "game_tools.h"

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "add_edge.c"
#include "game.h"
#include "game_aux.h"
#include "game_ext.h"
#include "game_struct.h"
#include "queue.h"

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
      exit(EXIT_FAILURE);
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
      exit(EXIT_FAILURE);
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
      exit(EXIT_FAILURE);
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
      exit(EXIT_FAILURE);
  }
}

game game_load(char *filename) {
  FILE *file = fopen(filename, "r");
  if (!file) {
    fprintf(stderr, "Error: Unable to open file %s for reading.\n", filename);
    return NULL;
  }

  uint nb_rows, nb_cols;
  int wrapping_int;
  if (fscanf(file, "%u %u %d", &nb_rows, &nb_cols, &wrapping_int) != 3) {
    fclose(file);
    return NULL;
  }

  game g = game_new_empty_ext(nb_rows, nb_cols, wrapping_int ? true : false);
  if (!g) {
    fclose(file);
    return NULL;
  }

  for (uint i = 0; i < nb_rows; i++) {
    for (uint j = 0; j < nb_cols; j++) {
      char shape_char, dir_char;
      if (fscanf(file, " %c%c", &shape_char, &dir_char) != 2) {
        game_delete(g);
        fclose(file);
        return NULL;
      }
      shape s = char_to_shape(shape_char);
      direction d = char_to_direction(dir_char);
      game_set_piece_shape(g, i, j, s);
      game_set_piece_orientation(g, i, j, d);
    }
  }

  fclose(file);
  return g;
}

void game_save(cgame g, char *filename) {
  // Ouvrir le fichier en mode écriture
  FILE *file = fopen(filename, "w");
  if (!file) {
    fprintf(stderr, "Error: Unable to open file %s for writing.\n", filename);
    return;  // Aucune ressource allouée ici, donc pas besoin de libérer quoi
             // que ce soit
  }

  // Écrire les métadonnées (nombre de lignes, nombre de colonnes, wrapping)
  uint nb_rows = game_nb_rows(g);
  uint nb_cols = game_nb_cols(g);
  bool wrapping = game_is_wrapping(g);

  if (fprintf(file, "%u %u %d\n", nb_rows, nb_cols, wrapping ? 1 : 0) <= 0) {
    fclose(file);  // Libérer la ressource fichier en cas d'erreur
    fprintf(stderr, "Error: Failed to write metadata to file %s.\n", filename);
    return;
  }

  // Parcourir la grille et écrire chaque pièce dans le fichier
  for (uint i = 0; i < nb_rows; i++) {
    for (uint j = 0; j < nb_cols; j++) {
      shape s = game_get_piece_shape(g, i, j);
      direction d = game_get_piece_orientation(g, i, j);

      // Écrire la paire forme-orientation dans le fichier
      if (fprintf(file, "%c%c ", shape_to_char(s), direction_to_char(d)) < 0) {
        fclose(file);  // Libérer la ressource fichier en cas d'erreur
        fprintf(stderr, "Error: Failed to write piece (%c,%c) to file %s.\n",
                shape_to_char(s), direction_to_char(d), filename);
        return;
      }
    }
    // Ajouter une nouvelle ligne après chaque ligne de la grille
    if (fprintf(file, "\n") < 0) {
      fclose(file);  // Libérer la ressource fichier en cas d'erreur
      fprintf(stderr, "Error: Failed to write newline to file %s.\n", filename);
      return;
    }
  }

  // Fermer le fichier proprement
  if (fclose(file) != 0) {
    fprintf(stderr, "Error: Failed to close file %s properly.\n", filename);
  }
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