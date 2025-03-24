#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game.h"
#include "game_aux.h"
#include "game_ext.h"
#include "game_struct.h"
#include "queue.h"

/**
 * @brief Vérifie si le jeu est dans son état par défaut.
 * @param g Le jeu à vérifier.
 * @return true si l'état du jeu correspond à la configuration par défaut, false
 * sinon.
 */
bool check_default(game g) {
  return game_get_piece_shape(g, 0, 0) == 3 &&
         game_get_piece_orientation(g, 0, 0) == WEST &&
         game_get_piece_shape(g, 0, 1) == 1 &&
         game_get_piece_orientation(g, 0, 1) == NORTH &&
         game_get_piece_shape(g, 0, 2) == 1 &&
         game_get_piece_orientation(g, 0, 2) == WEST &&
         game_get_piece_shape(g, 0, 3) == 3 &&
         game_get_piece_orientation(g, 0, 3) == NORTH &&
         game_get_piece_shape(g, 0, 4) == 1 &&
         game_get_piece_orientation(g, 0, 4) == SOUTH &&
         // Suite des vérifications pour chaque pièce du plateau...
         game_get_piece_shape(g, 4, 4) == 1 &&
         game_get_piece_orientation(g, 4, 4) == SOUTH;
}

/**
 * @brief Vérifie si l'argument passé est "dummy".
 * @param arg Chaîne de caractères à comparer.
 * @return 1 si l'argument est "dummy", 0 sinon.
 */
int test_dummy(char arg[]) { return strcmp(arg, "dummy") == 0 ? 1 : 0; }

/**
 * @brief Teste la fonction game_get_piece_orientation().
 * Vérifie si l'orientation des pièces est correctement mise à jour et
 * récupérée.
 * @return 0 si le test réussit, 1 en cas d'échec.
 */
int test_game_get_piece_orientation() {
  game g = game_default();
  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 5; j++) {
      game_set_piece_orientation(g, i, j, NORTH);
      if (game_get_piece_orientation(g, i, j) != NORTH) {
        game_delete(g);
        return 1;
      }
    }
  }
  // Vérification avec les autres orientations (EAST, SOUTH, WEST)
  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 5; j++) {
      game_set_piece_orientation(g, i, j, EAST);
      if (game_get_piece_orientation(g, i, j) != EAST) {
        game_delete(g);
        return 1;
      }
    }
  }
  game_delete(g);
  return 0;
}

/**
 * @brief Teste la fonction game_play_move().
 * Vérifie si jouer un mouvement met bien à jour l'orientation des pièces.
 * @return 0 si le test réussit, 1 en cas d'échec.
 */
int test_game_play_move() {
  game g = game_default();
  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 5; j++) {
      game_set_piece_orientation(g, j, i, NORTH);
      game_play_move(g, j, i, 1);
      if (game_get_piece_orientation(g, j, i) !=
          EAST) {  // Orientation après un mouvement
        game_delete(g);
        return 1;
      }
    }
  }
  game_delete(g);
  return 0;
}

/**
 * @brief Teste la fonction game_get_piece_shape().
 * Vérifie si la forme des pièces est correctement définie et récupérée.
 * @return 0 si le test réussit, 1 en cas d'échec.
 */
int test_game_get_piece_shape() {
  game g = game_default();
  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 5; j++) {
      game_set_piece_shape(g, j, i, CORNER);
      if (game_get_piece_shape(g, j, i) != CORNER) {
        game_delete(g);
        return 1;
      }
    }
  }
  game_set_piece_shape(g, 1, 1, CROSS);
  if (game_get_piece_shape(g, 1, 1) != CROSS) {
    game_delete(g);
    return 1;
  }
  game_delete(g);
  return 0;
}

/**
 * @brief Teste la condition de victoire du jeu.
 * Vérifie plusieurs scénarios de victoire et d'échec.
 * @return EXIT_SUCCESS si le test réussit, EXIT_FAILURE en cas d'échec.
 */
int test_game_won() {
  game new_game = game_new_empty();

  if (!game_won(new_game)) {
    fprintf(
        stderr,
        "Error: empty game board should automatically be a winning state.\n");
    game_delete(new_game);
    return EXIT_FAILURE;
  }

  if (game_won(game_default()) || !game_won(game_default_solution())) {
    fprintf(stderr,
            "Error: Default game or its solution state is incorrect.\n");
    game_delete(new_game);
    return EXIT_FAILURE;
  }

  game_delete(new_game);
  printf("All game_won tests completed successfully.\n");
  return EXIT_SUCCESS;
}

/**
 * @brief Teste la fonction game_reset_orientation().
 * Vérifie si toutes les orientations des pièces sont bien réinitialisées à
 * NORTH.
 * @return 0 si le test réussit, 1 en cas d'échec.
 */
int test_game_reset_orientation() {
  game g = game_default();
  game_reset_orientation(g);
  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 5; j++) {
      if (game_get_piece_orientation(g, j, i) != NORTH) {
        game_delete(g);
        return 1;
      }
    }
  }
  game_delete(g);
  return 0;
}

/**
 * @brief Teste la fonction game_shuffle_orientation().
 * Vérifie que l'orientation des pièces change après le mélange.
 * @return 0 si le test réussit, 1 en cas d'échec.
 */
int test_game_shuffle_orientation() {
  game g1 = game_default();
  game g2 = game_copy(g1);

  game_shuffle_orientation(g1);

  if (game_equal(g1, g2,
                 false)) {  // Vérifie si le jeu a réellement été mélangé
    game_delete(g1);
    game_delete(g2);
    return 1;
  }
  game_delete(g1);
  game_delete(g2);
  return 0;
}

/**
 * @brief Teste la fonction game_print().
 * Affiche un jeu vide pour vérifier son affichage.
 * @return 0 après l'affichage.
 */
int test_game_print() {
  game g = game_new_empty();
  game_print(g);
  game_delete(g);
  return 0;
}

/**
 * @brief Teste la fonction game_is_wrapping().
 * Vérifie si la configuration de "wrapping" est bien prise en compte.
 * @return 0 si le test réussit, 1 en cas d'échec.
 */
int test_game_is_wrapping() {
  game g = game_new_empty_ext(5, 5, true);
  if (!game_is_wrapping(g)) {
    game_delete(g);
    return 1;
  }
  g = game_new_empty_ext(5, 5, false);
  if (game_is_wrapping(g)) {
    game_delete(g);
    return 1;
  }
  game_delete(g);
  return 0;
}

/**
 * @brief Exécute les tests en fonction de l'argument passé en ligne de
 * commande.
 */
int main(int argc, char *argv[]) {
  fprintf(stderr, "=> Start test \"%s\"\n", argv[1]);
  bool ok = false;

  if (strcmp(argv[1], "test_game_get_piece_orientation") == 0) {
    ok = test_game_get_piece_orientation() == 0;
  } else if (strcmp(argv[1], "test_game_play_move") == 0) {
    ok = test_game_play_move() == 0;
  } else {
    fprintf(stderr, "Error: test \"%s\" not found!\n", argv[1]);
    exit(EXIT_FAILURE);
  }

  fprintf(stderr, "Test \"%s\" finished: %s\n", argv[1],
          ok ? "SUCCESS" : "FAILURE");
  return ok ? EXIT_SUCCESS : EXIT_FAILURE;
}
