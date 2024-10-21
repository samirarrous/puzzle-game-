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
    bool test1 = a==CORNER && b==CORNER && c==CORNER && d==CORNER ;
    game_delete(g);
    return test1;
}

int test_dummy(){
    exit (EXIT_SUCCESS);
}

int main(int argc, char* argv[]){
    if (argc == 1){
        usage(argc, argv);
    }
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

