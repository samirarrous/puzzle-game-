#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <assert.h>
#include <string.h>
#include "game.h"


int test_dummy() { return EXIT_SUCCESS; }

int test_game_load() {
    

    game g = game_load("test_game.txt");
    if (!g) {
        printf("Erreur : impossible de charger le jeu\n");
        return 1; 
    }

    // Vérifie que les dimensions correspondent aux attentes
    if (game_nb_rows(g) != 5 || game_nb_cols(g) != 5) {
        game_delete(g);
        printf("Erreur : dimensions incorrectes \n");
        return 1; 
    }
    printf("Dimensions correctes \n");

    // Vérifie que le mode wrapping est bien chargé
    if (game_is_wrapping(g) != true) {
        game_delete(g);
        printf("Erreur : mode wrapping incorrect\n");
        return 1; 
    }
    printf("Mode wrapping correct\n");

    game_delete(g);
    return 0; 
}



int test_game_save() {
  

    game g = game_new_empty_ext(5, 5, true);
    if (!g) {
        printf("Erreur : échec de la création du jeu\n");
        return 1;
    }
    
    game_save(g, "output.txt");
    printf("Jeu sauvegardé dans output.txt\n");

    // Vérifie que le fichier a bien été créé
    FILE* f = fopen("output.txt", "r");
    if (!f) {
        game_delete(g);
        printf("Erreur : impossible d'ouvrir le fichier output.txt\n");
        return 1; 
    }
    // Vérifie que le contenu du fichier est correct
    char f_lines[256];
    if (fgets(f_lines, sizeof(f_lines), f) == NULL) {
        fclose(f);
        game_delete(g);
        printf("Erreur : échec de la lecture du fichier\n");
        return 1; 
    }

    // vérification des premières informations.
    if (strncmp(f_lines, "5 5 1", 5) != 0) { 
        fclose(f);
        game_delete(g);
        printf("Erreur : contenu du fichier incorrect (premiers chars)\n");
        return 1;
    }
    printf("Contenu du fichier correct\n");

    fclose(f);
    game_delete(g);
    return 0; 
}




int test_game_random() {
  

    uint nb_rows = 5, nb_cols = 5;
    bool wrapping = false;
    uint nb_empty = 5, nb_extra = 3;

    // Test des dimensions du jeu
    if (game_nb_rows(g) != nb_rows || game_nb_cols(g) != nb_cols) {
        game_delete(g);
        printf("Erreur : dimensions incorrectes\n");
        return 1;
    }
    printf("Dimensions correctes (%d x %d)\n", nb_rows, nb_cols);

    // Cas de dimensions correctes, et paramètres valides
    g = game_random(nb_rows, nb_cols, wrapping, nb_empty, nb_extra);
    if (!g) {
        printf("Erreur : la génération du jeu a échoué malgré des paramètres valides\n");
        return 1;
    }

    // Cas où il y a trop de pièces vides
    g = game_random(nb_rows, nb_cols, wrapping,26, nb_extra); 
    if (g) {
        printf("Erreur : nombre excessif de pièces vides\n");
        return 1; 
    }

    // Cas où la grille est trop petite (1x1)
    game g = game_random(1, 1, wrapping, nb_empty, nb_extra);
    if (g) {
        printf("Erreur : une grille 1x1 ne devrait pas être valide\n");
        return 1; 
    }
    
    // Test de la detection du mode wrapping
    if (game_is_wrapping(g) != wrapping) {
        game_delete(g);
        printf("Erreur : mode wrapping incorrect\n");
        return 1;
    }
    printf("Mode wrapping correct \n");

    game_delete(g);
    return 0;
}



int main(int argc, char *argv[]) {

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
    if (strcmp(argv[1], "test_game_random") == 0) {
        res = test_game_random() ;
    } 
    return res;
}
