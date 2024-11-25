#ifndef GAME_STRUCT_H
#define GAME_STRUCT_H
#include <stdbool.h> 
#include <stdint.h> 
#define 	DEFAULT_SIZE   5

typedef struct game_s{
    uint width;
    uint height;
    shape **shape;
    direction **direction;
}game_s ;

typedef struct game_s* game;
typedef const struct game_s* cgame;

typedef enum {
    NORTH, 	
    EAST,	
    SOUTH, 	
    WEST,
    NB_DIRS 	
} direction ;

typedef enum {
    EMPTY, 	
    ENDPOINT,	
    SEGMENT,	
    CORNER,
    TEE,
    NB_SHAPES  	
} shape;

#endif


