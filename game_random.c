#include <stdio.h>
#include <stdlib.h>

#include "game_tools.h"
#include "game.h"
#include "game_aux.h"
#include "game_ext.h"
#include "queue.h"

int main(int argc, char* argv[]) {
    if (argc < 7 || argc > 8) {
        fprintf(stderr, "Usage: %s <nb_rows> <nb_cols> <wrapping> <nb_empty> <nb_extra> <shuffle> [<filename>]\n", argv[0]);
        return EXIT_FAILURE;
    }

    uint nb_rows = atoi(argv[1]);
    uint nb_cols = atoi(argv[2]);
    bool wrapping = atoi(argv[3]);
    uint nb_empty = atoi(argv[4]);
    uint nb_extra = atoi(argv[5]);
    bool shuffle = atoi(argv[6]);
    char *filename = (argc == 8) ? argv[7] : NULL;

    game g = game_random(nb_rows, nb_cols, wrapping, nb_empty, nb_extra);
    if (!g) {
        fprintf(stderr, "Error: Unable to create the game.\n");
        return EXIT_FAILURE;
    }

    if (shuffle) {
        game_shuffle_orientation(g);
    }

    game_print(g);
    
    if (filename) {
        FILE *file = fopen(filename, "w");
        if (!file) {
            fprintf(stderr, "Error: Unable to open file %s for writing.\n", filename);
            game_delete(g);
            return EXIT_FAILURE;
        }
        game_save(g, filename);
        fclose(file);
    }

    game_delete(g);
    return EXIT_SUCCESS;
}
