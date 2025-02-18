#include <stdio.h>
#include <stdlib.h>

#include "game.h"
#include "game_aux.h"
#include "game_ext.h"
#include "game_tools.h"
#include "queue.h"


int main(int argc, char* argv[]) {
    if (argc < 3 || argc > 4) {
        fprintf(stderr, "Usage : %s -s|-c <input> [<output>]\n", argv[0]);
        return EXIT_FAILURE;
    }

    char* option = argv[1];
    char* input_file = argv[2];
    char* output_file = (argc == 4) ? argv[3] : NULL;

    game g = game_load(input_file);
    if (!g) {
        fprintf(stderr, "Erreur : Impossible de charger le jeu depuis %s.\n", input_file);
        return EXIT_FAILURE;
    }

    if (strcmp(option, "-s") == 0) {
        game solution = game_solve(g);
        if (!solution) {
            fprintf(stderr, "Aucune solution trouvée.\n");
            game_delete(g);
            return EXIT_FAILURE;
        }
        if (output_file) {
            save_solution_to_file(solution, output_file);
        } else {
            game_print(solution);
        }
        game_delete(solution);
    } else if (strcmp(option, "-c") == 0) {
        int count = game_nb_solutions(g);
        if (output_file) {
            FILE* file = fopen(output_file, "w");
            if (!file) {
                fprintf(stderr, "Erreur : Impossible d'ouvrir le fichier %s en écriture.\n", output_file);
                game_delete(g);
                return EXIT_FAILURE;
            }
            fprintf(file, "%d\n", count);
            fclose(file);
        } else {
            printf("%d\n", count);
        }
    } else {
        fprintf(stderr, "Option invalide : %s\n", option);
        game_delete(g);
        return EXIT_FAILURE;
    }

    game_delete(g);
    return EXIT_SUCCESS;
}
