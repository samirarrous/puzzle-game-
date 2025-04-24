#define _GNU_SOURCE /* for getline */

#include "game_tools.h"

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "game.h"
#include "game_aux.h"
#include "game_ext.h"
#include "game_struct.h"
#include "queue.h"


static uint _code[NB_SHAPES][NB_DIRS] = {
    {0b0000, 0b0000, 0b0000, 0b0000},  // EMPTY {" ", " ", " ", " "}
    {0b1000, 0b0100, 0b0010, 0b0001},  // ENDPOINT {"^", ">", "v", "<"},
    {0b1010, 0b0101, 0b1010, 0b0101},  // SEGMENT {"|", "-", "|", "-"},
    {0b1100, 0b0110, 0b0011, 0b1001},  // CORNER {"└", "┌", "┐", "┘"}
    {0b1101, 0b1110, 0b0111, 0b1011},  // TEE {"┴", "├", "┬", "┤"}
    {0b1111, 0b1111, 0b1111, 0b1111}   // CROSS {"+", "+", "+", "+"}
};

/* ************************************************************************** */

/** encode a shape and an orientation into an integer code */
static uint _encode_shape(shape s, direction o) { return _code[s][o]; }

/* ************************************************************************** */

/** decode an integer code into a shape and an orientation */
static bool _decode_shape(uint code, shape *s, direction *o) {
  assert(code >= 0 && code < 16);
  assert(s);
  assert(o);
  for (int i = 0; i < NB_SHAPES; i++)
    for (int j = 0; j < NB_DIRS; j++)
      if (code == _code[i][j]) {
        *s = i;
        *o = j;
        return true;
      }
  return false;
}

/* ************************************************************************** */

/** add an half-edge in the direction d */
static void _add_half_edge(game g, uint i, uint j, direction d) {
  assert(g);
  assert(i < game_nb_rows(g));
  assert(j < game_nb_cols(g));
  assert(d < NB_DIRS);

  shape s = game_get_piece_shape(g, i, j);
  direction o = game_get_piece_orientation(g, i, j);
  uint code = _encode_shape(s, o);
  uint mask = 0b1000 >> d;     // mask with half-edge in the direction d
  assert((code & mask) == 0);  // check there is no half-edge in the direction d
  uint newcode = code | mask;  // add the half-edge in the direction d
  shape news = EMPTY;
  direction newo = NORTH;
  bool ok = _decode_shape(newcode, &news, &newo);

  if (!ok) {
    return;  // Or handle error appropriately
  }
  game_set_piece_shape(g, i, j, news);
  game_set_piece_orientation(g, i, j, newo);
}

/* ************************************************************************** */

#define OPPOSITE_DIR(d) ((d + 2) % NB_DIRS)

/* ************************************************************************** */

/**
 * @brief Add an edge between two adjacent squares.
 * @details This is done by modifying the pieces of the two adjacent squares.
 * More precisely, we add an half-edge to each adjacent square, so as to build
 * an edge between these two squares.
 * @param g the game
 * @param i row index
 * @param j column index
 * @param d the direction of the adjacent square
 * @pre @p g must be a valid pointer toward a game structure.
 * @pre @p i < game height
 * @pre @p j < game width
 * @return true if an edge can be added, false otherwise
 */
static bool _add_edge(game g, uint i, uint j, direction d) {
  assert(g);
  assert(i < game_nb_rows(g));
  assert(j < game_nb_cols(g));
  assert(d < NB_DIRS);

  uint nexti, nextj;
  bool next = game_get_ajacent_square(g, i, j, d, &nexti, &nextj);
  if (!next) return false;

  // check if the two half-edges are free
  bool he = game_has_half_edge(g, i, j, d);
  if (he) return false;
  bool next_he = game_has_half_edge(g, nexti, nextj, OPPOSITE_DIR(d));
  if (next_he) return false;

  _add_half_edge(g, i, j, d);
  _add_half_edge(g, nexti, nextj, OPPOSITE_DIR(d));

  return true;
}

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
  FILE *file = fopen(filename, "w");
  if (!file) {
    fprintf(stderr, "Erreur : Impossible de créer le fichier %s\n", filename);
    exit(EXIT_FAILURE);
  }
  fprintf(file, "%u %u %u\n", game_nb_rows(g), game_nb_cols(g),
          game_is_wrapping(g) ? 1 : 0);  // Convertir bool → 0/1

  // Écrire la grille caractère par caractère
  for (uint i = 0; i < game_nb_rows(g); i++) {
    for (uint j = 0; j < game_nb_cols(g); j++) {
      shape s = game_get_piece_shape(g, i, j);
      direction d = game_get_piece_orientation(g, i, j);

      fprintf(file, "%c%c", shape_to_char(s), direction_to_char(d));
      if (j < game_nb_cols(g) - 1) {
        fprintf(file, " ");
      }
    }
    fprintf(file, "\n");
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

static bool _solve_recursive(game g, uint i, uint j, uint *count, bool *found) {
  uint nb_rows = game_nb_rows(g);
  uint nb_cols = game_nb_cols(g);

  if (i >= nb_rows) {
    if (game_won(g)) {
      if (count) (*count)++;
      if (found) *found = true;
      return true;
    }
    return false;
  }

  uint next_i = i;
  uint next_j = j + 1;
  if (next_j >= nb_cols) {
    next_i++;
    next_j = 0;
  }

  shape s = game_get_piece_shape(g, i, j);

  if (s == EMPTY) {
    return _solve_recursive(g, next_i, next_j, count, found);
  }

  // If the piece is SEGMENT or CROSS, avoid symmetries
  int max_dirs = NB_DIRS;
  if (s == SEGMENT) max_dirs = 2;  // SEGMENT has symmetry every 2 quarter turns
  if (s == CROSS) max_dirs = 1;    // CROSS has symmetry for all orientations

  // Test all possible orientations
  for (direction d = 0; d < max_dirs; d++) {
    // Changer l'orientation de la pièce
    game_set_piece_orientation(g, i, j, d);

    bool valid = true;

    // Vérifications selon la position de la pièce :
    if (i == 0 &&
        j !=
            0) {  // Première ligne, colonne non nulle : vérifier seulement WEST
      if (game_check_edge(g, i, j, WEST) == MISMATCH) {
        valid = false;
      }
    } else if (j == 0 && i != 0) {  // Première colonne, ligne non nulle :
                                    // vérifier seulement NORTH
      if (game_check_edge(g, i, j, NORTH) == MISMATCH) {
        valid = false;
      }
    } else if (i != 0 && j != 0) {  // Ni première ligne ni première colonne :
                                    // vérifier NORTH et WEST
      if (game_check_edge(g, i, j, NORTH) == MISMATCH ||
          game_check_edge(g, i, j, WEST) == MISMATCH) {
        valid = false;
      }
    }

    // Si la configuration est valide, continuer la résolution récursive
    if (valid) {
      _solve_recursive(g, next_i, next_j, count, found);

      // Si nous cherchons une seule solution et que nous l'avons trouvée,
      // arrêter
      if (found && *found) {
        return true;
      }
    }
  }

  return false;
}

uint game_nb_solutions(cgame g) {
  if (!g) return 0;

  // On crée une copie du jeu pour ne pas modifier l'original
  game copy = game_copy(g);
  if (!copy) return 0;

  // On initialise le compteur
  uint count = 0;

  // On lance la récursion
  _solve_recursive(copy, 0, 0, &count, NULL);

  // On libère la copie
  game_delete(copy);

  return count;
}

bool game_solve(game g) {
  if (!g) return false;
  game g2 = game_copy(g);
  // On initialise le flag
  bool found = false;
  // On lance la récursion
  _solve_recursive(g2, 0, 0, NULL, &found);

  if (found) {
    for (int i = 0; i < game_nb_rows(g); i++) {
      for (int j = 0; j < game_nb_cols

                      (g);
           j++) {
        game_set_piece_orientation(g, i, j,
                                   game_get_piece_orientation(g2, i, j));
      }
    }
  }
  return found;
}