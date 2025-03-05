#include <stdio.h>
#include <stdlib.h>

#include "game.h"
#include "game_aux.h"
#include "game_ext.h"
#include "game_tools.h"
#include "queue.h"
int main(int argc, char *argv[]) {
  if (argc < 7 || argc > 8) {
    fprintf(stderr,
            "Usage: %s <nb_rows> <nb_cols> <wrapping> <nb_empty> <nb_extra> "
            "<shuffle> [<filename>]\n",
            argv[0]);
    return EXIT_FAILURE;
  }

  uint nb_rows = atoi(argv[1]);
  uint nb_cols = atoi(argv[2]);
  bool wrapping = atoi(argv[3]);
  uint nb_empty = atoi(argv[4]);
  uint nb_extra = atoi(argv[5]);
  bool shuffle = atoi(argv[6]);
  char *filename = NULL;

  // Si un 7e argument est fourni, c'est le nom du fichier
  if (argc == 8) {
    filename = argv[7];
  }

  game g = game_random(nb_rows, nb_cols, wrapping, nb_empty, nb_extra);
  if (!g) {
    fprintf(stderr, "Création du jeu impossible.\n");
    return EXIT_FAILURE;
  }

  if (shuffle == 1) {
    printf("Shuffle requested.\n");
    game_shuffle_orientation(g);
  } else {
    printf("No shuffle requested.\n");
  }

  game_print(g);

  if (filename) {
    printf("Filename provided: %s\n", filename);
    game_save(g, filename);
  } else {
    printf("No filename provided.\n");
  }

  game_delete(g);
  return EXIT_SUCCESS;
}