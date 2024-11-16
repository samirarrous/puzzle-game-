#include <stdio.h>
#include <stdbool.h>
#include "game.h"
#include "game_struct.h"

void game_print(cgame g){}

game game_default(void){
    return NULL;
}

game game_default_solution(void){
    return NULL;
}
bool game_get_ajacent_square(cgame g, uint i, uint j, direction d, uint* pi_next, uint* pj_next){
    return 0;
}

bool game_has_half_edge(cgame g, uint i, uint j, direction d){
    return 0;
}

typedef enum {
  NOEDGE = 0,  
  MISMATCH = 1, 
  MATCH = 2,    
} edge_status;

edge_status game_check_edge(cgame g, uint i, uint j, direction d){
    return 0;
}

bool game_is_well_paired(cgame g){
    return 0;
}
bool game_is_connected(cgame g){
    return 0;
}


