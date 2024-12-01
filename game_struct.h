#ifndef GAME_STRUCT_H
#define GAME_STRUCT_H
#include <stdbool.h>
#include <stdint.h>

#include "game.h"
#include "game_aux.h"
#define DEFAULT_SIZE 5

typedef struct game_s {
  shape **shape;
  direction **direction;
} game_s;

#endif
