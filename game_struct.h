#ifndef GAME_STRUCT_H
#define GAME_STRUCT_H

#include <stdbool.h>
#include "game.h"
#define 	DEFAULT_SIZE   5

struct game_s{
    shape *shapes;         
    direction *orientations; 
    unsigned int width;    
    unsigned int height; 
};
typedef struct game_s* game;
typedef const struct game_s* game;


#endif


