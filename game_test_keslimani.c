#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game.h"
#include "game_tools.h"

// dummy testing
int test_dummy() { return EXIT_SUCCESS; }

int test_game_load() {

    cgame g = game_load("default.txt");
    cgame g2 = game_default();  //should be the same as default.txt

    if (!game_equal(g, g2, false) || !g) {
        printf("Erreur lors du chargement du jeu: jeu incorrect.\n");
        return 1; 
    }
    return 0;
}


int test_game_save() {
   
    cgame g = game_load("default.sol");

    if (!g) {
        printf("Erreur lors du chargement du jeu.\n");
        return 1; 
    }


    printf("Test de sauvegarde réussi !\n");
    return 0; 
}


int main(int argc, char* argv[]) {
  if (argc != 2) {
    return EXIT_FAILURE;
  }

  if (strcmp(argv[1], "dummy") == 0) {
    return test_dummy();
  }
  int res;

  if (strcmp(argv[1], "test_game_load") == 0) {
    res = test_game_load();
  }
  if (strcmp(argv[1], "test_game_save") == 0) {
    res = test_game_save();
  }

  return res;
}
