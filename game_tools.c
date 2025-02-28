#include "game_tools.h"

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game.h"
#include "game_aux.h"
#include "game_ext.h"
#include "game_struct.h"

#define OPPOSITE_DIR(d) ((d + 2) % NB_DIRS)

/**
 * @brief Vérifie si une configuration donnée est valide.
 */
static bool _is_valid_placement(game g, uint i, uint j) {
    if (i > 0 && game_check_edge(g, i, j, NORTH) == MISMATCH) return false;
    if (j > 0 && game_check_edge(g, i, j, WEST) == MISMATCH) return false;
    return true;
}

/**
 * @brief Fonction récursive optimisée pour trouver une solution ou compter les solutions.
 */
static bool _solve_recursive(game g, uint i, uint j, uint *count, bool *found) {
    uint nb_rows = game_nb_rows(g);
    uint nb_cols = game_nb_cols(g);

    // Vérification de fin de parcours
    if (i >= nb_rows) {
        if (game_won(g)) {
            if (count) (*count)++;  // Compte le nombre de solutions trouvées
            if (found) *found = true;  // Marque qu'une solution a été trouvée
            return true;
        }
        return false;
    }

    // Calcul de la prochaine case à explorer
    uint next_i = i, next_j = j + 1;
    if (next_j >= nb_cols) {
        next_i++;
        next_j = 0;
    }

    shape s = game_get_piece_shape(g, i, j);

    // Si la case est vide, on passe à la suivante
    if (s == EMPTY) {
        return _solve_recursive(g, next_i, next_j, count, found);
    }

    // Déterminer le nombre maximal d'orientations valides
    int max_dirs = NB_DIRS;
    if (s == SEGMENT) max_dirs = 2;  // SEGMENT symétrique tous les 180°
    if (s == CROSS) max_dirs = 1;    // CROSS ne change pas sous rotation

    for (direction d = 0; d < max_dirs; d++) {
        game_set_piece_orientation(g, i, j, d);
        
        // Vérification de placement avant de poursuivre
        if (_is_valid_placement(g, i, j)) {
            if (_solve_recursive(g, next_i, next_j, count, found)) {
                return true;
            }
        }
    }
    return false;
}

/**
 * @brief Compte le nombre total de solutions valides d'un jeu.
 */
uint game_nb_solutions(cgame g) {
    if (!g) return 0;
    game copy = game_copy(g);
    if (!copy) return 0;

    uint count = 0;
    _solve_recursive(copy, 0, 0, &count, NULL);

    game_delete(copy);
    return count;
}

/**
 * @brief Résout le jeu en trouvant la première solution valide.
 */
bool game_solve(game g) {
    if (!g) return false;
    bool found = false;
    _solve_recursive(g, 0, 0, NULL, &found);
    return found;
}

/**
 * @brief Charge un jeu à partir d'un fichier.
 */
game game_load(char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Error: Unable to open file %s for reading.\n", filename);
        return NULL;
    }

    uint nb_rows, nb_cols;
    int wrapping_int;
    if (fscanf(file, "%u %u %d", &nb_rows, &nb_cols, &wrapping_int) != 3) {
        fclose(file);
        return NULL;
    }

    game g = game_new_empty_ext(nb_rows, nb_cols, wrapping_int);
    if (!g) {
        fclose(file);
        return NULL;
    }

    for (uint i = 0; i < nb_rows; i++) {
        for (uint j = 0; j < nb_cols; j++) {
            char shape_char, dir_char;
            if (fscanf(file, " %c%c", &shape_char, &dir_char) != 2) {
                game_delete(g);
                fclose(file);
                return NULL;
            }
            shape s = char_to_shape(shape_char);
            direction d = char_to_direction(dir_char);
            game_set_piece_shape(g, i, j, s);
            game_set_piece_orientation(g, i, j, d);
        }
    }

    fclose(file);
    return g;
}

/**
 * @brief Sauvegarde un jeu dans un fichier.
 */
void game_save(cgame g, char *filename) {
    FILE *file = fopen(filename, "w");
    if (!file) {
        fprintf(stderr, "Error: Unable to create file %s.\n", filename);
        exit(EXIT_FAILURE);
    }

    fprintf(file, "%u %u %u\n", game_nb_rows(g), game_nb_cols(g), game_is_wrapping(g));

    for (uint i = 0; i < game_nb_rows(g); i++) {
        for (uint j = 0; j < game_nb_cols(g); j++) {
            shape s = game_get_piece_shape(g, i, j);
            direction d = game_get_piece_orientation(g, i, j);
            fprintf(file, "%c%c", shape_to_char(s), direction_to_char(d));
            if (j < game_nb_cols(g) - 1) fprintf(file, " ");
        }
        fprintf(file, "\n");
    }

    fclose(file);
}
