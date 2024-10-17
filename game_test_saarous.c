#include <stdlib.h>
#include <stdio.h>
#include "game.h"
#include "game_aux.h"

int test_dummy(){
    exit (EXIT_SUCCESS);
}

int main(int argc, char* argv[]){
    if(argc != 2){
        fprintf( stderr,"erreur!\n");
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