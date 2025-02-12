#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game.h"
#include "game_aux.h"
#include "game_tools.h"

bool test_game_load() {
  // Nom du fichier de test
  char* test_filename = "default.txt";
  game g2 = game_default();
  // Créer un fichier de test avec des données prédéfinies
  FILE* file = fopen(test_filename, "w");
  if (file == NULL) {
    printf("Erreur : Impossible de créer le fichier %s\n", test_filename);
    return false;
  }
  fprintf(file, "5 5 0\n");
  fprintf(file, "CW NN NW CN NS\n");
  fprintf(file, "TS TW TN TE TE\n");
  fprintf(file, "NE NN TW NW SE\n");
  fprintf(file, "NS TS TN CW SN\n");
  fprintf(file, "NE TW NS NE NS\n");
  fclose(file);

  game g = game_load(test_filename);

  bool test = game_equal(g, g2, true);

  game_delete(g);
  game_delete(g2);
  // Supprimer le fichier de test
  remove(test_filename);

  return test;
}

// Fonction de test pour game_save
bool test_game_save() {
  game g1 = game_default();

  game_save(g1, "test_game_load.txt");
  game g2 = game_load("test_game_load.txt");

  if (g2 == NULL) {
    printf("Erreur : Impossible de lire le fichier \n");
    game_delete(g1);
    game_delete(g2);
    return false;
  }
  bool test = game_equal(g1, g2, false);

  game_delete(g1);
  game_delete(g2);
  return test;
}

int main(int argc, char* argv[]) {
  if (argc == 1) {
    return EXIT_FAILURE;
  }

  bool ok = false;
  if (strcmp("game_load", argv[1]) == 0)
    ok = test_game_load();
  else if (strcmp("game_save", argv[1]) == 0)
    ok = test_game_save();

  else {
    fprintf(stderr, "Error: test \"%s\" not found!\n", argv[1]);
    exit(EXIT_FAILURE);
  }

  if (ok) {
    fprintf(stderr, "Test \"%s\" finished: SUCCESS\n", argv[1]);
    return EXIT_SUCCESS;
  } else {
    fprintf(stderr, "Test \"%s\" finished: FAILURE\n", argv[1]);
    return EXIT_FAILURE;
  }

  return EXIT_FAILURE;
}