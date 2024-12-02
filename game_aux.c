#include "game_aux.h"

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "game_struct.h"

char* piece_to_char(shape s, direction d) {
  if (s == EMPTY) {
    return " ";
  } else if (s == ENDPOINT) {
    if (d == NORTH)
      return "^";
    else if (d == EAST)
      return ">";
    else if (d == SOUTH)
      return "v";
    else if (d == WEST)
      return "<";
  } else if (s == SEGMENT) {
    if (d == NORTH || d == SOUTH)
      return "|";
    else if (d == EAST || d == WEST)
      return "-";
  } else if (s == CORNER) {
    if (d == NORTH)
      return "└";
    else if (d == EAST)
      return "┌";
    else if (d == SOUTH)
      return "┐";
    else if (d == WEST)
      return "┘";
  } else if (s == TEE) {
    if (d == NORTH)
      return "┴";
    else if (d == EAST)
      return "├";
    else if (d == SOUTH)
      return "┬";
    else if (d == WEST)
      return "┤";
  }
  return "?";  // cas d'erreur
}

void game_print(cgame g) {
  printf("   ");
  for (int x = 0; x < DEFAULT_SIZE; x++) {
    printf("%d ", x);
  }
  printf("\n   ");
  for (int x = 0; x < DEFAULT_SIZE; x++) {
    printf("--");
  }
  printf("-\n");
  for (int y = 0; y < DEFAULT_SIZE; y++) {
    printf("%d |", y);
    for (int x = 0; x < DEFAULT_SIZE; x++) {
      shape s = game_get_piece_shape(g, x, y);
      direction d = game_get_piece_orientation(g, x, y);
      printf("%s ", piece_to_char(s, d));
    }
    printf("|\n");
  }
  printf("   ");
  for (int x = 0; x < DEFAULT_SIZE; x++) {
    printf("--");
  }
  printf("-\n");
}

game game_default(void) {
  game g = game_new_empty();
  if (g == NULL) {
    exit(EXIT_FAILURE);
  }
  game_set_piece_shape(g, 0, 0, CORNER);
  game_set_piece_orientation(g, 0, 0, WEST);
  game_set_piece_shape(g, 0, 1, ENDPOINT);
  game_set_piece_orientation(g, 0, 1, NORTH);
  game_set_piece_shape(g, 0, 2, ENDPOINT);
  game_set_piece_orientation(g, 0, 2, WEST);
  game_set_piece_shape(g, 0, 3, CORNER);
  game_set_piece_orientation(g, 0, 3, NORTH);
  game_set_piece_shape(g, 0, 4, ENDPOINT);
  game_set_piece_orientation(g, 0, 4, SOUTH);
  game_set_piece_shape(g, 1, 0, TEE);
  game_set_piece_orientation(g, 1, 0, SOUTH);
  game_set_piece_shape(g, 1, 1, TEE);
  game_set_piece_orientation(g, 1, 1, WEST);
  game_set_piece_shape(g, 1, 2, TEE);
  game_set_piece_orientation(g, 1, 2, NORTH);
  game_set_piece_shape(g, 1, 3, TEE);
  game_set_piece_orientation(g, 1, 3, EAST);
  game_set_piece_shape(g, 1, 4, TEE);
  game_set_piece_orientation(g, 1, 4, EAST);
  game_set_piece_shape(g, 2, 0, ENDPOINT);
  game_set_piece_orientation(g, 2, 0, EAST);
  game_set_piece_shape(g, 2, 1, ENDPOINT);
  game_set_piece_orientation(g, 2, 1, NORTH);
  game_set_piece_shape(g, 2, 2, TEE);
  game_set_piece_orientation(g, 2, 2, WEST);
  game_set_piece_shape(g, 2, 3, ENDPOINT);
  game_set_piece_orientation(g, 2, 3, WEST);
  game_set_piece_shape(g, 2, 4, SEGMENT);
  game_set_piece_orientation(g, 2, 4, EAST);
  game_set_piece_shape(g, 3, 0, ENDPOINT);
  game_set_piece_orientation(g, 3, 0, SOUTH);
  game_set_piece_shape(g, 3, 1, TEE);
  game_set_piece_orientation(g, 3, 1, SOUTH);
  game_set_piece_shape(g, 3, 2, TEE);
  game_set_piece_orientation(g, 3, 2, NORTH);
  game_set_piece_shape(g, 3, 3, CORNER);
  game_set_piece_orientation(g, 3, 3, WEST);
  game_set_piece_shape(g, 3, 4, SEGMENT);
  game_set_piece_orientation(g, 3, 4, NORTH);
  game_set_piece_shape(g, 4, 0, ENDPOINT);
  game_set_piece_orientation(g, 4, 0, EAST);
  game_set_piece_shape(g, 4, 1, TEE);
  game_set_piece_orientation(g, 4, 1, WEST);
  game_set_piece_shape(g, 4, 2, ENDPOINT);
  game_set_piece_orientation(g, 4, 2, SOUTH);
  game_set_piece_shape(g, 4, 3, ENDPOINT);
  game_set_piece_orientation(g, 4, 3, EAST);
  game_set_piece_shape(g, 4, 4, ENDPOINT);
  game_set_piece_orientation(g, 4, 4, SOUTH);
  return g;
}

game game_default_solution(void) {
  game g = game_new_empty();
  game_set_piece_shape(g, 0, 0, CORNER);
  game_set_piece_orientation(g, 0, 0, EAST);
  game_set_piece_shape(g, 0, 1, ENDPOINT);
  game_set_piece_orientation(g, 0, 1, WEST);
  game_set_piece_shape(g, 0, 2, ENDPOINT);
  game_set_piece_orientation(g, 0, 2, EAST);
  game_set_piece_shape(g, 0, 3, CORNER);
  game_set_piece_orientation(g, 0, 3, SOUTH);
  game_set_piece_shape(g, 0, 4, ENDPOINT);
  game_set_piece_orientation(g, 0, 4, SOUTH);
  game_set_piece_shape(g, 1, 0, TEE);
  game_set_piece_orientation(g, 1, 0, EAST);
  game_set_piece_shape(g, 1, 1, TEE);
  game_set_piece_orientation(g, 1, 1, SOUTH);
  game_set_piece_shape(g, 1, 2, TEE);
  game_set_piece_orientation(g, 1, 2, SOUTH);
  game_set_piece_shape(g, 1, 3, TEE);
  game_set_piece_orientation(g, 1, 3, NORTH);
  game_set_piece_shape(g, 1, 4, TEE);
  game_set_piece_orientation(g, 1, 4, WEST);
  game_set_piece_shape(g, 2, 0, ENDPOINT);
  game_set_piece_orientation(g, 2, 0, NORTH);
  game_set_piece_shape(g, 2, 1, ENDPOINT);
  game_set_piece_orientation(g, 2, 1, NORTH);
  game_set_piece_shape(g, 2, 2, TEE);
  game_set_piece_orientation(g, 2, 2, EAST);
  game_set_piece_shape(g, 2, 3, ENDPOINT);
  game_set_piece_orientation(g, 2, 3, WEST);
  game_set_piece_shape(g, 2, 4, SEGMENT);
  game_set_piece_orientation(g, 2, 4, NORTH);
  game_set_piece_shape(g, 3, 0, ENDPOINT);
  game_set_piece_orientation(g, 3, 0, EAST);
  game_set_piece_shape(g, 3, 1, TEE);
  game_set_piece_orientation(g, 3, 1, SOUTH);
  game_set_piece_shape(g, 3, 2, TEE);
  game_set_piece_orientation(g, 3, 2, NORTH);
  game_set_piece_shape(g, 3, 3, CORNER);
  game_set_piece_orientation(g, 3, 3, SOUTH);
  game_set_piece_shape(g, 3, 4, SEGMENT);
  game_set_piece_orientation(g, 3, 4, NORTH);
  game_set_piece_shape(g, 4, 0, ENDPOINT);
  game_set_piece_orientation(g, 4, 0, EAST);
  game_set_piece_shape(g, 4, 1, TEE);
  game_set_piece_orientation(g, 4, 1, NORTH);
  game_set_piece_shape(g, 4, 2, ENDPOINT);
  game_set_piece_orientation(g, 4, 2, WEST);
  game_set_piece_shape(g, 4, 3, ENDPOINT);
  game_set_piece_orientation(g, 4, 3, NORTH);
  game_set_piece_shape(g, 4, 4, ENDPOINT);
  game_set_piece_orientation(g, 4, 4, NORTH);
  return g;
}

bool game_get_ajacent_square(cgame g, uint i, uint j, direction d,
                             uint* pi_next, uint* pj_next) {
  if (g == NULL || pi_next == NULL || pj_next == NULL) {
    return false;
  }
  *pi_next = i;
  *pj_next = j;

  if (d == NORTH) {
    if (i == 0) return false;
    (*pi_next)--;
  } else if (d == SOUTH) {
    if (i >= DEFAULT_SIZE - 1) return false;
    (*pi_next)++;
  } else if (d == WEST) {
    if (j == 0) return false;
    (*pj_next)--;
  } else if (d == EAST) {
    if (j >= DEFAULT_SIZE - 1) return false;
    (*pj_next)++;
  } else {
    return false;
  }

  return true;
}
bool game_has_half_edge(cgame g, uint i, uint j, direction d) {
  if (g == NULL || i >= DEFAULT_SIZE || j >= DEFAULT_SIZE) {
    return false;
  }

  if (g->shape[i][j] == EMPTY) {
    return false;
  } else if (g->shape[i][j] == SEGMENT) {
    return (d == g->direction[i][j] || (d == (g->direction[i][j] + 2) % 4));
  } else if (g->shape[i][j] == ENDPOINT) {
    return (d == g->direction[i][j]);
  } else if (g->shape[i][j] == CORNER) {
    return (d == g->direction[i][j] || d == (g->direction[i][j] + 1) % 4);
  } else if (g->shape[i][j] == TEE) {
    return (d != (g->direction[i][j] + 2) % 4);
  }

  return false;
}

edge_status game_check_edge(cgame g, uint i, uint j, direction d) {
  if (g == NULL || i >= DEFAULT_SIZE || j >= DEFAULT_SIZE) {
    return NOEDGE;
  }
  uint i_next, j_next;
  if (!game_get_ajacent_square(g, i, j, d, &i_next, &j_next) ||
      g->shape[i][j] == EMPTY || g->shape[i_next][j_next] == EMPTY) {
    return NOEDGE;
  }

  bool halfedge = game_has_half_edge(g, i, j, d);
  bool halfedge1 = game_has_half_edge(g, i_next, j_next, (d + 2) % 4);

  if (halfedge && halfedge1) {
    return MATCH;
  } else if (halfedge || halfedge1) {
    return MISMATCH;
  } else {
    return NOEDGE;
  }
}

bool game_is_well_paired(cgame g) {
  for (uint i = 0; i < DEFAULT_SIZE; i++) {
    for (uint j = 0; j < DEFAULT_SIZE; j++) {
      for (direction d = 0; d < 4; d++) {
        if (game_check_edge(g, i, j, d) == MISMATCH) {
          return false;
        }
      }
    }
  }
  return true;
}

static bool is_valid_piece(cgame g, uint row, uint col) {
  return game_get_piece_shape(g, row, col) != EMPTY;
}

bool game_is_connected(cgame g) {
  if (g == NULL) {
    fprintf(stderr, "ERROR: INVALID POINTER\n");
    exit(EXIT_FAILURE);
  }

  bool visited[DEFAULT_SIZE][DEFAULT_SIZE];
  memset(visited, false, sizeof(visited));  // Initialise tout à false

  // Trouve une première pièce non vide pour commencer la recherche
  uint start_i = 0, start_j = 0;
  bool found_start = false;
  for (uint i = 0; i < DEFAULT_SIZE && !found_start; i++) {
    for (uint j = 0; j < DEFAULT_SIZE && !found_start; j++) {
      if (game_get_piece_shape(g, i, j) != EMPTY) {
        start_i = i;
        start_j = j;
        found_start = true;
      }
    }
  }

  // Si aucune pièce non vide n'est trouvée, le jeu est connecté (vide)
  if (!found_start) {
    return true;
  }

  // Lance la recherche en profondeur depuis la pièce de départ
  dfs(g, visited, start_i, start_j);

  // Vérifie que toutes les pièces non vides ont été visitées
  for (uint i = 0; i < DEFAULT_SIZE; i++) {
    for (uint j = 0; j < DEFAULT_SIZE; j++) {
      if (game_get_piece_shape(g, i, j) != EMPTY && !visited[i][j]) {
        return false;  // Une pièce non vide n'est pas connectée
      }
    }
  }
  return true;  // Toutes les pièces sont connectées
}

bool game_is_well_paired(cgame g) {
  if (g == NULL) {
    fprintf(stderr, "ERROR: INVALID POINTER\n");
    return false;
  }
  if (!game_is_connected(g)) {
    fprintf(stderr, "ERROR: INVALID POINTER\n");
    return false;
  }
  uint pi_next;
  uint pj_next;
  for (uint i = 0; i < DEFAULT_SIZE; i++) {
    for (uint j = 0; j < DEFAULT_SIZE; j++) {
      for (int d = 0; d < NB_DIRS; d++) {
        if (game_get_ajacent_square(g, i, j, d, &pi_next, &pj_next)) {
          if (game_check_edge(g, i, j, d) == MISMATCH) {
            return false;
          }
        }
      }
    }
  }
  return true;
}