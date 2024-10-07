CC=gcc
CFLAGS=-std=c99 -Wall
LDLIBS=-lgame
LDFLAGS=-L.

ALL: game_text
game_text:  game_text.o libgame.a
	$(CC) $^  $(LDFLAGS) $(LDLIBS) -o $@

game_text.o : game_text.c game.h game_aux.h
	$(CC) -c $< $(CFLAGS)

.PHONY: clean
clean:
	rm -f *.o game_text