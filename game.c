#include <stdio.h>
#include <stdlib.h>
#include <string.h>
struct game_s {
    int test;
};

int main() {
    struct game_s game; 
    game.test = 13;     
    printf("%d\n", game.test);
    return 0;
}
