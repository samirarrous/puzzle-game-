#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "game_struct.h"
#include "game_aux.h"
#include "game.h"
game game_default(void){

}
void game_print(cgame g){
    
}
game game_default_solution(void){
    //empty
}
bool game_get_ajacent_square(cgame g, uint i, uint j, direction d,uint* pi_next, uint* pj_next){
    //empty
}
bool game_has_half_edge(cgame g, uint i, uint j, direction d){
    //empty
}

edge_status game_check_edge(cgame g, uint i, uint j, direction d){
    //empty
}
bool game_is_well_paired(cgame g){
    //empty
}
bool game_is_connected(cgame g){
    //empty
}
game game_new_empty(void){
    //empty
}
game game_new(shape* shapes, direction* orientations){
    //empty
}
game game_copy(cgame g){
    //empty
}
bool game_equal(cgame g1, cgame g2, bool ignore_orientation){
    //empty
}
void game_delete(game g){
    //empty
}
void game_set_piece_shape(game g, uint i, uint j, shape s){
    //empty
}
void game_set_piece_orientation(game g, uint i, uint j, direction o){
    //empty
}
shape game_get_piece_shape(cgame g, uint i, uint j){
    //empty
}
direction game_get_piece_orientation(cgame g, uint i, uint j){
    //empty
}
void game_play_move(game g, uint i, uint j, int nb_quater_turns){
    //empty
}
bool game_won(cgame g){
    //empty
}
void game_reset_orientation(game g){
    //empty
}
void game_shuffle_orientation(game g){
    //empty
}
int main(){
    return 0;
}