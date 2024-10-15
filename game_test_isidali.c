#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "game.h"
#include "game_aux.h"

int test_dummy() {

    game g = game_default();
    if (g == NULL) {
        fprintf(stderr, "Erreur lors de l'initialisation\n");
        return EXIT_FAILURE;
    }

    if (game_won(g)) {
        fprintf(stderr, "Le jeu ne peut pas etre gagné au démarrage.\n");
        game_delete(g);
        return EXIT_FAILURE;
    }

    game_delete(g);

    return EXIT_SUCCESS;
}

int main(int argc, char *argv[]) {

    if (argc != 2) {
        fprintf(stderr, "Usage: %s <testname>\n", argv[0]);
        return EXIT_FAILURE;
    }

    if (strcmp(argv[1], "dummy") == 0) {
        return test_dummy();
    } else {
        fprintf(stderr, "Test '%s' inconnu.\n", argv[1]);
        return EXIT_FAILURE;
    }
}