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
#define SEG "res/seg.jpg"
#define END "res/end.jpg"
#define T "res/t.png"
#define CORNER "res/corner.jpg"
#define CROSS "res/cross.jpg"
/* **************************************************************** */

// Définition de la structure Env
struct Env_t {
    game g;                // État du jeu
    SDL_Texture *background; // Texture d'arrière-plan
    SDL_Texture *endp;
    SDL_Texture *end;
    SDL_Texture *t;
    SDL_Texture *seg;
    SDL_Texture *corner;
    SDL_Texture *cross;
          // Texture de Mario (ou autre image)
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

    env->seg = IMG_LoadTexture(ren, SEG);
    if (!env->seg) {
        fprintf(stderr, "IMG_LoadTexture: %s\n", SEG);
        SDL_DestroyTexture(env->background);
        SDL_DestroyTexture(env->endp);
        free(env);
        return NULL;
    }

    env->end = IMG_LoadTexture(ren, END);
    if (!env->end) {
        fprintf(stderr, "IMG_LoadTexture: %s\n", END);
        SDL_DestroyTexture(env->background);
        SDL_DestroyTexture(env->endp);
        SDL_DestroyTexture(env->seg);
        free(env);
        return NULL;
    }

    env->t = IMG_LoadTexture(ren, T);
    if (!env->t) {
        fprintf(stderr, "IMG_LoadTexture: %s\n", T);
        SDL_DestroyTexture(env->background);
        SDL_DestroyTexture(env->endp);
        SDL_DestroyTexture(env->seg);
        SDL_DestroyTexture(env->end);
        free(env);
        return NULL;
    }

    env->corner = IMG_LoadTexture(ren, CORNER);
    if (!env->corner) {
        fprintf(stderr, "IMG_LoadTexture: %s\n", CORNER);
        SDL_DestroyTexture(env->background);
        SDL_DestroyTexture(env->endp);
        SDL_DestroyTexture(env->seg);
        SDL_DestroyTexture(env->end);
        SDL_DestroyTexture(env->t);
        free(env);
        return NULL;
    }

    env->cross = IMG_LoadTexture(ren, CROSS);
    if (!env->cross) {
        fprintf(stderr, "IMG_LoadTexture: %s\n", CROSS);
        SDL_DestroyTexture(env->background);
        SDL_DestroyTexture(env->endp);
        SDL_DestroyTexture(env->seg);
        SDL_DestroyTexture(env->end);
        SDL_DestroyTexture(env->t);
        SDL_DestroyTexture(env->corner);
        free(env);
        return NULL;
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
            
            int orientation = game_get_piece_orientation(env -> g,i,j);
            int shape = game_get_piece_shape(env->g,i,j);
            switch (shape)
            {   
                case 1:
                SDL_RenderCopyEx(ren, env->end, NULL, &cell, orientation * 90, NULL, SDL_FLIP_NONE);
                break;
                case 2:
                SDL_RenderCopyEx(ren, env->seg, NULL, &cell, orientation * 90, NULL, SDL_FLIP_NONE);
                break;
                case 4:
                SDL_RenderCopyEx(ren, env->t, NULL, &cell, orientation * 90, NULL, SDL_FLIP_NONE);
                break;
                case 5:
                SDL_RenderCopyEx(ren, env->cross, NULL, &cell, orientation * 90, NULL, SDL_FLIP_NONE);
                break;
                case 3:
                SDL_RenderCopyEx(ren, env->corner, NULL, &cell, orientation * 90, NULL, SDL_FLIP_NONE);
                break;
            default:
            SDL_RenderCopyEx(ren, env->endp, NULL, &cell, orientation * 90, NULL, SDL_FLIP_NONE);
                break;
            }
           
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

      
        }
    
    } else if (e->type == SDL_KEYDOWN) {
        switch (e->key.keysym.sym) {
            case SDLK_z:
            game_undo(env->g);
            break;
            case SDLK_r:
            game_shuffle_orientation(env->g);
            break;
            case SDLK_y:
            game_redo(env->g);
            break;  
            case SDLK_s:
            char filename[256];
            if (scanf("%255s", filename) != 1) {  // Ensure a string is read
            printf("Erreur lors de la saisie du nom de fichier.\n");
            
            break;
            case SDLK_ESCAPE:
            return true;
            break;
            
        }

    }

    
}
return false;
}

/* **************************************************************** */

// Fonction de nettoyage
void clean(SDL_Window *win, SDL_Renderer *ren, Env *env) {
    if (!env) return;

    /* Libérer les textures */
    if (env->background) SDL_DestroyTexture(env->background);
    if (env->endp) SDL_DestroyTexture(env->endp);
    if (env->seg) SDL_DestroyTexture(env->seg);
    if (env->end) SDL_DestroyTexture(env->end);
    if (env->t) SDL_DestroyTexture(env->t);
    if (env->corner) SDL_DestroyTexture(env->corner);
    if (env->cross) SDL_DestroyTexture(env->cross);


    /* Libérer l'état du jeu */
    if (env->g) game_delete(env->g);

    /* Libérer la structure Env elle-même */
    free(env);
}