#include <stdio.h>
#include <stdlib.h>

#include "game.h"
#include "game_aux.h"
#include "game_ext.h"
#include "game_tools.h"
#include "queue.h"

int main(int argc, char *argv[]) {
  // On vérifie le nombre d'arguments en paramètres
  if (argc < 7 || argc > 8) {
    fprintf(stderr,
            "Usage: %s <nb_rows> <nb_cols> <wrapping> <nb_empty> <nb_extra> "
            "<shuffle> [<filename>]\n",
            argv[0]);
    return EXIT_FAILURE;
  }
  // On associe chaque variable à sa valeur selon les arguments pris en params
  uint nb_rows = atoi(argv[1]);
  uint nb_cols = atoi(argv[2]);
  bool wrapping = atoi(argv[3]);
  uint nb_empty = atoi(argv[4]);
  uint nb_extra = atoi(argv[5]);
  bool shuffle = atoi(argv[6]);
  char *filename = (argc == 8) ? argv[7] : NULL;

  game g = game_random(nb_rows, nb_cols, wrapping, nb_empty, nb_extra);
  if (!g) {
    fprintf(stderr, "Création du jeu impossible.\n");
    return EXIT_FAILURE;
  }

  if (shuffle) {
    game_shuffle_orientation(g);
  }

  game_print(g);

  if (filename) {
    /* On laisse la fonction game_save s'occuper de l'ouverture et de la
     * fermeture du fichier. */
    if (!game_save(g, filename)) {
      fprintf(stderr, "Error: Unable to save the game to %s.\n", filename);
      game_delete(g);
      return EXIT_FAILURE;
    }
  }

  game_delete(g);
  return EXIT_SUCCESS;
}
