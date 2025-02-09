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
void get_game_dimensions(const char *filename, int *rows, int *cols) {
  FILE *file = fopen(filename, "r");
  if (!file) {
      printf("Erreur: impossible d'ouvrir le fichier %s\n", filename);
      *rows = *cols = -1;  // Valeurs invalides en cas d'erreur
      return;
  }

  char line[1024];  // Buffer pour lire une ligne
  *rows = 0;
  *cols = -1;

  while (fgets(line, sizeof(line), file)) {
      (*rows)++;  // On compte les lignes

      if (*cols == -1) {  // Première ligne -> on compte les colonnes
          char *token = strtok(line, " ");
          int count = 0;
          while (token) {
              count++;
              token = strtok(NULL, " ");
          }
          *cols = count;
      }
  }
  fclose(file);
}
int test_game_load() {
  cgame g = game_load("default.txt");
  cgame g2 = game_default();  // should be the same as default.txt

<<<<<<< HEAD
    cgame g = game_load("default.txt");
  int rows, cols;
  get_game_dimensions("default.txt", &rows, &cols);

  if (rows == -1 || cols == -1) {
    printf("Erreur lors de la récupération des dimensions du jeu.\n");
    return 1;
  }

  if (game_nb_rows(g) != rows || game_nb_cols(g) != cols) {
    printf("Les dimensions du jeu ne correspondent pas aux dimensions attendues.\n");
    return 1;
  }

  printf("Test de chargement réussi !\n");
  return 0; //test, si ne marche pas backup pour l'ancienne version
}


void test_game_save() {
  cgame g = game_load("default.txt");
  assert(g != NULL);

  game_save(g, "test_save.txt");

  cgame g_loaded = game_load("test_save.txt");
  assert(g_loaded != NULL);

  assert(game_nb_rows(g) == game_nb_rows(g_loaded));
  assert(game_nb_cols(g) == game_nb_cols(g_loaded));
  return 0;
  printf("test_game_save passed.\n");
=======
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
>>>>>>> 98de57ce2e590997b044a84ab6a05f9666c1fea4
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
