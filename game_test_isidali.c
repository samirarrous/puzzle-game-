#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game.h"
#include "game_aux.h"
#include "game_ext.h"
#include "game_struct.h"
#include "queue.h"

// Tests ci-dessous:
int test_dummy() { return EXIT_SUCCESS; }

int test_game_new_empty() {
  game g = game_new_empty();
  if (g == NULL) {
    return EXIT_FAILURE;
  }
  assert(g);

  for (uint i = 0; i < 5; i++) {
    for (uint j = 0; j < 5; j++) {
      shape shape = game_get_piece_shape(g, i, j);
      direction orientation = game_get_piece_orientation(g, i, j);
      if (shape != EMPTY || orientation != NORTH) {
        game_delete(g);
        return EXIT_FAILURE;
      }
    }
  }
  game_delete(g);
  return EXIT_SUCCESS;
}
int test_game_empty_bis() {
  game g = game_new_empty();
  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 5; j++) {
      if (game_get_piece_shape(g, i, j) != EMPTY) {
        return EXIT_FAILURE;
      }
    }
  }
  return EXIT_SUCCESS;
}

int test_game_empty() {
  game g = game_new_empty();
  for (uint i = 0; i < 5; i++) {
    for (uint j = 0; j < 5; j++) {
      printf("%d %d coucou", i, j);
      if (game_get_piece_shape(g, i, j) != EMPTY ||
          game_get_piece_orientation(g, i, j) != NORTH) {
        game_delete(g);
        return EXIT_FAILURE;
      }
    }
  }
  game_delete(g);
  return EXIT_SUCCESS;
}
bool test_game_copy(void) {
  game g = game_default();
  if (g == NULL) {
    game_delete(g);
    return EXIT_FAILURE;
  }

  game g2 = game_copy(g);
  if (g2 == NULL) {
    game_delete(g);
    return EXIT_FAILURE;
  }

  if (game_equal(g, g2, true) == false) {
    game_delete(g);
    game_delete(g2);
    return EXIT_FAILURE;
  }
  shape shapes[4] = {ENDPOINT, SEGMENT, CORNER, TEE};
  direction directions[4] = {NORTH, EAST, SOUTH, WEST};
  game gg = game_new_ext(2, 2, shapes, directions, true);

  game copie = game_copy(g);

  if (game_equal(g, g2, true) == false) {
    game_delete(g);
    game_delete(g2);
    game_delete(gg);
    game_delete(copie);
    return EXIT_FAILURE;
  }
  game_delete(g);
  game_delete(g2);
  return EXIT_SUCCESS;
}

int test_game_new() {
  shape shapes[5 * 5] = {EMPTY};
  direction orientations[5 * 5] = {NORTH};

  game g = game_new(shapes, orientations);

  for (uint i = 0; i < 5; i++) {
    for (uint j = 0; j < 5; j++) {
      if (game_get_piece_shape(g, i, j) != EMPTY ||
          game_get_piece_orientation(g, i, j) != NORTH) {
        game_delete(g);
        return EXIT_FAILURE;
      }
    }
  }
  game_delete(g);
  return EXIT_SUCCESS;
}

int test_game_equal() {
  game g1 = game_default();
  game g2 = game_default();
  bool ignore_orientation = true;

  if (g1 == NULL || g2 == NULL) {
    game_delete(g1);
    game_delete(g2);
    return EXIT_FAILURE;
  }

  for (uint i = 0; i < 5; i++) {
    for (uint j = 0; j < 5; j++) {
      if (game_get_piece_shape(g1, i, j) != game_get_piece_shape(g2, i, j)) {
        game_delete(g1);
        game_delete(g2);
        return EXIT_FAILURE;
      }
      if (ignore_orientation != false) {
        if (game_get_piece_orientation(g1, i, j) !=
            game_get_piece_orientation(g2, i, j)) {
          game_delete(g1);
          game_delete(g2);
          return EXIT_FAILURE;
        }
      }
    }
  }
  game_set_piece_shape(g1, 0, 0, CORNER);
  game_set_piece_shape(g2, 0, 0, TEE);
  if (game_get_piece_shape(g1, 0, 0) == game_get_piece_shape(g2, 0, 0)) {
    game_delete(g1);
    game_delete(g2);
    return EXIT_FAILURE;
  }
  if ((ignore_orientation) == false) {
    game_set_piece_orientation(g1, 0, 0, EAST);
    game_set_piece_orientation(g2, 0, 0, WEST);
    if (game_get_piece_orientation(g1, 0, 0) ==
        game_get_piece_orientation(g2, 0, 0)) {
      game_delete(g1);
      game_delete(g2);
      return EXIT_FAILURE;
    }
  }

  game_delete(g1);
  game_delete(g2);
  return EXIT_SUCCESS;
}

int test_game_set_piece_shape() {
  game g = game_default();

  game_set_piece_shape(g, 1, 3, ENDPOINT);

  if (game_get_piece_shape(g, 1, 3) != ENDPOINT) {
    game_delete(g);
    return EXIT_FAILURE;
  }
  game_delete(g);
  return EXIT_SUCCESS;
}

int test_game_set_piece_orientation(void) {
  game g;
  g = game_default();

  game_set_piece_orientation(g, 1, 3, SOUTH);
  game_set_piece_orientation(g, 2, 4, NORTH);
  if (game_get_piece_orientation(g, 1, 3) != SOUTH ||
      game_get_piece_orientation(g, 2, 4) != NORTH) {
    game_delete(g);
    return EXIT_FAILURE;
  }
  game_delete(g);
  return EXIT_SUCCESS;
}

int test_game_delete() {
  game g = game_new_empty();
  if (g == NULL) {
    return EXIT_FAILURE;
  }

  game_delete(g);

  return EXIT_SUCCESS;
}

int test_game_nb_cols() {
  game g = game_new_empty_ext(3, 5, true);
  if (game_nb_cols(g) != 5) {
    game_delete(g);
    return EXIT_FAILURE;
  }
  game_delete(g);
  return EXIT_SUCCESS;
}

int test_game_new_ext() {
  uint nb_rows = 5;
  uint nb_cols = 5;
  shape shapes[25] = {EMPTY};
  direction orientations[25] = {NORTH};

  game g = game_new_ext(nb_rows, nb_cols, shapes, orientations, true);

  for (uint i = 0; i < nb_rows; i++) {
    for (uint j = 0; j < nb_cols; j++) {
      if (game_get_piece_shape(g, i, j) != EMPTY ||
          game_get_piece_orientation(g, i, j) != NORTH) {
        game_delete(g);
        return EXIT_FAILURE;
      }
    }
  }
  game_delete(g);
  return EXIT_SUCCESS;
}

int main(int argc, char *argv[]) {
  if (argc != 2) {
    fprintf(stderr, "Usage: %s <testname>\n", argv[0]);
    return EXIT_FAILURE;
  }

  if (strcmp(argv[1], "dummy") == 0) {
    return test_dummy();
  }
  if (strcmp(argv[1], "game_new_empty") == 0) {
    // return test_game_new_empty();
    return test_game_empty_bis();
  }

  if (strcmp(argv[1], "game_copy") == 0) {
    return test_game_copy();
  }
  if (strcmp(argv[1], "game_new") == 0) {
    return test_game_new();
  }
  if (strcmp(argv[1], "game_equal") == 0) {
    return test_game_equal();
  }
  if (strcmp(argv[1], "game_delete") == 0) {
    return test_game_delete();
  }
  if (strcmp(argv[1], "game_set_piece_shape") == 0) {
    return test_game_set_piece_shape();
  }
  if (strcmp(argv[1], "game_set_piece_orientation") == 0) {
    return test_game_set_piece_orientation();
  }
  if (strcmp(argv[1], "game_nb_cols") == 0) {
    return test_game_nb_cols();
  }
  if (strcmp(argv[1], "game_new_ext") == 0) {
    return test_game_new_ext();
  }

  fprintf(stderr, "Test '%s' inconnu.\n", argv[1]);
  return EXIT_FAILURE;
}
