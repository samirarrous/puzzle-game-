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
  game g = game_default_solution();
  bool test1 = game_is_well_paired(g);
  game_play_move(g, 0, 0, 1);
  bool test3 = !game_is_well_paired(g);
  g = game_default();
  bool test2 = !game_is_well_paired(g);
  game copie = game_new_empty_ext(3, 3, true);
  if (copie == NULL) {
    return NULL;
  }

  for (uint i = 0; i < 3; i++) {
    for (uint j = 0; j < 3; j++) {
      copie->shape[i][j] = CROSS;
      copie->direction[i][j] = NORTH;
    }
  }
  bool test4 = game_is_well_paired(copie);

  game_delete(g);
  g = game_new_empty_ext(2, 2, false);
  for (int i = 0; i < g->nb_rows; i++) {
    for (int j = 0; j < g->nb_cols; j++) {
      game_set_piece_shape(g, i, j, SEGMENT);
      game_set_piece_orientation(g, i, j, NORTH);
    }
  }
  bool test6 = !game_is_well_paired(g);
  game_delete(g);
  return test1 && test2 && test3 && test4 && test6;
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
  game f = game_new_empty_ext(3,3,true);
  for (int i = 0; i < f->nb_rows; i++) {
    for (int j = 0; j < f->nb_cols; j++) {
      game_set_piece_shape(f, i, j, CROSS);
      game_set_piece_orientation(f, i, j, NORTH);
    }
  }
  bool test4 = game_is_connected(f);
  game c = game_new_empty_ext(3,3,false);
  for (int i = 0; i < c->nb_rows; i++) {
    for (int j = 0; j < c->nb_cols; j++) {
      game_set_piece_shape(c, i, j, CROSS);
      game_set_piece_orientation(c, i, j, NORTH);
    }
  }
  bool test5 = !game_is_connected(c);
  game_delete(f);
  game_delete(c);
  return test1 && test2 && test3 && test4 && test5;
}
bool test_game_undo() {
  game g = game_default();
  game_play_move(g, 0, 0, 1);
  game_undo(g);
  bool test1 = check_default(g);
  game_delete(g);
  return test1;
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
