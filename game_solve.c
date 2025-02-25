#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "game.h"
#include "game_aux.h"
#include "game_ext.h"
#include "game_tools.h"
#include "game_struct.h"
#include "queue.h"

void print_usage(char* program_name) {
    fprintf(stderr, "Usage: %s <option> <input> [<output>]\n", program_name);
    fprintf(stderr, "Options:\n");
    fprintf(stderr, "  -s: find first solution\n");
    fprintf(stderr, "  -c: count all solutions\n");
}

int main(int argc, char* argv[]) {
    
    // Check argument count
    if (argc < 3 || argc > 4) {
        print_usage(argv[0]);
        return EXIT_FAILURE;
    }

    // Parse option
    if (strcmp(argv[1], "-s") != 0 && strcmp(argv[1], "-c") != 0) {
        print_usage(argv[0]);
        return EXIT_FAILURE;
    }
    bool solve_mode = (strcmp(argv[1], "-s") == 0);
    
    // Load game from input file
    game g = game_load(argv[2]);
    game_print(g);
    if (!g) {
        fprintf(stderr, "Error: Failed to load game from file %s\n", argv[2]);
        return EXIT_FAILURE;
    }

    // Process according to mode
    if (solve_mode) {
        // Find solution
        bool has_solution = game_solve(g);
        if (!has_solution) {
            game_delete(g);
            return EXIT_FAILURE;
        }

        // Save solution if output file specified, otherwise print
        if (argc == 4) {
            game_save(g, argv[3]);
        } else {
            game_print(g);
        }
    } else { // Count solutions mode
        uint solutions = game_nb_solutions(g);
        
        // Write count to output file or stdout
        if (argc == 4) {
            FILE* out = fopen(argv[3], "w");
            if (!out) {
                fprintf(stderr, "Error: Failed to open output file %s\n", argv[3]);
                game_delete(g);
                return EXIT_FAILURE;
            }
            fprintf(out, "%u\n", solutions);
            fclose(out);
        } else {
            printf("%u\n", solutions);
        }
    }

    game_delete(g);
    return EXIT_SUCCESS;
}