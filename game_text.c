#include <stdio.h>
#include <stdlib.h>

#include "game.h"
#include "game_aux.h"
#include "game_ext.h"
#include "queue.h"

int main() {
  game g = game_default();
  while (!game_won(g)) {
    game_print(g);
    printf("Entrez 'h' pour afficher l'aide\n ");
    char c;
    scanf(" %c", &c);
    if (c == 'h') {
      printf("Entrez 'r' pour renitialiser la grille. \n ");
      printf("Entrez 'q' quitter. \n ");
      printf("Entrez 'c' tourner la pièce dans le sens horaire. \n ");
      printf("Entrez 'a' tourner la pièce dans le sens anti-horaire. \n ");
      printf("Entrez 'z' pour annuler le dernier coup. \n ");
      printf("Entrez 'y' pour refaire le dernier coup. \n ");
    }
    if (c == 'z') {
      game_undo(g);
    }
    if (c == 'y') {
      game_redo(g);
    }
    if (c == 'r') {
      g = game_default();
    }
    if (c == 'q') {
      game_delete(g);
      printf("shame. \n ");
      return EXIT_SUCCESS;
    }
    if (c == 'z') {
      game_undo(g);
    }
    if (c == 'y') {
      game_redo(g);
    }
    if (c == 'c' || c == 'a') {
      int i, j;
      scanf("%d %d", &i, &j);
      if (c == 'c') {
        game_play_move(g, i, j, 1);
      }
      if (c == 'a') {
        game_play_move(g, i, j, -1);
      }
    }
  }

  game_print(g);
  game_delete(g);
  printf("congratulations. \n ");
  return EXIT_SUCCESS;
}
