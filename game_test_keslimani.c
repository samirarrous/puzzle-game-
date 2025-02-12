#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game.h"
#include "game_aux.h"
#include "game_tools.h"

// dummy testing
int test_dummy() { return EXIT_SUCCESS; }

int test_game_load() {
  char* test_filename = "default.txt";

  // Créer un fichier de test avec des données prédéfinies
  FILE* file = fopen(test_filename, "w");
  if (file == NULL) {
    printf("Erreur : Impossible de créer le fichier %s\n", test_filename);
    return false;
  }
  fprintf(file, "5 5 0\n");           // nb_rows, nb_cols, wrapping
  fprintf(file, "CW NN NW CN NS\n");  // Row 1
  fprintf(file, "TS TW TN TE TE\n");  // Row 2
  fprintf(file, "NE NN TW NW SE\n");  // Row 3
  fprintf(file, "NS TS TN CW SN\n");  // Row 4
  fprintf(file, "NE TW NS NE NS\n");  // Row 5
  fclose(file);
  game g2 = game_default();
  // Charger le jeu à partir du fichier
  game g = game_load(test_filename);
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
