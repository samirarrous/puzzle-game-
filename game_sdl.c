
#include "game_sdl.h"

#include <SDL.h>
#include <SDL_image.h>  // required to load transparent texture from PNG
#include <SDL_ttf.h>    // required to use TTF fonts
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "game.h"
#include "game_aux.h"
#include "game_ext.h"
#include "game_tools.h"
#define FONT "res/arial.ttf"
#define FONTSIZE 36
#define BACKGROUND "res/background.jpg"
#define ENDP "res/endp.png"
#define ENDPC "res/endpc.png"
#define SEG "res/seg.png"
#define END "res/end.png"
#define ENDC "res/endc.png"
#define T "res/t.png"
#define CORNER "res/corner.png"
#define CROSS "res/cross.png"
#define SEGC "res/segc.png"
#define TC "res/tc.png"
#define CORNERC "res/cornerc.png"
#define CROSSC "res/crossc.png"
#define HELP "res/help.png"
#define SOURCE "res/source.png"
/* **************************************************************** */

// Définition de la structure Env
struct Env_t {
  // État principal du jeu
  game g;
  SDL_Texture *background;  // Texture de l'arrière-plan
  SDL_Texture *source;      // Endpoint source d'énergie
  SDL_Texture *endp;        // Lampe Endpoint standard (pour effet 3D)
  SDL_Texture *endpc;       // Lampe Endpoint allumé   (pour effet 3D)
  SDL_Texture *end;         // Cable Endpoint standard
  SDL_Texture *endc;        // cABLE Endpoint allumée

  SDL_Texture *seg;     // Segment droit standard
  SDL_Texture *corner;  // Coin (angle) standard
  SDL_Texture *t;       // Forme en "T" standard
  SDL_Texture *cross;   // Croix  standard

  // Versions "allumées" des textures précédentes
  SDL_Texture *segc;     // Segment droit allumé
  SDL_Texture *cornerc;  // Coin  allumé
  SDL_Texture *tc;       // Forme en "T" allumée
  SDL_Texture *crossc;   // Croix allumée

  // Texture pour l'aide ou les instructions
  SDL_Texture *help;

  // Tableau booléen indiquant si une case est allumée
  bool **lighted_up;

  // Indicateur pour afficher ou non les instructions d'aide
  bool show_help_instructions;
};

typedef struct Env_t Env;

/* **************************************************************** */

// Fonction d'initialisation
Env *init(SDL_Window *win, SDL_Renderer *ren, int argc, char *argv[]) {
  Env *env = malloc(sizeof(struct Env_t));
  if (!env) return NULL;

  // Initialiser l'état du jeu

  env->g = (argc > 1) ? game_load(argv[1]) : game_default();
  if (!env->g) {
    fprintf(stderr, "Erreur : Impossible de charger l'état du jeu.\n");
    free(env);
    return NULL;
  }
  // Chargement des textures
  env->background = IMG_LoadTexture(ren, BACKGROUND);
  env->seg = IMG_LoadTexture(ren, SEG);
  env->source = IMG_LoadTexture(ren, SOURCE);
  env->end = IMG_LoadTexture(ren, END);
  env->endp = IMG_LoadTexture(ren, ENDP);
  env->endc = IMG_LoadTexture(ren, ENDC);
  env->endpc = IMG_LoadTexture(ren, ENDPC);
  env->t = IMG_LoadTexture(ren, T);
  env->corner = IMG_LoadTexture(ren, CORNER);
  env->cross = IMG_LoadTexture(ren, CROSS);
  env->segc = IMG_LoadTexture(ren, SEGC);
  env->tc = IMG_LoadTexture(ren, TC);
  env->cornerc = IMG_LoadTexture(ren, CORNERC);
  env->crossc = IMG_LoadTexture(ren, CROSSC);
  env->help = IMG_LoadTexture(ren, HELP);

  //  Initialisation de l'indicateur d'aide
  env->show_help_instructions = false;

  // Vérification que toutes les textures ont été chargées correctement
  if (!env->background || !env->seg || !env->source || !env->end ||
      !env->endp || !env->endc || !env->endpc || !env->t || !env->corner ||
      !env->cross || !env->segc || !env->tc || !env->cornerc || !env->crossc ||
      !env->help) {
    fprintf(stderr,
            "Erreur : Une ou plusieurs textures n'ont pas pu être chargées.\n");
    clean(win, ren, env);  // Nettoyage des ressources déjà allouées
    return NULL;
  }

  //  Initialisation du tableau lighted_up
  uint nb_rows = game_nb_rows(env->g);
  uint nb_cols = game_nb_cols(env->g);
  env->lighted_up = malloc(nb_rows * sizeof(bool *));
  if (!env->lighted_up) {
    fprintf(stderr,
            "Erreur : Échec de l'allocation mémoire pour lighted_up.\n");
    clean(win, ren, env);  // Nettoyage des ressources déjà allouées
    return NULL;
  }
  for (uint i = 0; i < nb_rows; i++) {
    env->lighted_up[i] = calloc(nb_cols, sizeof(bool));
    if (!env->lighted_up[i]) {
      fprintf(stderr,
              "Erreur : Échec de l'allocation mémoire pour la ligne %u de "
              "lighted_up.\n",
              i);

      // Libération des lignes déjà allouées
      for (uint j = 0; j < i; j++) {
        free(env->lighted_up[j]);
      }
      free(env->lighted_up);
      clean(win, ren, env);  // Nettoyage des ressources déjà allouées
      return NULL;
    }
  }

  // Retourner la structure Env initialisée
  return env;
}

/* **************************************************************** */
void update_connections(Env *env) {
  uint nb_rows = game_nb_rows(env->g);
  uint nb_cols = game_nb_cols(env->g);

  // Réinitialiser le tableau lighted_up
  bool first_endpoint_found = false;  // Indicateur pour le premier endpoint

  for (uint i = 0; i < nb_rows; i++) {
    for (uint j = 0; j < nb_cols; j++) {
      if (game_get_piece_shape(env->g, i, j) == ENDPOINT) {
        if (!first_endpoint_found) {
          // Marquer le premier endpoint comme connecté
          env->lighted_up[i][j] = true;
          first_endpoint_found = true;  // Mettre à jour l'indicateur
        } else {
          // Tous les autres endpoints sont non connectés
          env->lighted_up[i][j] = false;
        }
      } else {
        // Les cases qui ne sont pas des endpoints sont non connectées
        env->lighted_up[i][j] = false;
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
        if (!env->lighted_up[i][j]) {  // Ignorer les cases déjà connectées
          for (int d = 0; d < 4; d++) {
            if (game_get_ajacent_square(env->g, i, j, d, &ni, &nj)) {
              if (env->lighted_up[ni][nj] &&
                  game_check_edge(env->g, i, j, d) == MATCH) {
                env->lighted_up[i][j] = true;
                updated = true;
                break;  // Sortir de la boucle des directions
              }
            }
          }
        }
      }
    }
  } while (updated);  // Continuer jusqu'à ce qu'il n'y ait plus de mises à jour
}
// Fonction de rendu
void render(SDL_Window *win, SDL_Renderer *ren, Env *env) {
  int w, h;
  SDL_GetWindowSize(win, &w, &h);

  /* Dessiner l'arrière-plan */
  SDL_RenderCopy(ren, env->background, NULL, NULL);

  /* Définir la taille maximale de la grille (80% de la fenêtre) */
  float margin_ratio = 0.1;  // 10 % de marge de chaque côté
  int grid_size =
      (int)((w < h ? w : h) *
            (1.0 - 2 * margin_ratio));  // Taille maximale de la grille

  /* Définir les dimensions de la grille */
  int grid_rows = game_nb_rows(env->g);  // Nombre de lignes
  int grid_cols = game_nb_cols(env->g);  // Nombre de colonnes

  // Calculer la taille d'une cellule
  int cell_size = grid_size / (grid_rows > grid_cols ? grid_rows : grid_cols);

  // Calculer les dimensions réelles de la grille
  int grid_width = grid_cols * cell_size;
  int grid_height = grid_rows * cell_size;

  // Calculer les marges pour centrer la grille
  int margin_x = (w - grid_width) / 2;   // Marge horizontale
  int margin_y = (h - grid_height) / 2;  // Marge verticale

  SDL_Rect help_rect = {
      0, 0, w / 6, w / 15};  // Position et taille fixes pour l'icône d'aide
  SDL_RenderCopy(ren, env->help, NULL, &help_rect);

  /* Dessiner la grille */
  bool first_endpoint_drawn = false;  // Indicateur pour le premier endpoint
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

      // Vérifier si c'est un endpoint
      if (shape == 1) {
        if (env->lighted_up[i][j]) {
          if (!first_endpoint_drawn) {
            SDL_RenderCopyEx(ren, env->endc, NULL, &cell, orientation * 90,
                             NULL, SDL_FLIP_NONE);
            // Premier endpoint connecté : utiliser l'image "SOURCE"
            SDL_RenderCopy(ren, env->source, NULL, &cell);
            first_endpoint_drawn = true;  // Marquer comme dessiné
          } else {
            // Autres endpoints connectés : utiliser l'image "ENDPC"
            SDL_RenderCopyEx(ren, env->endc, NULL, &cell, orientation * 90,
                             NULL, SDL_FLIP_NONE);
            SDL_RenderCopy(ren, env->endpc, NULL, &cell);
          }
        } else {
          // Endpoints non connectés : utiliser l'image "ENDP"
          SDL_RenderCopyEx(ren, env->end, NULL, &cell, orientation * 90, NULL,
                           SDL_FLIP_NONE);
          SDL_RenderCopy(ren, env->endp, NULL, &cell);
        }
      } else {
        // Choisir la texture en fonction de l'état de connexion pour les autres
        // pièces
        SDL_Texture *texture = NULL;
        if (env->lighted_up[i][j]) {
          switch (shape) {
            case 2:
              texture = env->segc;
              break;  // SEG connecté
            case 4:
              texture = env->tc;
              break;  // T connecté
            case 5:
              texture = env->crossc;
              break;  // CROSS connecté
            case 3:
              texture = env->cornerc;
              break;  // CORNER connecté
          }
        } else {
          switch (shape) {
            case 2:
              texture = env->seg;
              break;  // SEG non connecté
            case 4:
              texture = env->t;
              break;  // T non connecté
            case 5:
              texture = env->cross;
              break;  // CROSS non connecté
            case 3:
              texture = env->corner;
              break;  // CORNER non connecté
          }
        }

        // Dessiner la texture avec la rotation appropriée
        SDL_RenderCopyEx(ren, texture, NULL, &cell, orientation * 90, NULL,
                         SDL_FLIP_NONE);
      }
    }
  }

  // Charger la police pour le texte "Wrapping" ou "No Wrapping"
  TTF_Font *font_wrapping = TTF_OpenFont(FONT, h / 20);  // Taille ajustable
  if (!font_wrapping) {
    fprintf(stderr, "Erreur lors du chargement de la police : %s\n",
            TTF_GetError());
    return;
  }

  // Définir la couleur du texte (blanc)
  SDL_Color text_color = {255, 255, 255, 255};

  // Créer une surface pour le texte en fonction de l'état de wrapping
  const char *text_to_display =
      game_is_wrapping(env->g) ? "Wrapping" : "No Wrapping";
  SDL_Surface *wrapping_surface =
      TTF_RenderText_Blended(font_wrapping, text_to_display, text_color);
  if (!wrapping_surface) {
    fprintf(stderr, "Erreur lors de la création de la surface : %s\n",
            TTF_GetError());
    TTF_CloseFont(font_wrapping);
    return;
  }

  // Créer une texture à partir de la surface
  SDL_Texture *wrapping_texture =
      SDL_CreateTextureFromSurface(ren, wrapping_surface);
  if (!wrapping_texture) {
    fprintf(stderr, "Erreur lors de la création de la texture : %s\n",
            SDL_GetError());
    SDL_FreeSurface(wrapping_surface);
    TTF_CloseFont(font_wrapping);
    return;
  }

  // Calculer la position pour centrer le texte en haut de l'écran
  SDL_Rect wrapping_rect = {
      .x = w / 2 - wrapping_surface->w / 2,  // Centré horizontalement
      .y = 10,  // Position en haut (avec un petit décalage)
      .w = wrapping_surface->w,
      .h = wrapping_surface->h};

  // Afficher le texte ("Wrapping" ou "No Wrapping")
  SDL_RenderCopy(ren, wrapping_texture, NULL, &wrapping_rect);

  // Libérer les ressources
  SDL_DestroyTexture(wrapping_texture);
  SDL_FreeSurface(wrapping_surface);
  TTF_CloseFont(font_wrapping);

  /* Réinitialiser la couleur du renderer */
  SDL_SetRenderDrawColor(ren, 0, 0, 0, 255);
  if (game_won(env->g)) {
    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(ren, 0, 0, 0, 200);
    SDL_Rect help_bg = {w / 6, h / 6, 2 * w / 3, 2 * w / 3};
    SDL_RenderFillRect(ren, &help_bg);
    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_NONE);

    // Afficher le titre et les instructions
    TTF_Font *font_title = TTF_OpenFont(FONT, h / 20);
    TTF_Font *font_text = TTF_OpenFont(FONT, h / 30);
    if (font_title && font_text) {
      SDL_Color text_color = {255, 255, 255, 255};  // Blanc

      // Titre
      SDL_Surface *title_surface =
          TTF_RenderText_Solid(font_title, "vous avez gagne !!", text_color);
      if (title_surface) {
        SDL_Texture *title_texture =
            SDL_CreateTextureFromSurface(ren, title_surface);
        if (title_texture) {
          SDL_Rect title_rect = {.x = w / 2 - title_surface->w / 2,
                                 .y = h / 4.5,
                                 .w = title_surface->w,
                                 .h = title_surface->h};
          SDL_RenderCopy(ren, title_texture, NULL, &title_rect);
          SDL_DestroyTexture(title_texture);
        }
        SDL_FreeSurface(title_surface);
      }

      // Instructions
      const char *instructions[] = {
          "  R: rejouer la partie", "  S: Sauvegarder la partie",
          "  F: Resoudre automatiquement", "  N: nouvelle partie aleatoire",
          "  ESC: Quitter le jeu"};
      int y_offset = h / 3 + cell_size;  // Position de départ après le titre
      for (int i = 0; i < sizeof(instructions) / sizeof(instructions[0]); i++) {
        SDL_Surface *text_surface =
            TTF_RenderText_Solid(font_text, instructions[i], text_color);
        if (text_surface) {
          SDL_Texture *text_texture =
              SDL_CreateTextureFromSurface(ren, text_surface);
          if (text_texture) {
            SDL_Rect text_rect = {.x = w / 6 + cell_size / 5,
                                  .y = y_offset,
                                  .w = text_surface->w,
                                  .h = text_surface->h};
            SDL_RenderCopy(ren, text_texture, NULL, &text_rect);
            SDL_DestroyTexture(text_texture);
          }
          y_offset += text_surface->h + 10;
          SDL_FreeSurface(text_surface);
        }
      }
      TTF_CloseFont(font_title);
      TTF_CloseFont(font_text);
    }
  }

  /* Afficher la fenêtre d'aide si nécessaire */
  if (env->show_help_instructions) {
    // Créer un fond semi-transparent
    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(ren, 0, 0, 0, 200);
    SDL_Rect help_bg = {w / 6, h / 6, 2 * w / 3, 2 * w / 3};
    SDL_RenderFillRect(ren, &help_bg);
    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_NONE);

    // Afficher le titre et les instructions
    TTF_Font *font_title = TTF_OpenFont(FONT, h / 20);
    TTF_Font *font_text = TTF_OpenFont(FONT, h / 40);
    if (font_title && font_text) {
      SDL_Color text_color = {255, 255, 255, 255};  // Blanc

      // Titre
      SDL_Surface *title_surface =
          TTF_RenderText_Solid(font_title, "Comment jouer", text_color);
      if (title_surface) {
        SDL_Texture *title_texture =
            SDL_CreateTextureFromSurface(ren, title_surface);
        if (title_texture) {
          SDL_Rect title_rect = {.x = w / 2 - title_surface->w / 2,
                                 .y = h / 4.5,
                                 .w = title_surface->w,
                                 .h = title_surface->h};
          SDL_RenderCopy(ren, title_texture, NULL, &title_rect);
          SDL_DestroyTexture(title_texture);
        }
        SDL_FreeSurface(title_surface);
      }

      // Instructions
      const char *instructions[] = {
          "- Cliquez sur une piece pour la faire pivoter",
          "- Connectez toutes les extremites du reseau",
          "- Touches clavier:",
          "  Z: Annuler le dernier mouvement",
          "  Y: Refaire le mouvement annule",
          "  R: Melanger l'orientation des pieces",
          "  S: Sauvegarder la partie",
          "  F: Resoudre automatiquement",
          "  N: generer un jeu aleatoire",
          "  ESC: Quitter le jeu",
          "",
          "Cliquez n'importe ou pour fermer cette fenetre"};
      int y_offset2 = h / 6 + h / 7;  // Position de départ après le titre
      for (int i = 0; i < sizeof(instructions) / sizeof(instructions[0]); i++) {
        SDL_Surface *text_surface =
            TTF_RenderText_Solid(font_text, instructions[i], text_color);
        if (text_surface) {
          SDL_Texture *text_texture =
              SDL_CreateTextureFromSurface(ren, text_surface);
          if (text_texture) {
            SDL_Rect text_rect = {.x = w / 6 + w / 15,
                                  .y = y_offset2,
                                  .w = text_surface->w,
                                  .h = text_surface->h};
            SDL_RenderCopy(ren, text_texture, NULL, &text_rect);
            SDL_DestroyTexture(text_texture);
          }
          y_offset2 += text_surface->h + 10;
          SDL_FreeSurface(text_surface);
        }
      }
      TTF_CloseFont(font_title);
      TTF_CloseFont(font_text);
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

    /* Récupérer les dimensions de la fenêtre */
    int w, h;
    SDL_GetWindowSize(win, &w, &h);

    /* Définir la zone de l'icône d'aide */

    /* Calculer les marges dynamiques (10 % de chaque côté) */
    float margin_ratio = 0.1;  // 10 % de marge de chaque côté
    int grid_size =
        (int)((w < h ? w : h) *
              (1.0 - 2 * margin_ratio));  // Taille maximale de la grille

    /* Définir les dimensions de la grille */
    int grid_rows = game_nb_rows(env->g);  // Nombre de lignes
    int grid_cols = game_nb_cols(env->g);  // Nombre de colonnes

    // Calculer la taille d'une cellule
    int cell_size = grid_size / (grid_rows > grid_cols ? grid_rows : grid_cols);

    // Calculer les dimensions réelles de la grille
    int grid_width = grid_cols * cell_size;
    int grid_height = grid_rows * cell_size;

    // Calculer les marges pour centrer la grille
    int margin_x = (w - grid_width) / 2;   // Marge horizontale
    int margin_y = (h - grid_height) / 2;  // Marge verticale
    SDL_Rect help_rect = {
        0, 0, w / 6, w / 15};  // Position et taille fixes pour l'icône d'aide

    /* Vérifier si l'utilisateur a cliqué sur l'icône d'aide */
    if (mouse.x >= help_rect.x && mouse.x < help_rect.x + help_rect.w &&
        mouse.y >= help_rect.y && mouse.y < help_rect.y + help_rect.h) {
      env->show_help_instructions = !env->show_help_instructions;
      return false;
    }

    /* Si les instructions d'aide sont affichées, les fermer sur n'importe quel
     * autre clic */
    if (env->show_help_instructions) {
      env->show_help_instructions = false;
      return false;
    }
    /* Vérifier si le clic est dans la zone de la grille */
    if (mouse.x >= margin_x && mouse.x < margin_x + grid_cols * cell_size &&
        mouse.y >= margin_y && mouse.y < margin_y + grid_rows * cell_size) {
      /* Calculer les indices de la cellule cliquée */
      int col = (mouse.x - margin_x) / cell_size;  // Indice de colonne
      int row = (mouse.y - margin_y) / cell_size;  // Indice de ligne

      /* Vérifier si les indices sont valides */
      if (col >= 0 && col < grid_cols && row >= 0 && row < grid_rows) {
        game_play_move(env->g, row, col, 1);

        // Mettre à jour l'état de victoire immédiatement
        game_print(env->g);
      }
    }
  } else if (e->type == SDL_KEYDOWN) {
    switch (e->key.keysym.sym) {
      case SDLK_z:
        game_undo(env->g);
        // Mettre à jour l'état de victoire
        break;
      case SDLK_r:
        game_shuffle_orientation(env->g);
        // Réinitialiser l'état de victoire
        break;
      case SDLK_y:
        game_redo(env->g);
        // Mettre à jour l'état de victoire
        break;
      case SDLK_s:
        game_save(env->g, "saved.txt");
        printf("Jeu sauvegardé dans saved.txt\n");
        break;
      case SDLK_f:
        game_solve(env->g);
        // Mettre à jour l'état de victoire
        break;
      case SDLK_n:
        // Libération des ressources existantes
        if (env->lighted_up) {
          uint nb_rows = game_nb_rows(env->g);
          for (uint i = 0; i < nb_rows; i++) {
            if (env->lighted_up[i]) {
              free(env->lighted_up[i]);
            }
          }
          free(env->lighted_up);
        }

        // Suppression de l'ancien jeu
        if (env->g) {
          game_delete(env->g);
        }

        // Création d'un nouveau jeu
        env->g = game_random((rand() % 6) + 3, (rand() % 6) + 3, rand() % 2,
                             rand() % 3, rand() % 3);

        // Réinitialisation du tableau lighted_up
        uint nb_rows = game_nb_rows(env->g);
        uint nb_cols = game_nb_cols(env->g);
        env->lighted_up = malloc(nb_rows * sizeof(bool *));
        if (!env->lighted_up) {
          fprintf(stderr, "Erreur lors de l'allocation de lighted_up.\n");
          clean(win, ren, env);
          return true;
        }
        for (uint i = 0; i < nb_rows; i++) {
          env->lighted_up[i] = calloc(nb_cols, sizeof(bool));
          if (!env->lighted_up[i]) {
            fprintf(stderr, "Erreur lors de l'allocation de lighted_up[%d].\n",
                    i);
            clean(win, ren, env);
            return true;
          }
        }
        // Mélange des orientations
        game_shuffle_orientation(env->g);

        break;
      case SDLK_ESCAPE:
        return true;
        break;
      default:
        break;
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
  if (env->seg) SDL_DestroyTexture(env->seg);
  if (env->seg) SDL_DestroyTexture(env->source);
  if (env->end) SDL_DestroyTexture(env->end);
  if (env->endp) SDL_DestroyTexture(env->endp);
  if (env->endc) SDL_DestroyTexture(env->endc);
  if (env->endpc) SDL_DestroyTexture(env->endpc);
  if (env->t) SDL_DestroyTexture(env->t);
  if (env->corner) SDL_DestroyTexture(env->corner);
  if (env->cross) SDL_DestroyTexture(env->cross);
  if (env->segc) SDL_DestroyTexture(env->segc);
  if (env->tc) SDL_DestroyTexture(env->tc);
  if (env->cornerc) SDL_DestroyTexture(env->cornerc);
  if (env->crossc) SDL_DestroyTexture(env->crossc);
  if (env->help) SDL_DestroyTexture(env->help);

  /* Libérer le tableau lighted_up */
  if (env->lighted_up) {
    uint nb_rows = game_nb_rows(env->g);
    for (uint i = 0; i < nb_rows; i++) {
      if (env->lighted_up[i]) {
        free(env->lighted_up[i]);
      }
    }
    free(env->lighted_up);
  }

  /* Libérer l'état du jeu */
  if (env->g) game_delete(env->g);

  /* Libérer la structure Env elle-même */
  free(env);
}

/* **************************************************************** */
