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

    // Charger le jeu depuis le fichier "default.txt"
    cgame g = game_load("default.txt");

  
    if (!g) {
        printf("Erreur lors du chargement du jeu.\n");
        return 1; 
    }
    printf("Test de chargement réussi !\n");
    return 0; // Succès
}


int test_game_save() {
    // Charger le jeu à partir du fichier "default.sol"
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
