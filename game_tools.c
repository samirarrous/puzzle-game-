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
#define OPPOSITE_DIR(d) (((d) + 2) % NB_DIRS)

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

game game_random(uint nb_rows, uint nb_cols, bool wrapping, uint nb_empty, uint nb_extra) {
    // Validate input parameters
    if (nb_rows * nb_cols < 2 || nb_empty > (nb_rows * nb_cols - 2)) 
        return NULL;

    // Create an empty game
    game g = game_new_empty_ext(nb_rows, nb_cols, wrapping);
    if (!g) return NULL;

    // Place initial endpoints
    uint i, j, ni, nj;
    direction d;
    bool placed = false;

    // Try to place initial endpoints
    for (int attempts = 0; attempts < 100; attempts++) {
        i = rand() % nb_rows;
        j = rand() % nb_cols;
        d = rand() % NB_DIRS;

        // Try to find an adjacent square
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

    // Expand the game
    int desired = nb_rows * nb_cols - nb_empty;
    int current = 2;

    while (current < desired) {
        // Find potential candidates for expansion
        uint candidate_i = 0, candidate_j = 0;
        direction candidate_dir = NORTH;
        bool found_candidate = false;

        for (uint x = 0; x < nb_rows && !found_candidate; x++) {
            for (uint y = 0; y < nb_cols && !found_candidate; y++) {
                if (game_get_piece_shape(g, x, y) != EMPTY) {
                    for (direction dir = 0; dir < NB_DIRS && !found_candidate; dir++) {
                        // Check if this piece has an unconnected half-edge
                        if (!game_has_half_edge(g, x, y, dir)) {
                            uint adj_i, adj_j;
                            // Check if adjacent square exists and is empty
                            if (game_get_ajacent_square(g, x, y, dir, &adj_i, &adj_j) &&
                                game_get_piece_shape(g, adj_i, adj_j) == EMPTY) {
                                candidate_i = x;
                                candidate_j = y;
                                candidate_dir = dir;
                                found_candidate = true;
                            }
                        }
                    }
                }
            }
        }

        // If no candidate found, game generation fails
        if (!found_candidate) {
            game_delete(g);
            return NULL;
        }

        // Attempt to add a new piece
        uint adj_i, adj_j;
        if (game_get_ajacent_square(g, candidate_i, candidate_j, candidate_dir, &adj_i, &adj_j)) {
            // Choose a piece shape (simple selection)
            shape new_shape = (current % 4) + 1;  // Cycle through non-empty shapes
            game_set_piece_shape(g, adj_i, adj_j, new_shape);
            
            // Set orientation to match the connection
            game_set_piece_orientation(g, adj_i, adj_j, OPPOSITE_DIR(candidate_dir));
            current++;
        } else {
            game_delete(g);
            return NULL;
        }
    }

    // Add extra cycles (simplified)
    for (uint e = 0; e < nb_extra; e++) {
        bool added_cycle = false;
        for (uint x = 0; x < nb_rows && !added_cycle; x++) {
            for (uint y = 0; y < nb_cols && !added_cycle; y++) {
                if (game_get_piece_shape(g, x, y) != EMPTY) {
                    for (direction dir = 0; dir < NB_DIRS && !added_cycle; dir++) {
                        if (!game_has_half_edge(g, x, y, dir)) {
                            uint adj_i, adj_j;
                            if (game_get_ajacent_square(g, x, y, dir, &adj_i, &adj_j) &&
                                game_get_piece_shape(g, adj_i, adj_j) != EMPTY &&
                                !game_has_half_edge(g, adj_i, adj_j, OPPOSITE_DIR(dir))) {
                                // Rotate pieces to create a cycle
                                game_play_move(g, x, y, 1);
                                game_play_move(g, adj_i, adj_j, 1);
                                added_cycle = true;
                            }
                        }
                    }
                }
            }
        }
        
        // If no cycle could be added, stop trying
        if (!added_cycle) break;
    }

    return g;
}