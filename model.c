#include "model.h"
#include <SDL.h>
#include <SDL_image.h>  // required to load transparent texture from PNG
#include <SDL_ttf.h>    // required to use TTF fonts
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "game.h"
#include "game_aux.h"
#include "game_ext.h"
#include "game_tools.h"

#define FONT "res/arial.ttf"
#define FONTSIZE 36
#define BACKGROUND "res/background.png"
#define ENDP "res/endp.png"
#define BOMB "res/bomb.png"

/* **************************************************************** */

// Définition de la structure Env
struct Env_t {
    game g;                // État du jeu
    SDL_Texture *background; // Texture d'arrière-plan
    SDL_Texture *endp;      // Texture de Mario (ou autre image)
    int *cell_rotations;    // Tableau des rotations (en degrés) pour chaque cellule
};

typedef struct Env_t Env;

/* **************************************************************** */

// Fonction d'initialisation
Env *init(SDL_Window *win, SDL_Renderer *ren, int argc, char *argv[]) {
    Env *env = malloc(sizeof(struct Env_t));
    if (!env) return NULL;

    /* Initialiser l'état du jeu */
    env->g = (argc > 1) ? game_load(argv[1]) : game_default();
    if (!env->g) {
        fprintf(stderr, "Failed to load game.\n");
        free(env);
        return NULL;
    }

    /* Charger les textures */
    env->background = IMG_LoadTexture(ren, BACKGROUND);
    if (!env->background) {
        fprintf(stderr, "IMG_LoadTexture: %s\n", BACKGROUND);
        free(env);
        return NULL;
    }

    env->endp = IMG_LoadTexture(ren, ENDP);
    if (!env->endp) {
        fprintf(stderr, "IMG_LoadTexture: %s\n", ENDP);
        SDL_DestroyTexture(env->background);
        free(env);
        return NULL;
    }

    /* Initialiser les rotations des cellules */
    int grid_rows = game_nb_rows(env->g);    // Nombre de lignes
    int grid_cols = game_nb_cols(env->g);    // Nombre de colonnes
    env->cell_rotations = malloc(grid_rows * grid_cols * sizeof(int));
    for (int i = 0; i < grid_rows * grid_cols; i++) {
        env->cell_rotations[i] = 0;  // Initialiser toutes les rotations à 0
    }

    return env;
}

/* **************************************************************** */

// Fonction de rendu
void render(SDL_Window *win, SDL_Renderer *ren, Env *env) {
    int w, h;
    SDL_GetWindowSize(win, &w, &h);

    /* Dessiner l'arrière-plan */
    SDL_RenderCopy(ren, env->background, NULL, NULL); /* Étirer l'arrière-plan */

    /* Calculer la taille maximale d'une grille carrée */
    int grid_size = (w < h) ? w : h;  // Prendre la plus petite dimension
    int margin_x = (w - grid_size) / 2;  // Marge horizontale pour centrer
    int margin_y = (h - grid_size) / 2;  // Marge verticale pour centrer

    /* Définir les dimensions de la grille */
    int grid_rows = game_nb_rows(env->g);    // Nombre de lignes
    int grid_cols = game_nb_cols(env->g);    // Nombre de colonnes
    int cell_size = grid_size / grid_rows;  // Taille d'une cellule

    /* Dessiner une grille remplie avec des images de Mario */
    for (int i = 0; i < grid_rows; i++) {
        for (int j = 0; j < grid_cols; j++) {
            SDL_Rect cell = {
                .x = margin_x + j * cell_size,  // Position x de la cellule
                .y = margin_y + i * cell_size,  // Position y de la cellule
                .w = cell_size,                 // Largeur de la cellule
                .h = cell_size                  // Hauteur de la cellule
            };

            /* Dessiner le fond blanc de la cellule */
            SDL_SetRenderDrawColor(ren, 255, 255, 255, 255);  // Blanc
            SDL_RenderFillRect(ren, &cell);

            /* Dessiner le contour noir de la cellule */
            SDL_SetRenderDrawColor(ren, 0, 0, 0, 255);  // Noir
            SDL_RenderDrawRect(ren, &cell);

            /* Appliquer la rotation spécifique à la cellule */
            int index = i * grid_cols + j;  // Index linéaire dans le tableau
            int orientation = game_get_piece_orientation(env -> g,i,j);
            SDL_RenderCopyEx(ren, env->endp, NULL, &cell, orientation * 90, NULL, SDL_FLIP_NONE);
        }
    }

    /* Réinitialiser la couleur du renderer */
    SDL_SetRenderDrawColor(ren, 0, 0, 0, 255);
}

/* **************************************************************** */

// Fonction de traitement des événements
bool process(SDL_Window *win, SDL_Renderer *ren, Env *env, SDL_Event *e) {
    if (e->type == SDL_QUIT) {
        return true;
    } else if (e->type == SDL_MOUSEBUTTONDOWN) {
        SDL_Point mouse;
        SDL_GetMouseState(&mouse.x, &mouse.y);

        /* Récupérer les dimensions de la fenêtre et de la grille */
        int w, h;
        SDL_GetWindowSize(win, &w, &h);
        int grid_size = (w < h) ? w : h;  // Prendre la plus petite dimension
        int margin_x = (w - grid_size) / 2;  // Marge horizontale pour centrer
        int margin_y = (h - grid_size) / 2;  // Marge verticale pour centrer

        int grid_rows = game_nb_rows(env->g);    // Nombre de lignes
        int grid_cols = game_nb_cols(env->g);    // Nombre de colonnes
        int cell_size = grid_size / grid_rows;  // Taille d'une cellule

        /* Calculer les indices de la cellule cliquée */
        int col = (mouse.x - margin_x) / cell_size;  // Indice de colonne
        int row = (mouse.y - margin_y) / cell_size;  // Indice de ligne

        /* Vérifier si le clic est dans les limites de la grille */
        if (col >= 0 && col < grid_cols && row >= 0 && row < grid_rows) {
            game_play_move(env->g,row,col,1);
            game_print(env->g);

            /* Mettre à jour la rotation de la cellule cliquée */
            int index = row * grid_cols + col;  // Index linéaire dans le tableau
            env->cell_rotations[index] = (env->cell_rotations[index] + 90) % 360;
        }
    }

    return false;
}

/* **************************************************************** */

// Fonction de nettoyage
void clean(SDL_Window *win, SDL_Renderer *ren, Env *env) {
    if (env) {
        if (env->g) game_delete(env->g);
        if (env->background) SDL_DestroyTexture(env->background);
        if (env->endp) SDL_DestroyTexture(env->endp);
        if (env->cell_rotations) free(env->cell_rotations);  // Libérer le tableau des rotations
        free(env);
    }
}