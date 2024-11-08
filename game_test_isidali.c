#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "game.h"
#include "game_aux.h"


//Tests ci-dessous:
int test_dummy() {
    
    return EXIT_SUCCESS;
}

int test_game_new_empty() {
    
    game g = game_new_empty();
    if (g == NULL) {
        return EXIT_FAILURE;
    }

   
    for (uint i = 0; i < DEFAULT_SIZE; i++) {
        for (uint j = 0; j < DEFAULT_SIZE; j++) {
            if (game_get_piece_shape(g, i, j) != EMPTY) {
                game_delete(g);
                return EXIT_FAILURE;
            }
           
            if (game_get_piece_orientation(g, i, j) != NORTH){
                game_delete(g);
                return EXIT_FAILURE;
            }
        }
    }
    if (game_get_piece_shape(g, 0, 0) != EMPTY || game_get_piece_orientation(g, 0, 0) != NORTH) {
        game_delete(g);
        return EXIT_FAILURE;
    }
    if (game_get_piece_shape(g, DEFAULT_SIZE - 1, DEFAULT_SIZE - 1) != EMPTY || 
        game_get_piece_orientation(g, DEFAULT_SIZE - 1, DEFAULT_SIZE - 1) != NORTH) {
        game_delete(g);
        return EXIT_FAILURE;
    }

   
    const int repetitions = 100;
    for (int k = 0; k < repetitions; k++) {
        game temp_game = game_new_empty();
        if (temp_game == NULL) {
        
            game_delete(g);
            return EXIT_FAILURE;
        }

      
        for (uint i = 0; i < DEFAULT_SIZE; i++) {
            for (uint j = 0; j < DEFAULT_SIZE; j++) {
                if (game_get_piece_shape(temp_game, i, j) != EMPTY || 
                    game_get_piece_orientation(temp_game, i, j) != NORTH) {
                    game_delete(temp_game);
                    game_delete(g);
                    return EXIT_FAILURE;
                }
            }
        }

        
        game_delete(temp_game);
    }


    game_delete(g);

    
    printf("test_game_new_empty passed successfully with no errors.\n");
    return EXIT_SUCCESS;
}
bool test_game_copy(void) {
    
    game g = game_default();
    if (g==NULL){
        game_delete(g);
        return EXIT_FAILURE;
    }

    game g2 = game_copy(g);
    if (g2 == NULL){
        game_delete(g);
        return EXIT_FAILURE;
    }

    if (game_equal(g, g2, true) == false) {
        game_delete(g);
        game_delete(g2);
        return EXIT_FAILURE;
    }

    game_delete(g);
    game_delete(g2);
    return EXIT_SUCCESS;
}


int test_game_new() {
    shape shapes[DEFAULT_SIZE * DEFAULT_SIZE] = {EMPTY};
    direction orientations[DEFAULT_SIZE * DEFAULT_SIZE] = {NORTH};

    game g = game_new(shapes, orientations);

    for (uint i = 0; i < DEFAULT_SIZE; i++) {
        for (uint j = 0; j < DEFAULT_SIZE; j++) {

            if (game_get_piece_shape(g, i, j) != EMPTY || game_get_piece_orientation(g, i, j) != NORTH) {

                game_delete(g);
                return EXIT_FAILURE;

            }
        }
    }
    game_delete(g);
    return EXIT_SUCCESS;
}


int test_game_equal() {
    game g1 = game_default();
    game g2 = game_default();
    bool ignore_orientation=true;

    if (g1==NULL || g2==NULL){
    game_delete(g1);
    game_delete(g2);
    return EXIT_FAILURE;
    }

    for (uint i=0; i<DEFAULT_SIZE; i++){
        for (uint j=0; j<DEFAULT_SIZE; j++){
            if (game_get_piece_shape(g1, i, j)!= game_get_piece_shape(g2,i, j)){
                game_delete(g1);
                game_delete(g2);
                return EXIT_FAILURE;
            }
            if (ignore_orientation != false){
                if (game_get_piece_orientation(g1, i, j)!= game_get_piece_orientation(g2, i, j)){
                    game_delete(g1);
                    game_delete(g2);
                    return EXIT_FAILURE;
                }

            }
            
        }
    }
    game_set_piece_shape(g1, 0,0,CORNER);
    game_set_piece_shape(g2, 0, 0, TEE);
    if (game_get_piece_shape(g1, 0,0)==game_get_piece_shape(g2, 0,0)){
        game_delete(g1);
        game_delete(g2);
        return EXIT_FAILURE;
    }
    if ((ignore_orientation)==false){
        game_set_piece_orientation(g1, 0, 0, EAST);
        game_set_piece_orientation(g2, 0, 0, WEST);
        if (game_get_piece_orientation(g1, 0, 0)== game_get_piece_orientation(g2, 0, 0)){
            game_delete(g1);
            game_delete(g2);
            return EXIT_FAILURE;
        }
        
    }

    game_delete(g1);
    game_delete(g2);
    return EXIT_SUCCESS;
}



int test_game_set_piece_shape(){
    game g = game_default();

    game_set_piece_shape(g,1,3, ENDPOINT);

    if (game_get_piece_shape(g,1,3)!= ENDPOINT){
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS ;
}

int test_game_set_piece_orientation(void){
    game g;
    g =game_default();

    game_set_piece_orientation(g,1,3,SOUTH);
    game_set_piece_orientation(g,2,4, NORTH);
    if (game_get_piece_orientation(g,1,3)!=SOUTH || game_get_piece_orientation (g,2,4)!= NORTH) {
        game_delete(g);
        return EXIT_FAILURE;
    }
    game_delete(g);
    return EXIT_SUCCESS;
}

int test_game_delete(){

    game g = game_new_empty();
    if (g == NULL) {
        return EXIT_FAILURE;
    }


    game_delete(g);

    return EXIT_SUCCESS;
}




int main(int argc, char *argv[]) {

    if (argc != 2) {
        fprintf(stderr, "Usage: %s <testname>\n", argv[0]);
        return EXIT_FAILURE;
    }

    if (strcmp(argv[1], "dummy") == 0) {
        return test_dummy();
    }

    if (strcmp(argv[1], "game_new_empty") == 0) {
        return test_game_new_empty();
    }
    
    if (strcmp(argv[1], "game_copy") == 0) {
        return test_game_copy();
    }
    if (strcmp(argv[1], "game_new")==0) {
        return test_game_new();
    }
    if(strcmp(argv[1], "game_equal")==0) {
        return test_game_equal() ;
    }
    if(strcmp(argv[1], "game_delete")==0) {
        return test_game_delete();
    }
    if(strcmp(argv[1], "game_set_piece_shape")==0) {
        return test_game_set_piece_shape();
    }
    if(strcmp(argv[1], "game_set_piece_orientation")==0) {
        return test_game_set_piece_orientation();
    }
        fprintf(stderr, "Test '%s' inconnu.\n", argv[1]);
        return EXIT_FAILURE; 

}
