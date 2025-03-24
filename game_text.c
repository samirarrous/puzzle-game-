#include <stdio.h>
#include <stdlib.h>

#include "game.h"
#include "game_aux.h"
#include "game_ext.h"
#include "game_tools.h"
#include "queue.h"

/**
 * Programme principal du jeu :
 *
 * - Charge une partie à partir d'un fichier si un argument est fourni,
 *   sinon initialise une partie par défaut.
 * - Boucle principale du jeu :
 *   - Affiche l'état actuel de la grille.
 *   - Attend l'entrée de l'utilisateur pour exécuter des commandes :
 *     - 'h' : Affiche l'aide des commandes disponibles.
 *     - 'r' : Réinitialise la grille en mélangeant les pièces.
 *     - 'q' : Quitte le jeu et libère la mémoire.
 *     - 'c' / 'a' : Tourne une pièce aux coordonnées fournies (sens horaire /
 * antihoraire).
 *     - 'z' / 'y' : Annule / refait le dernier coup.
 *     - 's' : Sauvegarde la partie dans un fichier.
 * - Termine lorsque le joueur gagne en connectant correctement toutes les
 * pièces.
 * - Affiche un message de victoire et libère la mémoire avant de quitter.
 */

int main(int argc, char* argv[]) {
  game g;

  // Load game from file if provided
  if (argc > 1) {
    g = game_load(argv[1]);
    if (g == NULL) {
      printf("Failed to load game from file '%s'.\n", argv[1]);
      return EXIT_FAILURE;
    }
  } else {
    g = game_default();
  }

  // Main game loop
  while (!game_won(g)) {
    game_print(g);

    // Display help message
    printf("Entrez 'h' pour afficher l'aide\n ");
    char c;
    if (scanf(" %c", &c) != 1) {  // Check if exactly one character was read
      printf("Erreur de lecture d'entrée. Veuillez réessayer.\n");
      continue;
    }

    // Handle user commands
    if (c == 'h') {
      printf("Entrez 'r' pour réinitialiser la grille.\n");
      printf("Entrez 'q' pour quitter.\n");
      printf("Entrez 'c' pour tourner la pièce dans le sens horaire.\n");
      printf("Entrez 'a' pour tourner la pièce dans le sens anti-horaire.\n");
      printf("Entrez 'z' pour annuler le dernier coup.\n");
      printf("Entrez 'y' pour refaire le dernier coup.\n");
      printf("Entrez 's' pour sauvegarder la partie.\n");
    } else if (c == 'z') {
      game_undo(g);
    } else if (c == 'y') {
      game_redo(g);
    } else if (c == 'r') {
      // Free the current game before resetting
      game_shuffle_orientation(g);
    } else if (c == 'q') {
      game_delete(g);
      printf("Au revoir !\n");
      return EXIT_SUCCESS;
    } else if (c == 'c' || c == 'a') {
      int i, j;
      if (scanf("%d %d", &i, &j) != 2) {  // Ensure two integers are read
        printf("Entrée invalide. Veuillez entrer deux coordonnées valides.\n");
        continue;
      }
      if (c == 'c') {
        game_play_move(g, i, j, 1);
      } else if (c == 'a') {
        game_play_move(g, i, j, -1);
      }
    } else if (c == 's') {
      char filename[256];
      if (scanf("%255s", filename) == 1) {  // Ensure a string is read
        printf("Erreur lors de la saisie du nom de fichier.\n");
        game_save(g, filename);
        continue;
      }
      printf("Partie sauvegardée dans '%s'.\n", filename);

    } else {
      printf("Commande inconnue. Veuillez réessayer.\n");
    }
  }

  // Game won
  game_print(g);
  game_delete(g);
  printf("Félicitations ! Vous avez gagné !\n");
  return EXIT_SUCCESS;
}