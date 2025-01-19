#include "game_aux.h"
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "game_aux.h"
#include "game_ext.h"
#include "game_struct.h"
#include "queue.h"
// Convertit une pièce et son orientation en un caractère pour l'affichage.
char* piece_to_char(shape s, direction d) {
  if (s == EMPTY) { // Si la pièce est vide
    return " ";
  } else if (s == ENDPOINT) { // Si la pièce est un point terminal
    if (d == NORTH) return "^";
    else if (d == EAST) return ">";
    else if (d == SOUTH) return "v";
    else if (d == WEST) return "<";
  } else if (s == SEGMENT) { // Si la pièce est un segment
    if (d == NORTH || d == SOUTH) return "|";
    else if (d == EAST || d == WEST) return "-";
  } else if (s == CORNER) { // Si la pièce est un coin
    if (d == NORTH) return "└";
    else if (d == EAST) return "┌";
    else if (d == SOUTH) return "┐";
    else if (d == WEST) return "┘";
  } else if (s == TEE) { // Si la pièce est un T
    if (d == NORTH) return "┴";
    else if (d == EAST) return "├";
    else if (d == SOUTH) return "┬";
    else if (d == WEST) return "┤";
  } else if (s == CROSS) { // Si la pièce est une croix
    return "+";
  }
  return "?"; // Pour les cas non définis
}

// Affiche le plateau de jeu avec les coordonnées et les pièces.
void game_print(cgame g) {
  // Affichage des coordonnées de colonnes
  printf("   ");
  for (int x = 0; x < game_nb_cols(g); x++) {
    printf("%d ", x);
  }
  printf("\n   ");
  
  // Ligne de séparation
  for (int x = 0; x < game_nb_cols(g); x++) {
    printf("--");
  }
  printf("-\n");

  // Parcours et affichage des lignes
  for (int y = 0; y < game_nb_rows(g); y++) {
    printf("%d |", y); // Coordonnée de ligne
    for (int x = 0; x < game_nb_cols(g); x++) {
      // Obtient la pièce et son orientation
      shape s = game_get_piece_shape(g, y, x);
      direction d = game_get_piece_orientation(g, y, x);
      printf("%s ", piece_to_char(s, d)); // Affiche le caractère correspondant
    }
    printf("|\n");
  }

  // Ligne de séparation finale
  printf("   ");
  for (int x = 0; x < game_nb_cols(g); x++) {
    printf("--");
  }
  printf("-\n");
}

// Initialise un jeu par défaut avec des pièces pré-définies.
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
// Vérifie si une case adjacente existe en fonction de la direction.
bool game_get_ajacent_square(cgame g, uint i, uint j, direction d,
                             uint* pi_next, uint* pj_next) {
  if (i >= game_nb_rows(g) || j >= game_nb_cols(g) || !pi_next || !pj_next) {
    return false;
  }

  *pi_next = i;
  *pj_next = j; // Initialisation des coordonnées suivantes

  // Adapte les coordonnées selon la direction
  switch (d) {
    case NORTH:
      if (i > 0) {
        *pi_next = i - 1;
        return true;
      } else if (game_is_wrapping(g)) {
        *pi_next = game_nb_rows(g) - 1;
        return true;
      }
      break;

    case EAST:
      if (j < game_nb_cols(g) - 1) {
        *pj_next = j + 1;
        return true;
      } else if (game_is_wrapping(g)) {
        *pj_next = 0;
        return true;
      }
      break;

    case SOUTH:
      if (i < game_nb_rows(g) - 1) {
        *pi_next = i + 1;
        return true;
      } else if (game_is_wrapping(g)) {
        *pi_next = 0;
        return true;
      }
      break;

    case WEST:
      if (j > 0) {
        *pj_next = j - 1;
        return true;
      } else if (game_is_wrapping(g)) {
        *pj_next = game_nb_cols(g) - 1;
        return true;
      }
      break;

    default:
      return false;
  }
  return false;
}
// Vérifie si une case possède une demi-arête dans une direction donnée.
bool game_has_half_edge(cgame g, uint i, uint j, direction d) {
  if (g == NULL || i >= game_nb_rows(g) || j >= game_nb_cols(g)) return false;
  
  // Vérifie selon le type de pièce
  if (g->shape[i][j] == EMPTY) return false;
  else if (g->shape[i][j] == SEGMENT) {
    return (d == g->direction[i][j] || d == (g->direction[i][j] + 2) % 4);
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

// Vérifie l'état d'une arête entre deux cases adjacentes.
edge_status game_check_edge(cgame g, uint i, uint j, direction d) {
  // Vérifications des limites
  if (g == NULL || i >= game_nb_rows(g) || j >= game_nb_cols(g)) exit(EXIT_FAILURE);

  bool hashalf1, hashalf2;

  // Vérifie les demi-arêtes selon la direction
  switch (d) {
    case NORTH:
      hashalf1 = game_has_half_edge(g, i, j, NORTH);
      hashalf2 = (i == 0 && game_is_wrapping(g)) ? game_has_half_edge(g, game_nb_rows(g) - 1, j, SOUTH) : game_has_half_edge(g, i - 1, j, SOUTH);
      break;
    case SOUTH:
      hashalf1 = game_has_half_edge(g, i, j, SOUTH);
      hashalf2 = (i == game_nb_rows(g) - 1 && game_is_wrapping(g)) ? game_has_half_edge(g, 0, j, NORTH) : game_has_half_edge(g, i + 1, j, NORTH);
      break;
    case WEST:
      hashalf1 = game_has_half_edge(g, i, j, WEST);
      hashalf2 = (j == 0 && game_is_wrapping(g)) ? game_has_half_edge(g, i, game_nb_cols(g) - 1, EAST) : game_has_half_edge(g, i, j - 1, EAST);
      break;
    case EAST:
      hashalf1 = game_has_half_edge(g, i, j, EAST);
      hashalf2 = (j == game_nb_cols(g) - 1 && game_is_wrapping(g)) ? game_has_half_edge(g, i, 0, WEST) : game_has_half_edge(g, i, j + 1, WEST);
      break;
    default:
      return NOEDGE;
  }

  // Détermine l'état de l'arête
  if (hashalf1 && hashalf2) return MATCH;
  else if (hashalf1 || hashalf2) return MISMATCH;
  else return NOEDGE;
}

// Vérifie si toutes les arêtes du jeu sont bien appariées.
bool game_is_well_paired(cgame g) {
  if (g == NULL) return false;

  for (int i = 0; i < game_nb_rows(g); i++) {
    for (int j = 0; j < game_nb_cols(g); j++) {
      if (game_get_piece_shape(g, i, j) != EMPTY) {
        for (direction dir = NORTH; dir < NB_DIRS; dir++) {
          if (game_check_edge(g, i, j, dir) == MISMATCH) return false;
        }
      }
    }
  }
  return true;
}

// Vérifie si toutes les pièces connectées forment un seul composant.

bool game_is_connected(cgame g) {
  // Vérifie si le jeu est connecté. Retourne true si toutes les pièces non vides sont connectées via leurs bords correspondants.

  if (g == NULL) exit(EXIT_FAILURE); // Vérification que le jeu n'est pas NULL.

  // Initialisation de la matrice de booléens pour suivre les cases visitées.
  bool** visited = malloc(game_nb_cols(g) * sizeof(bool*));
  for (uint i = 0; i < game_nb_cols(g); i++) {
    visited[i] = malloc(game_nb_rows(g) * sizeof(bool));
    for (uint j = 0; j < game_nb_rows(g); j++) {
      visited[i][j] = false; // Toutes les cases sont initialement marquées comme non visitées.
    }
  }

  // Recherche d'une première pièce non vide comme point de départ pour le parcours.
  uint start_i = 0, start_j = 0;
  for (uint i = 0; i < game_nb_cols(g); i++) {
    for (uint j = 0; j < game_nb_rows(g); j++) {
      if (game_get_piece_shape(g, i, j) != EMPTY) {
        start_i = i;
        start_j = j;
        i = game_nb_cols(g); // Sortie de la boucle extérieure.
        break;
      }
    }
  }

  // Si aucune pièce n'est trouvée (toutes les cases sont vides), le jeu est considéré comme connecté.
  if (game_get_piece_shape(g, start_i, start_j) == EMPTY) {
    for (uint i = 0; i < game_nb_cols(g); i++) {
      free(visited[i]);
    }
    free(visited);
    return true;
  }

  // Initialisation d'une pile pour effectuer un parcours en profondeur (DFS).
  uint stack[game_nb_cols(g) * game_nb_rows(g)][2], top = 0;
  stack[top][0] = start_i, stack[top][1] = start_j, top++; // Ajout du point de départ à la pile.
  visited[start_i][start_j] = true; // Marque la case de départ comme visitée.

  // Parcours en profondeur pour explorer toutes les pièces connectées.
  while (top > 0) {
    uint i = stack[--top][0], j = stack[top][1]; // Dépile une case.
    for (direction d = 0; d < NB_DIRS; d++) {
      // Calcul des coordonnées voisines dans la direction d.
      uint ni = i + (d == SOUTH ? 1 : d == NORTH ? -1 : 0);
      uint nj = j + (d == EAST ? 1 : d == WEST ? -1 : 0);

      // Vérifie si la case voisine est valide, non vide, non visitée et connectée via des bords compatibles.
      if (ni < game_nb_cols(g) && nj < game_nb_rows(g) &&
          game_get_piece_shape(g, ni, nj) != EMPTY && !visited[ni][nj] &&
          game_has_half_edge(g, i, j, d) &&
          game_has_half_edge(g, ni, nj, (d + 2) % NB_DIRS)) {
        stack[top][0] = ni, stack[top][1] = nj, top++; // Ajout de la case voisine à la pile.
        visited[ni][nj] = true; // Marque la case voisine comme visitée.
      }
    }
  }

  // Vérifie si toutes les pièces non vides ont été visitées.
  for (uint i = 0; i < game_nb_cols(g); i++) {
    for (uint j = 0; j < game_nb_rows(g); j++) {
      if (game_get_piece_shape(g, i, j) != EMPTY && !visited[i][j]) {
        // Libère la mémoire et retourne false si une pièce non visitée est trouvée.
        for (uint k = 0; k < game_nb_cols(g); k++) {
          free(visited[k]);
        }
        free(visited);
        return false;
      }
    }
  }

  // Libère la mémoire allouée pour la matrice visited.
  for (uint i = 0; i < game_nb_cols(g); i++) {
    free(visited[i]);
  }
  free(visited);

  return true; // Toutes les pièces non vides sont connectées.
}