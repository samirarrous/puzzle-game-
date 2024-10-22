#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "game.h"
#include "game_aux.h"

bool test_has_half_edge(){
    game g = game_default();
    bool test1= game_has_half_edge(g, 0, 0, WEST);
    bool test2= !game_has_half_edge(g, 0, 0, EAST);
    game_delete(g);  	
    return test1 && test2;
}

bool test_get_ajacent_square(){
    game g = game_default();
    uint pi_next, pj_next;
    bool test1 = game_get_ajacent_square(g, 0, 0, EAST, &pi_next, &pj_next);
    bool test2 = game_get_ajacent_square(g, 0, 0, SOUTH, &pi_next, &pj_next);
    bool test3 = !game_get_ajacent_square(g, 0, 0, NORTH, &pi_next, &pj_next);
    bool test4 = !game_get_ajacent_square(g, 0, 0, WEST, &pi_next, &pj_next);
    game_delete(g);
    return test1 && test2 && test3 && test4;
}



bool test_check_edge(){
    game g = game_default_solution();
    edge_status x = game_check_edge(g, 0, 0, EAST);
    edge_status y = game_check_edge(g, 0, 0, SOUTH);
    bool test1 = (x != MISMATCH) && (y != MISMATCH);
    game_play_move(g, 0, 0, 1);
    x = game_check_edge(g, 0, 0, EAST);
    y = game_check_edge(g, 0, 0, SOUTH);
    bool test2 = (x == MISMATCH) || (y == MISMATCH);
    game_delete(g);
    return test1 && test2;
} 

bool test_is_well_paired(){
    game g = game_default_solution();
    bool test1 = game_is_well_paired (g);
    g = game_default();
    bool test2 = !game_is_well_paired(g);
    return test1 && test2;
}


bool test_default_solution(){
    game g = game_default_solution();
    bool test1 = game_is_well_paired (g);
    bool test2 = game_is_connected(g);
    game_delete(g);
    return test1 && test2;
}

bool test_is_connected(){
    game g = game_default();
    bool test1 = !game_is_connected(g);
    game_delete(g);
    g = game_default_solution() ;
    bool test2 = game_is_connected(g) ;
    game_delete(g);
    g = game_new_empty();
    game_play_move(g, 0, 0, 1);
    bool test3 = game_is_connected(g); 
    game_delete(g);
    return test1 && test2 && test3;
}

bool test_default(){
    game g = game_default();
    shape a = game_get_piece_shape(g, DEFAULT_SIZE-1, DEFAULT_SIZE-1);
    shape b = game_get_piece_shape(g, DEFAULT_SIZE-1, 0);
    shape c = game_get_piece_shape(g, 0, DEFAULT_SIZE-1);
    shape d = game_get_piece_shape(g, 0, 0);
    bool test1 = (a==1 || a==3) && (b==1 || b==3) && (c==1 || c==3) && (d==1 || d==3);
    bool test2 = true;
    for (uint i = 0; i < DEFAULT_SIZE; i++) {
        for (uint j = 0; j < DEFAULT_SIZE; j++) {
            if (game_get_piece_shape(g, i, j) == 0) {
                test2= false;
            }
        }
    }
    bool test3 = !game_is_connected(g);
    game g1 = game_default();
    game g2 = game_default();
    bool test4 = game_equal(g1, g2, true);
    bool test5 = (DEFAULT_SIZE==5);
    game_delete(g);
    game_delete(g1);
    game_delete(g2);
    return test1 && test2 && test3 && test4 && test5;

}

int test_dummy(){
    exit (EXIT_SUCCESS);
}

int main(int argc, char* argv[]){
    
    fprintf(stderr, "=> Start test \"%s\"\n", argv[1]);
    bool ok = false;
    if (strcmp("dummy", argv[1]) == 0){
        ok = test_dummy();
    }
    else if (strcmp("is_connected", argv[1]) == 0){
        ok = test_is_connected();
    }
    else if (strcmp("default", argv[1]) == 0){
        ok = test_default();
    }
    else if (strcmp("default_solution", argv[1]) == 0){
        ok = test_default_solution();
    }
    else if (strcmp("is_well_paired", argv[1]) == 0){
        ok = test_is_well_paired();
    }
    else if (strcmp("check_edge", argv[1]) == 0){
        ok = test_check_edge();
    }
    else if (strcmp("get_ajacent_square", argv[1]) == 0){
        ok = test_get_ajacent_square();
    }
     else if (strcmp("has_half_edge", argv[1]) == 0){
        ok = test_has_half_edge();
    }
    else{
        fprintf(stderr, "Error: test \"%s\" not found!\n", argv[1]);
        exit(EXIT_FAILURE);
    }
    if (ok){
        fprintf(stderr, "Test \"%s\" finished: SUCCESS\n", argv[1]);
        return EXIT_SUCCESS;
    }
    else{
        fprintf(stderr, "Test \"%s\" finished: FAILURE\n", argv[1]);
        return EXIT_FAILURE;
    }

}

