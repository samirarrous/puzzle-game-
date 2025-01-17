#include "game_aux.h"

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game_ext.h"
#include "game_struct.h"
#include "queue.h"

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
  } else if (s == CROSS) {
    return "+";
  }
  return "?";
}

void game_print(cgame g) {
  printf("   ");
  for (int x = 0; x < g->nb_cols; x++) {
    printf("%d ", x);
  }
  printf("\n   ");
  for (int x = 0; x < g->nb_cols; x++) {
    printf("--");
  }
  printf("-\n");
  for (int y = 0; y < g->nb_rows; y++) {
    printf("%d |", y);
    for (int x = 0; x < g->nb_cols; x++) {
      shape s = game_get_piece_shape(g, y, x);
      direction d = game_get_piece_orientation(g, y, x);
      printf("%s ", piece_to_char(s, d));
    }
    printf("|\n");
  }
  printf("   ");
  for (int x = 0; x < g->nb_cols; x++) {
    printf("--");
  }
  printf("-\n");
}

game game_default(void) {
  game g = game_new_empty_ext(5, 5, false);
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
  if (i >= game_nb_rows(g) || j >= game_nb_cols(g) || !pi_next || !pj_next) {
    return false;
  }

  *pi_next = i;
  *pj_next = j;

  switch (d) {
    case NORTH:
      if (i > 0) {
        *pi_next = i - 1;
        return true;
      } else if (g->wrapping) {
        *pi_next = g->nb_rows - 1;
        return true;
      }
      break;

    case EAST:
      if (j < g->nb_cols - 1) {
        *pj_next = j + 1;
        return true;
      } else if (g->wrapping) {
        *pj_next = 0;
        return true;
      }
      break;

    case SOUTH:
      if (i < g->nb_rows - 1) {
        *pi_next = i + 1;
        return true;
      } else if (g->wrapping) {
        *pi_next = 0;
        return true;
      }
      break;

    case WEST:
      if (j > 0) {
        *pj_next = j - 1;
        return true;
      } else if (g->wrapping) {
        *pj_next = g->nb_cols - 1;
        return true;
      }
      break;

    default:
      return false;
  }
  return false;
}
bool game_has_half_edge(cgame g, uint i, uint j, direction d) {
  if (g == NULL || i >= game_nb_rows(g) || j >= game_nb_cols(g)) {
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
  } else if (g->shape[i][j] == CROSS) {
    return true;
  }

  return false;
}
edge_status game_check_edge(cgame g, uint i, uint j, direction d) {
  if (g == NULL || i >= game_nb_rows(g) || j >= game_nb_cols(g)) {
    exit(EXIT_FAILURE);
  }
  bool hashalf1, hashalf2;

  switch (d) {
    case NORTH:
      hashalf1 = game_has_half_edge(g, i, j, NORTH);
      if (i == 0) {
        if (g->wrapping) {
          hashalf2 = game_has_half_edge(g, g->nb_rows - 1, j, SOUTH);
        } else {
          return hashalf1 ? MISMATCH : NOEDGE;
        }
      } else {
        hashalf2 = game_has_half_edge(g, i - 1, j, SOUTH);
      }
      break;

    case SOUTH:
      hashalf1 = game_has_half_edge(g, i, j, SOUTH);
      if (i == g->nb_rows - 1) {
        if (g->wrapping) {
          hashalf2 = game_has_half_edge(g, 0, j, NORTH);
        } else {
          return hashalf1 ? MISMATCH : NOEDGE;
        }
      } else {
        hashalf2 = game_has_half_edge(g, i + 1, j, NORTH);
      }
      break;

    case WEST:
      hashalf1 = game_has_half_edge(g, i, j, WEST);
      if (j == 0) {
        if (g->wrapping) {
          hashalf2 = game_has_half_edge(g, i, g->nb_cols - 1, EAST);
        } else {
          return hashalf1 ? MISMATCH : NOEDGE;
        }
      } else {
        hashalf2 = game_has_half_edge(g, i, j - 1, EAST);
      }
      break;

    case EAST:
      hashalf1 = game_has_half_edge(g, i, j, EAST);
      if (j == g->nb_cols - 1) {
        if (g->wrapping) {
          hashalf2 = game_has_half_edge(g, i, 0, WEST);
        } else {
          return hashalf1 ? MISMATCH : NOEDGE;
        }
      } else {
        hashalf2 = game_has_half_edge(g, i, j + 1, WEST);
      }
      break;

    default:
      return NOEDGE;
  }

  if (hashalf1 && hashalf2) {
    return MATCH;
  } else if (hashalf1 || hashalf2) {
    return MISMATCH;
  } else {
    return NOEDGE;
  }
}

bool game_is_well_paired(cgame g) {
  if (g == NULL) {
    return false;
  }
  for (int i = 0; i < g->nb_rows; i++) {
    for (int j = 0; j < g->nb_cols; j++) {
      if (game_get_piece_shape(g, i, j) != EMPTY) {
        for (direction dir = NORTH; dir < NB_DIRS; dir++) {
          if (game_check_edge(g, i, j, dir) == MISMATCH) {
            return false;
          }
        }
      }
    }
  }
  return true;
}

bool game_is_connected(cgame g) {
  if (g == NULL) exit(EXIT_FAILURE);

  bool** visited = malloc(g->nb_cols * sizeof(bool*));
  for (uint i = 0; i < g->nb_cols; i++) {
    visited[i] = malloc(g->nb_rows * sizeof(bool));
    for (uint j = 0; j < g->nb_rows; j++) {
      visited[i][j] = false;
    }
  }

  uint start_i = 0, start_j = 0;
  for (uint i = 0; i < g->nb_cols; i++) {
    for (uint j = 0; j < g->nb_rows; j++) {
      if (game_get_piece_shape(g, i, j) != EMPTY) {
        start_i = i;
        start_j = j;
        i = g->nb_cols;
        break;
      }
    }
  }

  if (game_get_piece_shape(g, start_i, start_j) == EMPTY) {
    for (uint i = 0; i < g->nb_cols; i++) {
      free(visited[i]);
    }
    free(visited);
    return true;
  }

  uint stack[g->nb_cols * g->nb_rows][2], top = 0;
  stack[top][0] = start_i, stack[top][1] = start_j, top++;
  visited[start_i][start_j] = true;

  while (top > 0) {
    uint i = stack[--top][0], j = stack[top][1];
    for (direction d = 0; d < NB_DIRS; d++) {
      uint ni = i + (d == SOUTH ? 1 : d == NORTH ? -1 : 0);
      uint nj = j + (d == EAST ? 1 : d == WEST ? -1 : 0);
      if (ni < g->nb_cols && nj < g->nb_rows &&
          game_get_piece_shape(g, ni, nj) != EMPTY && !visited[ni][nj] &&
          game_has_half_edge(g, i, j, d) &&
          game_has_half_edge(g, ni, nj, (d + 2) % NB_DIRS)) {
        stack[top][0] = ni, stack[top][1] = nj, top++;
        visited[ni][nj] = true;
      }
    }
  }

  for (uint i = 0; i < g->nb_cols; i++) {
    for (uint j = 0; j < g->nb_rows; j++) {
      if (game_get_piece_shape(g, i, j) != EMPTY && !visited[i][j]) {
        for (uint k = 0; k < g->nb_cols; k++) {
          free(visited[k]);
        }
        free(visited);
        return false;
      }
    }
  }

  for (uint i = 0; i < g->nb_cols; i++) {
    free(visited[i]);
  }
  free(visited);
  return true;
}