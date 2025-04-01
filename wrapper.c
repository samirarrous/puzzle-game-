#include <emscripten.h>
#include "game.h"
  
#include <emscripten.h>
#include "game.h"

EMSCRIPTEN_KEEPALIVE game* create_game(int width, int height) {
    return game_new(width, height);
}

EMSCRIPTEN_KEEPALIVE void play_move(game* g, int x, int y) {
    game_play_move(g, x, y, false);
}

EMSCRIPTEN_KEEPALIVE void restart_game(game* g) {
    game_restart(g);
}

EMSCRIPTEN_KEEPALIVE void delete_game(game* g) {
    game_delete(g);
}

