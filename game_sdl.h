// SDL2 Model by aurelien.esnard@u-bordeaux.fr

#ifndef MODEL_H
#define MODEL_H

#include <SDL.h>
#include <stdbool.h>
#include <stdio.h>

typedef struct Env_t Env; // Structure contenant l'état de l'application

/* **************************************************************** */

// Macros pour l'affichage des messages, adaptées selon la plateforme
#ifdef __ANDROID__
#define PRINT(STR, ...)          \
  do {                           \
    SDL_Log(STR, ##__VA_ARGS__); \
  } while (0)
#define ERROR(STR, ...)          \
  do {                           \
    SDL_Log(STR, ##__VA_ARGS__); \
    exit(EXIT_FAILURE);          \
  } while (0)
#else
#define PRINT(STR, ...)         \
  do {                          \
    printf(STR, ##__VA_ARGS__); \
  } while (0)
#define ERROR(STR, ...)                  \
  do {                                   \
    fprintf(stderr, STR, ##__VA_ARGS__); \
    exit(EXIT_FAILURE);                  \
  } while (0)
#endif

/* **************************************************************** */

// Définition des constantes pour l'application
#define APP_NAME "SDL2 Demo"   // Nom de l'application
#define SCREEN_WIDTH 600       // Largeur de la fenêtre
#define SCREEN_HEIGHT 600      // Hauteur de la fenêtre
#define DELAY 100              // Délai entre les rafraîchissements en ms

/* **************************************************************** */

/**
 * @brief Initialise l'environnement de l'application.
 * 
 * @param win Pointeur sur la fenêtre SDL
 * @param ren Pointeur sur le renderer SDL
 * @param argc Nombre d'arguments de la ligne de commande
 * @param argv Tableau des arguments de la ligne de commande
 * @return Pointeur vers la structure Env initialisée
 */
Env* init(SDL_Window* win, SDL_Renderer* ren, int argc, char* argv[]);

/**
 * @brief Effectue le rendu de la scène.
 * 
 * @param win Pointeur sur la fenêtre SDL
 * @param ren Pointeur sur le renderer SDL
 * @param env Pointeur vers la structure contenant l'état de l'application
 */
void render(SDL_Window* win, SDL_Renderer* ren, Env* env);

/**
 * @brief Nettoie et libère les ressources allouées.
 * 
 * @param win Pointeur sur la fenêtre SDL
 * @param ren Pointeur sur le renderer SDL
 * @param env Pointeur vers la structure contenant l'état de l'application
 */
void clean(SDL_Window* win, SDL_Renderer* ren, Env* env);

/**
 * @brief Traite les événements utilisateur et met à jour l'état du programme.
 * 
 * @param win Pointeur sur la fenêtre SDL
 * @param ren Pointeur sur le renderer SDL
 * @param env Pointeur vers la structure contenant l'état de l'application
 * @param e Pointeur vers l'événement SDL à traiter
 * @return true si le programme doit continuer, false s'il doit s'arrêter
 */
bool process(SDL_Window* win, SDL_Renderer* ren, Env* env, SDL_Event* e);

/* **************************************************************** */

#endif
