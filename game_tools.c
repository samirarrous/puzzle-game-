#define _GNU_SOURCE /* for getline */

#include "game_tools.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "game.h"
#include "game_aux.h"
#include "game_ext.h"
#include "game_struct.h"
#include "queue.h"

static shape char_to_shape(char c) {
  switch (c) {
    case 'E': return EMPTY;
    case 'N': return ENDPOINT;
    case 'S': return SEGMENT;
    case 'C': return CORNER;
    case 'T': return TEE;
    case 'X': return CROSS;
    default: return EMPTY;
  }
}

static char shape_to_char(shape s) {
    switch (s) {
        case EMPTY: return 'E';
        case ENDPOINT: return 'N';
        case SEGMENT: return 'S';
        case CORNER: return 'C';
        case TEE: return 'T';
        case CROSS: return 'X';
        default: return 'E';
    }
}

static char direction_to_char(direction d) {
    switch (d) {
        case NORTH: return 'N';
        case EAST: return 'E';
        case SOUTH: return 'S';
        case WEST: return 'W';
        default: return 'N';
    }
}

static direction char_to_direction(char c) {
  switch (c) {
    case 'N': return NORTH;
    case 'E': return EAST;
    case 'S': return SOUTH;
    case 'W': return WEST;
    default: return NORTH;
  }
}

game game_load(char* filename) {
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

void game_save(cgame g, char* filename) {
    FILE *file = fopen(filename, "w");
    if (!file) {
        fprintf(stderr, "Error: Unable to open file %s for writing.\n", filename);
        return;
    }

    fprintf(file, "%u %u %d\n", game_nb_rows(g), game_nb_cols(g), game_is_wrapping(g) ? 1 : 0);
    for (uint i = 0; i < game_nb_rows(g); i++) {
        for (uint j = 0; j < game_nb_cols(g); j++) {
            shape s = game_get_piece_shape(g, i, j);
            direction d = game_get_piece_orientation(g, i, j);
            fprintf(file, "%c%c ", shape_to_char(s), direction_to_char(d));
        }
        fprintf(file, "\n");
    }

    fclose(file);
}

game game_random(uint nb_rows, uint nb_cols, bool wrapping, uint nb_empty,
                 uint nb_extra) {
  if (nb_rows * nb_cols < 2 || nb_empty > (nb_rows * nb_cols - 2)) return NULL;

  srand(time(NULL));

  game g = game_new_empty_ext(nb_rows, nb_cols, wrapping);
  if (!g) return NULL;

  uint leaves_placed = 0;
  while (leaves_placed < 2) {
    uint i = rand() % nb_rows;
    uint j = rand() % nb_cols;
    if (game_get_piece_shape(g, i, j) == EMPTY) {
      game_set_piece_shape(g, i, j, ENDPOINT);
      game_set_piece_orientation(g, i, j, (direction)(rand() % NB_DIRS));
      leaves_placed++;
    }
  }

  const shape pieces[] = {SEGMENT, CORNER, TEE, CROSS};
  const uint num_piece_types = sizeof(pieces) / sizeof(pieces[0]);

  for (uint i = 0; i < nb_rows; i++) {
    for (uint j = 0; j < nb_cols; j++) {
      if (game_get_piece_shape(g, i, j) == EMPTY) {
        if (nb_empty > 0 && (rand() % (nb_rows * nb_cols)) < nb_empty) {
          nb_empty--;
          continue;
        }

        shape s = pieces[rand() % num_piece_types];
        direction d = (direction)(rand() % NB_DIRS);
        game_set_piece_shape(g, i, j, s);
        game_set_piece_orientation(g, i, j, d);
      }
    }
  }

  for (uint extra = 0; extra < nb_extra; extra++) {
    uint i = rand() % nb_rows;
    uint j = rand() % nb_cols;
    if (game_get_piece_shape(g, i, j) != EMPTY) {
      game_play_move(g, i, j, rand() % 4);
    }
  }

  return g;
}