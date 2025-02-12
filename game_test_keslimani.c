#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game.h"
#include "game_aux.h"
#include "game_tools.h"

// dummy testing
int test_dummy() { return EXIT_SUCCESS; }
#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game.h"
#include "game_aux.h"
#include "game_tools.h"

// Fonction de test pour game_load
int test_game_load() {
  // Nom du fichier de test
  char* test_filename = "default.txt";

  // Créer un fichier de test avec des données prédéfinies
  FILE* file = fopen(test_filename, "w");
  if (file == NULL) {
    printf("Erreur : Impossible de créer le fichier %s\n", test_filename);
    return EXIT_FAILURE;
  }

  // Écrire les données dans le fichier
  fprintf(file, "5 5 0\n");           // nb_rows, nb_cols, wrapping
  fprintf(file, "CW NN NW CN NS\n");  // Row 1
  fprintf(file, "TS TW TN TE TE\n");  // Row 2
  fprintf(file, "NE NN TW NW SE\n");  // Row 3
  fprintf(file, "NS TS TN CW SN\n");  // Row 4
  fprintf(file, "NE TW NS NE NS\n");  // Row 5
  fclose(file);

  // Charger le jeu à partir du fichier
  game g = game_load(test_filename);
  if (!g) {
    printf("Erreur lors du chargement du jeu.\n");
    remove(test_filename);  // Supprimer le fichier temporaire
    return EXIT_FAILURE;
  }

  // Vérifier les dimensions et le wrapping
  if (game_nb_rows(g) != 5 || game_nb_cols(g) != 5 || game_is_wrapping(g)) {
    printf("Erreur : Dimensions ou wrapping incorrectes.\n");
    game_delete(g);
    remove(test_filename);
    return EXIT_FAILURE;
  }

  // Vérifier les formes et orientations pour chaque position
  if (game_get_piece_shape(g, 0, 0) != CORNER ||
      game_get_piece_orientation(g, 0, 0) != WEST) {
    printf("Erreur : Pièce incorrecte à la position (0, 0).\n");
    game_delete(g);
    remove(test_filename);
    return EXIT_FAILURE;
  }
  if (game_get_piece_shape(g, 0, 1) != ENDPOINT ||
      game_get_piece_orientation(g, 0, 1) != NORTH) {
    printf("Erreur : Pièce incorrecte à la position (0, 1).\n");
    game_delete(g);
    remove(test_filename);
    return EXIT_FAILURE;
  }
  if (game_get_piece_shape(g, 0, 2) != ENDPOINT ||
      game_get_piece_orientation(g, 0, 2) != WEST) {
    printf("Erreur : Pièce incorrecte à la position (0, 2).\n");
    game_delete(g);
    remove(test_filename);
    return EXIT_FAILURE;
  }
  if (game_get_piece_shape(g, 0, 3) != CORNER ||
      game_get_piece_orientation(g, 0, 3) != NORTH) {
    printf("Erreur : Pièce incorrecte à la position (0, 3).\n");
    game_delete(g);
    remove(test_filename);
    return EXIT_FAILURE;
  }
  if (game_get_piece_shape(g, 0, 4) != ENDPOINT ||
      game_get_piece_orientation(g, 0, 4) != SOUTH) {
    printf("Erreur : Pièce incorrecte à la position (0, 4).\n");
    game_delete(g);
    remove(test_filename);
    return EXIT_FAILURE;
  }

  // Ajouter d'autres vérifications pour les autres lignes...

  // Libérer les ressources du jeu
  game_delete(g);

  // Supprimer le fichier de test
  remove(test_filename);

  return EXIT_SUCCESS;
}

// Fonction de test pour game_save
int test_game_save() {
  // Créer un jeu par défaut
  game g1 = game_default();
  if (!g1) {
    printf("Erreur : Impossible de créer le jeu par défaut.\n");
    return EXIT_FAILURE;
  }

  // Sauvegarder le jeu dans un fichier
  char* save_filename = "test_game_save.txt";

  // Charger le jeu depuis le fichier sauvegardé
  game g2 = game_load(save_filename);
  if (!g2) {
    printf("Erreur lors du chargement du fichier sauvegardé.\n");
    game_delete(g1);
    remove(save_filename);
    return EXIT_FAILURE;
  }

  // Comparer les deux jeux
  if (!game_equal(g1, g2, true)) {
    printf(
        "Erreur : Les jeux ne sont pas identiques après sauvegarde et "
        "chargement.\n");
    game_delete(g1);
    game_delete(g2);
    remove(save_filename);
    return EXIT_FAILURE;
  }

  // Libérer les ressources des jeux
  game_delete(g1);
  game_delete(g2);

  // Supprimer le fichier temporaire
  remove(save_filename);

  return EXIT_SUCCESS;
}

int main(int argc, char* argv[]) {
  if (argc != 2) {
    return EXIT_FAILURE;
  }

  if (strcmp(argv[1], "dummy") == 0) {
    return test_dummy();
  }
  int res;

  if (strcmp(argv[1], "test_game_load") == 0) {
    res = test_game_load();
  }
  if (strcmp(argv[1], "test_game_save") == 0) {
    res = test_game_save();
  }

  return res;
}
