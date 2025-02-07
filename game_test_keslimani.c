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
  char* filename = "input.txt";
  FILE* f;

  // Création d'un fichier de test valide
  f = fopen(filename, "w");
  if (!f) {
    printf("Erreur : impossible de créer le fichier\n");
    return 1;
  }
  fprintf(f, "5 5 1\n");  // 5x5, mode wrapping activé
  fclose(f);

  // Vérification que le fichier est bien lisible
  f = fopen(filename, "r");
  if (!f) {
    printf("Erreur : le fichier ne peut pas être lu\n");
    return 1;
  }
  fclose(f);

  // Test : Chargement d'un fichier valide
  game g = game_load(filename);
  if (!g) {
    printf("Erreur : échec du chargement d'un fichier valide\n");
    return 1;
  }

  // Vérification des dimensions
  if (game_nb_rows(g) != 5 || game_nb_cols(g) != 5) {
    printf("Erreur : dimensions incorrectes après le chargement\n");
    game_delete(g);
    return 1;
  }
  printf("Chargement réussi : dimensions correctes\n");

  remove(filename);
  return 0;
}

int test_game_save() { return 0; }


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
