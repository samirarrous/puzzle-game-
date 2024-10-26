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
        fprintf(stderr, "game is NULL\n");
        return EXIT_FAILURE;
    }

    for (uint i = 0; i < DEFAULT_SIZE; i++) {
        for (uint j = 0; j < DEFAULT_SIZE; j++) {
            if (game_get_piece_shape(g, i, j) != 0 && game_get_piece_orientation(g, i, j) != NORTH){
                fprintf(stderr, "Test failed: game isn't empty.\n");
                game_delete(g);
                return EXIT_FAILURE;
               
            }
        }
    }
        
    game_delete(g);
    return EXIT_SUCCESS;
}

bool test_game_copy(void) {
    
    game modele1 = game_default(); 
    if(modele1==NULL){
        return EXIT_FAILURE;
    } 

    game copie = game_copy(modele1);
    if(copie==NULL){
        return EXIT_FAILURE;
    }
    bool test1= (game_get_piece_shape(copie, 0, 3) == game_get_piece_shape(modele1, 0, 3)) &&
                          (game_get_piece_shape(copie, 2, 4) == game_get_piece_shape(modele1, 2, 4));
//On change une pièce dans modele1, et on vérifie si ça  change également sur copie : 
    game_set_piece_shape(modele1, 0, 3, 3);
    bool test2 = (game_get_piece_shape(copie, 0, 3) != game_get_piece_shape(modele1, 0, 3));

    game_delete(modele1);
    game_delete(copie);

   
    return test1 && test2;
   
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
    
    shape shapes[DEFAULT_SIZE * DEFAULT_SIZE];
    direction orientations[DEFAULT_SIZE * DEFAULT_SIZE];


    for (uint i = 0; i < DEFAULT_SIZE * DEFAULT_SIZE; i++) {
        shapes[i] = CORNER;
        orientations[i] = SOUTH;
    }

    game g1 = game_new(shapes, orientations);
    game g2 = game_new(shapes, orientations);

    if (g1 == NULL || g2 == NULL) {
        
        if (g1) game_delete(g1);
        if (g2) game_delete(g2);
        return EXIT_FAILURE;
    }

    bool test1 = true;
    for (unsigned int i = 0; i < DEFAULT_SIZE && test1; i++) {
        for (unsigned int j = 0; j < DEFAULT_SIZE && test1; j++) {
            if (game_get_piece_shape(g1, i, j) != game_get_piece_shape(g2, i, j) ||
                game_get_piece_orientation(g1, i, j) != game_get_piece_orientation(g2, i, j)) {
                test1 = false;
            }
        }
    }
    if (!test1) {
        game_delete(g1);
        game_delete(g2);
        return EXIT_FAILURE;
    }
    orientations[0] = NORTH;
    game g3 = game_new(shapes, orientations);

    bool test2 = (game_get_piece_orientation(g1, 0, 0) != game_get_piece_orientation(g3, 0, 0));
    if(!test2){
        game_delete(g3);
        return EXIT_FAILURE;
    }

    game_delete(g1);
    game_delete(g2);
    game_delete(g3);
  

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
        return test_game_equal();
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
