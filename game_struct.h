#ifndef GAME_STRUCT_H
#define GAME_STRUCT_H
#include <stdbool.h> 
#include <stdint.h> 
#include "game_aux.h"
#include "game.h"
#define 	DEFAULT_SIZE   5

typedef struct game_s{
    uint width;
    uint height;
    shape **shape;
    direction **direction;
    edge_status **edge;
}game_s ;
typedef unsigned int uint;
typedef struct game_s* game;
typedef const struct game_s* cgame;



#endif


