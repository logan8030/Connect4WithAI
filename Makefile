CC = clang
CFLAGS = -std=c11 -Wall -Wextra
SDL_FLAGS = -I/opt/homebrew/include/SDL2 -L/opt/homebrew/lib -lSDL2 -lSDL2_gfx -lSDL2_ttf

SRC = connect4.c
HDR = connect4.h

all: connect4

connect4: main.c $(SRC) $(HDR)
	$(CC) $(CFLAGS) main.c $(SRC) $(SDL_FLAGS) -o connect4

cli: main_cl.c $(SRC) $(HDR)
	$(CC) $(CFLAGS) main_cl.c $(SRC) $(SDL_FLAGS) -o connect4_cli

clean:
	rm -f connect4 connect4_cli
