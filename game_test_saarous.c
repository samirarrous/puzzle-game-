#include <stdlib.h>
#include <stdio.h>
#include "game.h"
#include "game_aux.h"



bool test_is_connected(){
    game g = game_default();
    bool test1 = !game_is_connected(g);
    game_delete(g);
    g = game_default_solution() ;
    bool test2 = game_is_connected(g) ;
    game_delete(g);
    g = game_new_empty();
    game_play_move(g, 0, 0, 1);
    bool test3 = game_is_connected(g); // Devrait être connecté
    game_delete(g);


    return test1 && test2 && test3;

}


int test_dummy(){
    exit (EXIT_SUCCESS);
}

int main(int argc, char* argv[]){
    if (test_is_connected()) {
        printf("Test de connectivité réussi.\n");
    }
    else {
        printf("Test de connectivité a echoué.\n");
    }
    if(argc != 2){
        fprintf( stderr,"dummy erreur!\n");
        exit (EXIT_FAILURE);
    }
    char* dummy = "dummy";
    int i= 0;
    while(argv[1][i] != '\0'&& dummy [i]!= '\0') {
        if (argv[1][i] != dummy [i]){
            fprintf( stderr,"erreur!\n");
            exit (EXIT_FAILURE);

        }
        i++;

    }
    if (argv[1][i] == '\0'&& dummy [i]== '\0'){
        return test_dummy();
    }else {
        fprintf( stderr,"erreur!\n");
            exit (EXIT_FAILURE);
    }

}

