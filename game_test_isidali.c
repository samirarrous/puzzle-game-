#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "game.h"
#include "game_aux.h"

int test_dummy() {
    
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