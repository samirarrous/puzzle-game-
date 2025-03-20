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
#define SEG "res/seg.png"
#define END "res/end.png"
#define T "res/t.png"
#define CORNER "res/corner.png"
#define CROSS "res/cross.png"
#define SEGC "res/segc.png"

#define TC "res/tc.png"
#define CORNERC "res/cornerc.png"
#define CROSSC "res/crossc.png"
/* **************************************************************** */

// Définition de la structure Env
struct Env_t {
    game g;                // État du jeu
    bool won;              // Indique si le jeu est gagné
    SDL_Texture *background; // Texture d'arrière-plan
    SDL_Texture *endp;
    SDL_Texture *end;
    SDL_Texture *t;
    SDL_Texture *seg;
    SDL_Texture *corner;
    SDL_Texture *cross;
    SDL_Texture *segc;      // Nouvelle texture pour SEG connecté
          // Nouvelle texture pour END connecté
    SDL_Texture *tc;        // Nouvelle texture pour T connecté
    SDL_Texture *cornerc;   // Nouvelle texture pour CORNER connecté
    SDL_Texture *crossc;    // Nouvelle texture pour CROSS connecté
    bool **connected;      // Tableau pour indiquer si une case est connectée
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
    env->won = false;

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
    env->end = IMG_LoadTexture(ren, END);
    env->t = IMG_LoadTexture(ren, T);
    env->corner = IMG_LoadTexture(ren, CORNER);
    env->cross = IMG_LoadTexture(ren, CROSS);

    // Charger les nouvelles textures pour les pièces connectées
    env->segc = IMG_LoadTexture(ren, SEGC);
    
    env->tc = IMG_LoadTexture(ren, TC);
    env->cornerc = IMG_LoadTexture(ren, CORNERC);
    env->crossc = IMG_LoadTexture(ren, CROSSC);

    // Vérifier si les nouvelles textures ont été chargées correctement
    if (!env->segc || !env->tc || !env->cornerc || !env->crossc) {
        fprintf(stderr, "Erreur lors du chargement des textures connectées.\n");
        clean(win, ren, env); // Nettoyer les ressources déjà allouées
        return NULL;
    }

    // Initialiser le tableau connected
    uint nb_rows = game_nb_rows(env->g);
    uint nb_cols = game_nb_cols(env->g);
    env->connected = malloc(nb_rows * sizeof(bool *));
    for (uint i = 0; i < nb_rows; i++) {
        env->connected[i] = calloc(nb_cols, sizeof(bool));
    }

    return env;
}
/* **************************************************************** */
void update_connections(Env *env) {
    uint nb_rows = game_nb_rows(env->g);
    uint nb_cols = game_nb_cols(env->g);

    // Réinitialiser le tableau connected
    for (uint i = 0; i < nb_rows; i++) {
        for (uint j = 0; j < nb_cols; j++) {
            if (game_get_piece_shape(env->g, i, j) != ENDPOINT) {
                env->connected[i][j] = false;
            } else {
                env->connected[i][j] = true; // Les endpoints sont toujours connectés
            }
        }
    }

    bool updated;
    uint ni, nj;

    do {
        updated = false;

        // Vérifier les connexions entre les cases
        for (uint i = 0; i < nb_rows; i++) {
            for (uint j = 0; j < nb_cols; j++) {
                if (!env->connected[i][j]) { // Ignorer les cases déjà connectées
                    for (int d = 0; d < 4; d++) {
                        if (game_get_ajacent_square(env->g, i, j, d, &ni, &nj)) {
                            if (env->connected[ni][nj] &&
                                game_check_edge(env->g, i, j, d) == MATCH) {
                                env->connected[i][j] = true;
                                updated = true;
                                break; // Sortir de la boucle des directions
                            }
                        }
                    }
                }
            }
        }
    } while (updated); // Continuer jusqu'à ce qu'il n'y ait plus de mises à jour
}
// Fonction de rendu
void render(SDL_Window *win, SDL_Renderer *ren, Env *env) {
    int w, h;
    SDL_GetWindowSize(win, &w, &h);

    /* Dessiner l'arrière-plan */
    SDL_RenderCopy(ren, env->background, NULL, NULL);

    /* Calculer la taille maximale d'une grille carrée */
    int grid_size = (w < h) ? w - 100 : h - 100;  // Prendre la plus petite dimension
    int margin_x = (w - grid_size) / 2;  // Marge horizontale pour centrer
    int margin_y = (h - grid_size) / 2;  // Marge verticale pour centrer

    /* Définir les dimensions de la grille */
    int grid_rows = game_nb_rows(env->g);    // Nombre de lignes
    int grid_cols = game_nb_cols(env->g);    // Nombre de colonnes
    int cell_size = grid_size / grid_rows;  // Taille d'une cellule

    /* Dessiner la grille */
    for (int i = 0; i < grid_rows; i++) {
        for (int j = 0; j < grid_cols; j++) {
            SDL_Rect cell = {
                .x = margin_x + j * cell_size,  // Position x de la cellule
                .y = margin_y + i * cell_size,  // Position y de la cellule
                .w = cell_size,                 // Largeur de la cellule
                .h = cell_size                  // Hauteur de la cellule
            };


            /* Appliquer la rotation spécifique à la cellule */
            int orientation = game_get_piece_orientation(env->g, i, j);
            int shape = game_get_piece_shape(env->g, i, j);
            update_connections(env);
            // Choisir la texture en fonction de l'état de connexion
            SDL_Texture *texture = NULL;
            if (env->connected[i][j]) {
                switch (shape) {
                    case 1: texture = env->end; break;  // END connecté
                    case 2: texture = env->segc; break;  // SEG connecté
                    case 4: texture = env->tc; break;    // T connecté
                    case 5: texture = env->crossc; break; // CROSS connecté
                    case 3: texture = env->cornerc; break; // CORNER connecté
                    
                }
            } else {
                switch (shape) {
                    case 1: texture = env->end; break;   // END non connecté
                    case 2: texture = env->seg; break;   // SEG non connecté
                    case 4: texture = env->t; break;     // T non connecté
                    case 5: texture = env->cross; break; // CROSS non connecté
                    case 3: texture = env->corner; break; // CORNER non connecté
                    
                }
            }

            // Dessiner la texture avec la rotation appropriée
            SDL_RenderCopyEx(ren, texture, NULL, &cell, orientation * 90, NULL, SDL_FLIP_NONE);
        }
    }

    /* Réinitialiser la couleur du renderer */
    SDL_SetRenderDrawColor(ren, 0, 0, 0, 255);

    /* Si le jeu est gagné, afficher le message de félicitations */
    if (env->won) {
        SDL_Color text_color = {255, 255, 255, 255};  // Blanc
        TTF_Font *font = TTF_OpenFont(FONT, FONTSIZE);
        if (font) {
            SDL_Surface *text_surface = TTF_RenderText_Solid(font, "Felicitations ! Vous avez gagne!", text_color);
            SDL_Texture *text_texture = SDL_CreateTextureFromSurface(ren, text_surface);
            SDL_Rect text_rect = {
                .x = w / 2 - text_surface->w / 2,
                .y = h / 2 - text_surface->h / 2,
                .w = text_surface->w,
                .h = text_surface->h
            };
            SDL_RenderCopy(ren, text_texture, NULL, &text_rect);
            SDL_FreeSurface(text_surface);
            SDL_DestroyTexture(text_texture);
            TTF_CloseFont(font);
        }
    }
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
        int grid_size = (w < h) ? w - 100 : h - 100;  // Prendre la plus petite dimension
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
            env->won = false;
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
            game_save(env->g, "saved.txt");
            
            break;
            case SDLK_f:
            game_solve(env->g);
            
            break;
            case SDLK_ESCAPE:
            return true;
            break;
            
        }

    }
    if (!env->won && game_won(env->g)) {
        env->won = true;
        printf("Félicitations ! Vous avez gagné !\n");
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

    // Libérer les nouvelles textures
    if (env->segc) SDL_DestroyTexture(env->segc);
   
    if (env->tc) SDL_DestroyTexture(env->tc);
    if (env->cornerc) SDL_DestroyTexture(env->cornerc);
    if (env->crossc) SDL_DestroyTexture(env->crossc);

    /* Libérer le tableau connected */
    uint nb_rows = game_nb_rows(env->g);
    for (uint i = 0; i < nb_rows; i++) {
        free(env->connected[i]);
    }
    free(env->connected);

    /* Libérer l'état du jeu */
    if (env->g) game_delete(env->g);

    /* Libérer la structure Env elle-même */
    free(env);
}
