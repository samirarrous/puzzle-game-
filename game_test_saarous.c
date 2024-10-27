#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "game.h"
#include "game_aux.h"


bool check_default(game g) {
    return 
    game_get_piece_shape(g, 0, 0) == 3 && game_get_piece_orientation(g, 0, 0) == WEST && 
    game_get_piece_shape(g, 0, 1) == 1 && game_get_piece_orientation(g, 0, 1) == NORTH &&  
    game_get_piece_shape(g, 0, 2) == 1 && game_get_piece_orientation(g, 0, 2) == WEST &&   
    game_get_piece_shape(g, 0, 3) == 3 && game_get_piece_orientation(g, 0, 3) == NORTH &&   
    game_get_piece_shape(g, 0, 4) == 1 && game_get_piece_orientation(g, 0, 4) == SOUTH &&  
    game_get_piece_shape(g, 1, 0) == 4 && game_get_piece_orientation(g, 1, 0) == SOUTH &&  
    game_get_piece_shape(g, 1, 1) == 4 && game_get_piece_orientation(g, 1, 1) == WEST &&   
    game_get_piece_shape(g, 1, 2) == 4 && game_get_piece_orientation(g, 1, 2) == NORTH &&  
    game_get_piece_shape(g, 1, 3) == 4 && game_get_piece_orientation(g, 1, 3) == EAST &&   
    game_get_piece_shape(g, 1, 4) == 4 && game_get_piece_orientation(g, 1, 4) == EAST &&   
    game_get_piece_shape(g, 2, 0) == 1 && game_get_piece_orientation(g, 2, 0) == EAST &&   
    game_get_piece_shape(g, 2, 1) == 1 && game_get_piece_orientation(g, 2, 1) == NORTH &&   
    game_get_piece_shape(g, 2, 2) == 4 && game_get_piece_orientation(g, 2, 2) == WEST &&   
    game_get_piece_shape(g, 2, 3) == 1 && game_get_piece_orientation(g, 2, 3) == WEST &&    
    game_get_piece_shape(g, 2, 4) == 2 && game_get_piece_orientation(g, 2, 4) == EAST &&   
    game_get_piece_shape(g, 3, 0) == 1 && game_get_piece_orientation(g, 3, 0) == SOUTH &&  
    game_get_piece_shape(g, 3, 1) == 4 && game_get_piece_orientation(g, 3, 1) == SOUTH &&  
    game_get_piece_shape(g, 3, 2) == 4 && game_get_piece_orientation(g, 3, 2) == NORTH &&  
    game_get_piece_shape(g, 3, 3) == 3 && game_get_piece_orientation(g, 3, 3) == WEST &&   
    game_get_piece_shape(g, 3, 4) == 2 && game_get_piece_orientation(g, 3, 4) == NORTH &&  
    game_get_piece_shape(g, 4, 0) == 1 && game_get_piece_orientation(g, 4, 0) == EAST &&   
    game_get_piece_shape(g, 4, 1) == 4 && game_get_piece_orientation(g, 4, 1) == WEST &&   
    game_get_piece_shape(g, 4, 2) == 1 && game_get_piece_orientation(g, 4, 2) == SOUTH &&  
    game_get_piece_shape(g, 4, 3) == 1 && game_get_piece_orientation(g, 4, 3) == EAST &&   
    game_get_piece_shape(g, 4, 4) == 1 && game_get_piece_orientation(g, 4, 4) == SOUTH;   
   
}

bool check_default_shape(game g) {
    return 
    game_get_piece_shape(g, 0, 0) == 3 && 
    game_get_piece_shape(g, 0, 1) == 1 &&  
    game_get_piece_shape(g, 0, 2) == 1 &&  
    game_get_piece_shape(g, 0, 3) == 3 &&  
    game_get_piece_shape(g, 0, 4) == 1 &&  
    game_get_piece_shape(g, 1, 0) == 4 &&  
    game_get_piece_shape(g, 1, 1) == 4 &&  
    game_get_piece_shape(g, 1, 2) == 4 &&  
    game_get_piece_shape(g, 1, 3) == 4 &&  
    game_get_piece_shape(g, 1, 4) == 4 &&  
    game_get_piece_shape(g, 2, 0) == 1 &&  
    game_get_piece_shape(g, 2, 1) == 1 &&  
    game_get_piece_shape(g, 2, 2) == 4 &&  
    game_get_piece_shape(g, 2, 3) == 1 &&  
    game_get_piece_shape(g, 2, 4) == 2 &&  
    game_get_piece_shape(g, 3, 0) == 1 &&  
    game_get_piece_shape(g, 3, 1) == 4 &&  
    game_get_piece_shape(g, 3, 2) == 4 &&  
    game_get_piece_shape(g, 3, 3) == 3 &&  
    game_get_piece_shape(g, 3, 4) == 2 &&  
    game_get_piece_shape(g, 4, 0) == 1 &&  
    game_get_piece_shape(g, 4, 1) == 4 &&  
    game_get_piece_shape(g, 4, 2) == 1 &&  
    game_get_piece_shape(g, 4, 3) == 1 &&  
    game_get_piece_shape(g, 4, 4) == 1;
}

bool test_has_half_edge(){
    game g = game_default();
    bool test1= game_has_half_edge(g, 0, 0, WEST);
    bool test2= !game_has_half_edge(g, 0, 0, EAST);
    game_delete(g);  	
    return test1 && test2;
}

bool test_get_ajacent_square(){
    bool test1 = true;
    game g = game_default();
    uint i = 0;
    uint j = 0;
    for ((i=0) ; i < DEFAULT_SIZE; i++){
        if (!game_get_ajacent_square(g, 0, 0, NORTH, &i, &j)) {
            test1 = false;
        }
 
    }
    bool test2=true;
    i = 0;
    j = 0;
    for ((i=0) ; i < DEFAULT_SIZE; i++) {
        if (!game_get_ajacent_square(g, 0, 0, WEST, &i, &j)) {
            test2=false;
         }

 }

    bool test3 = true;
    i = DEFAULT_SIZE;
    j = 0;
    while (i > 0) {
        if (!game_get_ajacent_square(g, 0, 0, SOUTH, &i, &j)) {
 
            test3 = false;
        }
        i--;
    }
    bool test4 = true;
    i = 0;
    j = DEFAULT_SIZE;
    while (j > 0) {
        if (!game_get_ajacent_square(g, 0, 0, EAST, &i, &j)) {
            test4=false;
        }
    j--;
    }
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
    game_play_move(g, 0, 0, 1);
    bool test3 = !game_is_well_paired(g);
    g = game_default();
    bool test2 = !game_is_well_paired(g);
    return test1 && test2 && test3;
}


bool test_default_solution(){
    game g = game_default_solution();
    bool test1 = game_is_well_paired (g);
    bool test2 = game_is_connected(g);
    bool test3 = (g!=NULL);
    bool test4 = check_default_shape(g);
    game_delete(g);
    return test1 && test2 && test3 && test4;
}

bool test_is_connected(){
    game g = game_default();
    bool test1 = !game_is_connected(g);
    game_delete(g);
    g = game_default_solution() ;
    bool test2 = game_is_connected(g) ;
    game_set_piece_shape(g , 3 , 3 ,1);
    game_set_piece_orientation(g , 3 , 3, WEST);
    game_set_piece_shape(g , 3 , 4, 1);
    game_set_piece_orientation(g , 3, 4, NORTH);
    game_set_piece_orientation(g , 4, 3, EAST);
    game_set_piece_orientation(g , 4, 4, WEST);
    bool test3 = !game_is_connected(g); 
    game_delete(g);
    return test1 && test2 && test3;
}

bool test_default(){
    game g = game_default();
    bool test1 = (g!=NULL);
    bool test2 = check_default(g);
    game g1 = game_default();
    game g2 = game_default();
    bool test3 = game_equal(g1, g2, false);
    bool test4 = (DEFAULT_SIZE==5);
    game_delete(g);
    game_delete(g1);
    game_delete(g2);
    return test1 && test2 && test3 && test4;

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

