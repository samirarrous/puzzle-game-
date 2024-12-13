#include "game.h"

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "game_aux.h"
#include "game_struct.h"
#include "game_ext.h"



bool game_is_wrapping(cgame g) {
    return false;
}

uint game_nb_cols(cgame g) {
    return 0;
}

uint game_nb_rows(cgame g) {
    return 0;
}

game game_new_empty_ext(uint nb_rows, uint nb_cols, bool wrapping) {
    return NULL;
}

game game_new_ext(shape* shapes, direction* orientations, uint nb_rows, uint nb_cols, bool wrapping) { 
    return NULL;
}

void game_undo(game g) {
    
}

void game_redo(game g) {
    
}