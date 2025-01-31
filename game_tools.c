#define _GNU_SOURCE

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

#include "game.h"
#include "game_aux.h"
#include "game_ext.h"
#include "game_struct.h"
#include "game_tools.h"
#include "queue.h"


//Tout d'abord, on instaure des fonctions auxilières pour nous aider : 


static char* read_line(FILE* f) {
    char* line = NULL;
    size_t len = 0;
    if (getline(&line, &len, f) == -1) {
        free(line);
        return NULL;
    }
    size_t length = strlen(line);
    if (length > 0 && line[length - 1] == '\n') {
        line[length - 1] = '\0';
    }
    return line;
}

static shape parse_piece_shape(char c) {
    switch (c) {
        case ' ': return EMPTY;
        case '^': return ENDPOINT;
        case '|': return SEGMENT;
        case 'L': return CORNER;
        case 'T': return TEE;
        case '+': return CROSS;
        default: return EMPTY;
    }
}

// Helper function to convert direction to number
static int dir_to_num(direction d) {
    switch (d) {
        case NORTH: return 0;
        case EAST: return 1;
        case SOUTH: return 2;
        case WEST: return 3;
        default: return 0;
    }
}

game game_load(char* filename) {
    FILE* f = fopen(filename, "r");
    if (!f) return NULL;

    char* line = read_line(f);
    if (!line) {
        fclose(f);
        return NULL;
    }

    uint nb_rows, nb_cols;
    int wrapping;
    if (sscanf(line, "%u %u %d", &nb_rows, &nb_cols, &wrapping) != 3) {
        free(line);
        fclose(f);
        return NULL;
    }
    free(line);

    shape* shapes = (shape*)malloc(nb_rows * nb_cols * sizeof(shape));
    direction* orientations = (direction*)malloc(nb_rows * nb_cols * sizeof(direction));
    if (!shapes || !orientations) {
        free(shapes);
        free(orientations);
        fclose(f);
        return NULL;
    }

    for (uint i = 0; i < nb_rows; i++) {
        line = read_line(f);
        if (!line) {
            free(shapes);
            free(orientations);
            fclose(f);
            return NULL;
        }

        for (uint j = 0; j < nb_cols; j++) {
            char piece_char, orientation_char;
            if (sscanf(line + (j * 3), "%c%c", &piece_char, &orientation_char) != 2) {
                free(line);
                free(shapes);
                free(orientations);
                fclose(f);
                return NULL;
            }
            shapes[i * nb_cols + j] = parse_piece_shape(piece_char);
            orientations[i * nb_cols + j] = (direction)(orientation_char - '0');
        }
        free(line);
    }

    game g = game_new_ext(nb_rows, nb_cols, shapes, orientations, wrapping);
    free(shapes);
    free(orientations);

    if (!g) {
        fclose(f);
        return NULL;
    }

    fclose(f);
    return g;
}

void game_save(cgame g, char* filename) {
    if (!g || !filename) return;

    FILE* f = fopen(filename, "w");
    if (!f) return;

    fprintf(f, "%u %u %d\n", game_nb_rows(g), game_nb_cols(g), game_is_wrapping(g));

    const char* piece_chars = " ^|LT+";

    for (uint i = 0; i < game_nb_rows(g); i++) {
        for (uint j = 0; j < game_nb_cols(g); j++) {
            shape s = game_get_piece_shape(g, i, j);
            direction d = game_get_piece_orientation(g, i, j);
            fprintf(f, "%c%d", piece_chars[s], dir_to_num(d));
            if (j < game_nb_cols(g) - 1) fprintf(f, " ");
        }
        fprintf(f, "\n");
    }

    fclose(f);
}

game game_random(uint nb_rows, uint nb_cols, bool wrapping, uint nb_empty, uint nb_extra) {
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