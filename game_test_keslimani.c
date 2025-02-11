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
  
  game g = game_default();  // should be the same as default.txt
  game_save(g, "test_save.txt");
  game g2 = game_load("test_save.txt");
  
  if (!game_equal(g, g2, false)) {
    printf(
        "Les dimensions du jeu ne correspondent pas aux dimensions "
        "attendues.\n");
    game_delete(g);
    game_delete(g2);
    return 1;

  }

  printf("Test de chargement réussi !\n");
  return 0;  // test, si ne marche pas backup pour l'ancienne version
}

int test_game_save() {
  game g = game_default();
  assert(g != NULL);

  game_save(g, "test_save.txt");

  game g_loaded = game_load("test_save.txt");
  assert(g_loaded != NULL);
  
  printf("test_game_save passed.\n");
  if (!game_equal(g, g_loaded, false)) {
    printf("Erreur lors du chargement du jeu: jeu incorrect.\n");
    game_delete(g);
    game_delete(g_loaded);
    return 1;
  }
  return 0;
}


int main(int argc, char *argv[]) {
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
