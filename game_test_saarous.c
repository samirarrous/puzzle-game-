#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game.h"
#include "game_aux.h"
#include "game_ext.h"
#include "game_struct.h"
#include "queue.h"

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
         game_get_piece_shape(g, 1, 0) == 4 &&
         game_get_piece_orientation(g, 1, 0) == SOUTH &&
         game_get_piece_shape(g, 1, 1) == 4 &&
         game_get_piece_orientation(g, 1, 1) == WEST &&
         game_get_piece_shape(g, 1, 2) == 4 &&
         game_get_piece_orientation(g, 1, 2) == NORTH &&
         game_get_piece_shape(g, 1, 3) == 4 &&
         game_get_piece_orientation(g, 1, 3) == EAST &&
         game_get_piece_shape(g, 1, 4) == 4 &&
         game_get_piece_orientation(g, 1, 4) == EAST &&
         game_get_piece_shape(g, 2, 0) == 1 &&
         game_get_piece_orientation(g, 2, 0) == EAST &&
         game_get_piece_shape(g, 2, 1) == 1 &&
         game_get_piece_orientation(g, 2, 1) == NORTH &&
         game_get_piece_shape(g, 2, 2) == 4 &&
         game_get_piece_orientation(g, 2, 2) == WEST &&
         game_get_piece_shape(g, 2, 3) == 1 &&
         game_get_piece_orientation(g, 2, 3) == WEST &&
         game_get_piece_shape(g, 2, 4) == 2 &&
         game_get_piece_orientation(g, 2, 4) == EAST &&
         game_get_piece_shape(g, 3, 0) == 1 &&
         game_get_piece_orientation(g, 3, 0) == SOUTH &&
         game_get_piece_shape(g, 3, 1) == 4 &&
         game_get_piece_orientation(g, 3, 1) == SOUTH &&
         game_get_piece_shape(g, 3, 2) == 4 &&
         game_get_piece_orientation(g, 3, 2) == NORTH &&
         game_get_piece_shape(g, 3, 3) == 3 &&
         game_get_piece_orientation(g, 3, 3) == WEST &&
         game_get_piece_shape(g, 3, 4) == 2 &&
         game_get_piece_orientation(g, 3, 4) == NORTH &&
         game_get_piece_shape(g, 4, 0) == 1 &&
         game_get_piece_orientation(g, 4, 0) == EAST &&
         game_get_piece_shape(g, 4, 1) == 4 &&
         game_get_piece_orientation(g, 4, 1) == WEST &&
         game_get_piece_shape(g, 4, 2) == 1 &&
         game_get_piece_orientation(g, 4, 2) == SOUTH &&
         game_get_piece_shape(g, 4, 3) == 1 &&
         game_get_piece_orientation(g, 4, 3) == EAST &&
         game_get_piece_shape(g, 4, 4) == 1 &&
         game_get_piece_orientation(g, 4, 4) == SOUTH;
}

bool check_default_shape(game g) {
  return game_get_piece_shape(g, 0, 0) == 3 &&
         game_get_piece_shape(g, 0, 1) == 1 &&
         game_get_piece_shape(g, 0, 2) == 1 &&
         game_get_piece_shape(g, 0, 3) == 3 &&
         game_get_piece_shape(g, 0, 4) == 1 &&
         game_get_piece_shape(g, 1, 0) == 4 &&
         game_get_piece_shape(g, 1, 1) == 4 &&
         game_get_piece_shape(g, 1, 2) == 4 &&
         game_get_piece_shape(g, 1, 3) == 4 &&
         game_get_piece_shape(g, 1, 4) == 4 &&
         game_get_piece_shape(g, 2, 0) == 1 &&
         game_get_piece_shape(g, 2, 1) == 1 &&
         game_get_piece_shape(g, 2, 2) == 4 &&
         game_get_piece_shape(g, 2, 3) == 1 &&
         game_get_piece_shape(g, 2, 4) == 2 &&
         game_get_piece_shape(g, 3, 0) == 1 &&
         game_get_piece_shape(g, 3, 1) == 4 &&
         game_get_piece_shape(g, 3, 2) == 4 &&
         game_get_piece_shape(g, 3, 3) == 3 &&
         game_get_piece_shape(g, 3, 4) == 2 &&
         game_get_piece_shape(g, 4, 0) == 1 &&
         game_get_piece_shape(g, 4, 1) == 4 &&
         game_get_piece_shape(g, 4, 2) == 1 &&
         game_get_piece_shape(g, 4, 3) == 1 &&
         game_get_piece_shape(g, 4, 4) == 1;
}

bool test_has_half_edge() {
  game g = game_new_empty();
  game_set_piece_shape(g, 0, 0, SEGMENT);
  game_set_piece_orientation(g, 0, 0, NORTH);
  bool test1 = game_has_half_edge(g, 0, 0, NORTH);
  bool test2 = game_has_half_edge(g, 0, 0, SOUTH);
  bool test3 = !game_has_half_edge(g, 0, 0, EAST);
  bool test4 = !game_has_half_edge(g, 0, 0, WEST);
  game_set_piece_shape(g, 0, 0, CROSS);
  game_set_piece_orientation(g, 0, 0, NORTH);
  bool test5 = game_has_half_edge(g, 0, 0, NORTH);
  bool test6 = game_has_half_edge(g, 0, 0, SOUTH);
  bool test7 = game_has_half_edge(g, 0, 0, EAST);
  bool test8 = game_has_half_edge(g, 0, 0, WEST);
  game_delete(g);

  return test1 && test2 && test3 && test4 && test5 && test6 && test7 && test8;
}

bool test_get_ajacent_square() {
  game g = game_new_empty_ext(5, 5, false);
  uint pi_next, pj_next;
  bool test1 = game_get_ajacent_square(g, 0, 0, EAST, &pi_next, &pj_next);
  bool test2 = game_get_ajacent_square(g, 0, 0, SOUTH, &pi_next, &pj_next);
  bool test3 = !game_get_ajacent_square(g, 0, 0, NORTH, &pi_next, &pj_next);
  bool test4 = !game_get_ajacent_square(g, 0, 0, WEST, &pi_next, &pj_next);
  game_delete(g);
  game f = game_new_empty_ext(5, 5, true);
  bool test5 = game_get_ajacent_square(g, 0, 0, NORTH, &pi_next, &pj_next);
  bool test6 = game_get_ajacent_square(g, 0, 0, WEST, &pi_next, &pj_next);
  game_delete(f);
  return test1 && test2 && test3 && test4 && test5 && test6;
}

bool test_check_edge() {
  game g = game_default_solution();
  edge_status x = game_check_edge(g, 0, 0, EAST);
  edge_status y = game_check_edge(g, 0, 0, SOUTH);
  bool test1 = (x != MISMATCH) && (y != MISMATCH);
  game_play_move(g, 0, 0, 1);
  x = game_check_edge(g, 0, 0, EAST);
  y = game_check_edge(g, 0, 0, SOUTH);
  bool test2 = (x == MISMATCH) || (y == MISMATCH);
  game_delete(g);
  return test1 && test2;
}
bool test_is_well_paired() {
  bool all_tests = true;

  game null_game = NULL;
  if (game_is_well_paired(null_game) != false) {
    fprintf(stderr, "Failed: NULL game test\n");
    all_tests = false;
  }

  game g = game_default_solution();
  if (g == NULL) return false;
  if (!game_is_well_paired(g)) {
    fprintf(stderr, "Failed: Default solution test\n");
    all_tests = false;
  }
  game_delete(g);

  g = game_default();
  if (g == NULL) return false;
  if (game_is_well_paired(g)) {
    fprintf(stderr, "Failed: Default game test\n");
    all_tests = false;
  }
  game_delete(g);

  game single = game_new_empty_ext(1, 1, false);
  if (single == NULL) return false;
  game_set_piece_shape(single, 0, 0, CROSS);
  game_set_piece_orientation(single, 0, 0, NORTH);
  if (!game_is_well_paired(single)) {
    fprintf(stderr, "Failed: 1x1 cross test\n");
    all_tests = false;
  }
  game_delete(single);

  game empty = game_new_empty_ext(3, 3, true);
  if (empty == NULL) return false;
  if (!game_is_well_paired(empty)) {
    fprintf(stderr, "Failed: Empty board test\n");
    all_tests = false;
  }
  game_delete(empty);

  game mixed = game_new_empty_ext(2, 2, true);
  if (mixed == NULL) return false;
  game_set_piece_shape(mixed, 0, 0, CROSS);
  game_set_piece_shape(mixed, 0, 1, SEGMENT);
  game_set_piece_shape(mixed, 1, 0, TEE);
  game_set_piece_shape(mixed, 1, 1, EMPTY);

  for (uint i = 0; i < game_nb_rows(mixed); i++) {
    for (uint j = 0; j < game_nb_cols(mixed); j++) {
      if (game_get_piece_shape(mixed, i, j) != EMPTY) {
        game_set_piece_orientation(mixed, i, j, NORTH);
      }
    }
  }

  if (game_is_well_paired(mixed)) {
    all_tests = false;
  }
  game_delete(mixed);

  game segments = game_new_empty_ext(2, 2, false);
  if (segments == NULL) return false;

  direction dirs[] = {NORTH, SOUTH, EAST, WEST};
  for (int i = 0; i < 4; i++) {
    game_set_piece_shape(segments, 0, 0, SEGMENT);
    game_set_piece_orientation(segments, 0, 0, dirs[i]);
    if (game_is_well_paired(segments)) {
      all_tests = false;
      break;
    }
  }
  game_delete(segments);

  game orig = game_default_solution();
  if (orig == NULL) return false;
  game copy = game_copy(orig);
  if (copy == NULL) {
    game_delete(orig);
    return false;
  }

  if (!game_equal(orig, copy, false) ||  // Added false as the third parameter
      game_is_well_paired(orig) != game_is_well_paired(copy)) {
    all_tests = false;
  }
  game_delete(orig);
  game_delete(copy);

  return all_tests;
}

bool test_default_solution() {
  game g = game_default_solution();
  bool test1 = game_is_well_paired(g);
  bool test2 = game_is_connected(g);
  bool test3 = (g != NULL);
  bool test4 = check_default_shape(g);
  game_delete(g);
  return test1 && test2 && test3 && test4;
}

bool test_is_connected() {
  game g = game_default();
  bool test1 = !game_is_connected(g);
  game_delete(g);
  g = game_default_solution();
  bool test2 = game_is_connected(g);
  game_set_piece_shape(g, 3, 3, 1);
  game_set_piece_orientation(g, 3, 3, WEST);
  game_set_piece_shape(g, 3, 4, 1);
  game_set_piece_orientation(g, 3, 4, NORTH);
  game_set_piece_orientation(g, 4, 3, EAST);
  game_set_piece_orientation(g, 4, 4, WEST);
  bool test3 = !game_is_connected(g);
  game_delete(g);
  game f = game_new_empty_ext(3, 3, true);
  for (int i = 0; i < f->nb_rows; i++) {
    for (int j = 0; j < f->nb_cols; j++) {
      game_set_piece_shape(f, i, j, CROSS);
      game_set_piece_orientation(f, i, j, NORTH);
    }
  }
  bool test4 = game_is_connected(f);
  game_delete(f);
  return test1 && test2 && test3 && test4;
}
bool test_game_undo() {
    bool all_tests = true;
    
    // Test 1: Basic undo test on a game after a move
    game g = game_default();
    if (g == NULL) {
        return false;
    }

    shape initial_shape = game_get_piece_shape(g, 0, 0);
    direction initial_dir = game_get_piece_orientation(g, 0, 0);
    
    // Perform a move
    game_play_move(g, 0, 0, 1);
    
    // Undo the move
    game_undo(g);
    
    // Check if the shape and direction are reverted back to initial state
    if (game_get_piece_shape(g, 0, 0) != initial_shape ||
        game_get_piece_orientation(g, 0, 0) != initial_dir) {
        fprintf(stderr, "Failed: Basic undo test\n");
        all_tests = false;
    }
    
    // Test 2: Undo on a fresh game (no moves yet)
    game g2 = game_default();
    if (g2 == NULL) {
        game_delete(g);
        return false;
    }

    // Try to undo on a fresh game (should not change anything)
    game_undo(g2);
    
    // Ensure that g2 is still equal to the default game state
    if (!game_equal(g2, game_default(), false)) {
        fprintf(stderr, "Failed: Undo on fresh game test\n");
        all_tests = false;
    }

    // Test 3: Multiple undos after several moves
    game g3 = game_default();
    if (g3 == NULL) {
        game_delete(g);
        game_delete(g2);
        return false;
    }
    
    // Perform several moves
    game_play_move(g3, 0, 0, 1);
    game_play_move(g3, 1, 1, 2);
    game_play_move(g3, 2, 2, 1);
    
    // Undo the last three moves
    game_undo(g3);
    game_undo(g3);
    game_undo(g3);
    
    // Check if the game has reverted to the default state
    if (!game_equal(g3, game_default(), false)) {
        fprintf(stderr, "Failed: Multiple undos test\n");
        all_tests = false;
    }

    // Clean up all game instances
    game_delete(g);
    game_delete(g2);
    game_delete(g3);
    
    return all_tests;
}

bool test_default() {
  game g = game_default();
  bool test1 = (g != NULL);
  bool test2 = check_default(g);
  game_delete(g);

  return test1 && test2;
}

bool test_game_nb_rows() {
  game g = game_new_empty_ext(5, 3, true);
  bool test1 = (game_nb_rows(g) == 5);
  return test1;
}

int test_dummy() { exit(EXIT_SUCCESS); }

int main(int argc, char* argv[]) {
  fprintf(stderr, "=> Start test \"%s\"\n", argv[1]);
  bool ok = false;
  if (strcmp("dummy", argv[1]) == 0) {
    ok = test_dummy();
  } else if (strcmp("is_connected", argv[1]) == 0) {
    ok = test_is_connected();
  } else if (strcmp("default", argv[1]) == 0) {
    ok = test_default();
  } else if (strcmp("default_solution", argv[1]) == 0) {
    ok = test_default_solution();
  } else if (strcmp("is_well_paired", argv[1]) == 0) {
    ok = test_is_well_paired();
  } else if (strcmp("check_edge", argv[1]) == 0) {
    ok = test_check_edge();
  } else if (strcmp("get_ajacent_square", argv[1]) == 0) {
    ok = test_get_ajacent_square();
  } else if (strcmp("has_half_edge", argv[1]) == 0) {
    ok = test_has_half_edge();
  } else if (strcmp("game_undo", argv[1]) == 0) {
    ok = test_game_undo();
  } else if (strcmp("game_nb_rows", argv[1]) == 0) {
    ok = test_game_nb_rows();
  } else {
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
}
