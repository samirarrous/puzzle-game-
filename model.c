// SDL2 Demo by aurelien.esnard@u-bordeaux.fr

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

struct Env_t {

  game g;                // Game state
  SDL_Texture *background; // Background texture
  SDL_Texture* endp;
  /* PUT YOUR VARIABLES HERE */

};

/* **************************************************************** */

Env *init(SDL_Window *win, SDL_Renderer *ren, int argc, char *argv[]) {
  Env *env = malloc(sizeof(struct Env_t));

  /* PUT YOUR CODE HERE TO INIT TEXTURES, ... */
  env->g = (argc > 1) ? game_load(argv[1]) : game_default();
    if (!env->g) {
        fprintf(stderr, "Failed to load game.\n");
        free(env);
        return NULL;
    }
    env->background = IMG_LoadTexture(ren, BACKGROUND);
    if (!env->background) ERROR("IMG_LoadTexture: %s\n", BACKGROUND);
  
    /* init mario texture from PNG image */
    env->endp = IMG_LoadTexture(ren, ENDP);
    if (!env->endp) ERROR("IMG_LoadTexture: %s\n", ENDP);
    int w, h;
  

  return env;
}

/* **************************************************************** */

void render(SDL_Window *win, SDL_Renderer *ren, Env *env) { /* PUT YOUR CODE HERE TO RENDER TEXTURES, ... */
  int w, h;
  SDL_GetWindowSize(win, &w, &h);

  /* Dessiner l'arrière-plan */
  SDL_RenderCopy(ren, env->background, NULL, NULL); /* Étirer l'arrière-plan */

  /* Dessiner le texte */
  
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

      /* Dessiner l'image de Mario dans la cellule */
      SDL_RenderCopy(ren, env->endp, NULL, &cell);
      
    SDL_RenderCopyEx(ren, env->endp, NULL, &cell, 90, NULL, SDL_FLIP_NONE);
    }
  }


  /* Réinitialiser la couleur du renderer */
  SDL_SetRenderDrawColor(ren, 0, 0, 0, 255);  
}

/* **************************************************************** */

bool process(SDL_Window *win, SDL_Renderer *ren, Env *env, SDL_Event *e) {
  if (e->type == SDL_QUIT) {
    return true;
  }

  /* PUT YOUR CODE HERE TO PROCESS EVENTS */

  return false;
}

/* **************************************************************** */

void clean(SDL_Window *win, SDL_Renderer *ren, Env *env) {
  /* PUT YOUR CODE HERE TO CLEAN MEMORY */
  SDL_DestroyTexture(env->background);
  SDL_DestroyTexture(env->endp);
  
  game_delete(env->g);
  free(env);
}

/* **************************************************************** */