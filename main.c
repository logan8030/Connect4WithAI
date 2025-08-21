#include "SDL.h"
#include <SDL_ttf.h>
#include "connect4.h"
#include <stdio.h>
#include <time.h>

int main() {
    srand((unsigned)time(NULL));

    if (SDL_Init(SDL_INIT_VIDEO)) {
        printf("SDL_Init failed: %s\n", SDL_GetError());
        return 1;
    }

    SDL_Window *win = SDL_CreateWindow(
        "Logan's Connect4",
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
        800, 800,
        0
    );
    if (!win) {
        printf("SDL_CreateWindow failed: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    SDL_Renderer *ren = SDL_CreateRenderer(win, -1, SDL_RENDERER_SOFTWARE);
    if (!ren) {
        printf("SDL_CreateRenderer failed: %s\n", SDL_GetError());
        SDL_DestroyWindow(win);
        SDL_Quit();
        return 1;
    }

    if (TTF_Init() != 0) {
        printf("TTF_Init failed: %s\n", TTF_GetError());
        SDL_Quit();
        return 1;
    }

    font = TTF_OpenFont("Roboto-VariableFont_wdth,wght.ttf", 24); // or any TTF file
    if (!font) {
        printf("Failed to load font: %s\n", TTF_GetError());
        SDL_Quit();
        return 1;
    }



    char board[ROWS][COLS];
    initializeBoard(board);

    SDL_Event e;
    int running = 1, gameOver = 0;
    Cell winningCells[4];

    renderBoard(ren, board, winningCells, gameOver);
    SDL_RenderPresent(ren);

    int difficulty = selectDifficulty();

    while (running) {
        while(SDL_PollEvent(&e)) {
            if (e.type == SDL_QUIT) running = 0;
            if (e.type == SDL_MOUSEBUTTONDOWN) {
                int x = e.button.x;
                int y = e.button.y;

                if (!gameOver && x >= 50 && x <= 750 && y >= 50 && y <=700) {
                    int col = (x - 50) / 100;
                    int row = nextRow(board, col);
                    if (row != -1) {
                        animateDrop(ren, board, col, row, USER, winningCells);
                        board[row][col] = USER; // drop the user disc

                        renderBoard(ren, board, winningCells, gameOver);
                        SDL_RenderPresent(ren);
                        
                        // check if user win
                        if (checkWinV2(board, USER, winningCells)) {
                            printBoard(board);
                            printf("Player wins!\n");
                            gameOver = 1;
                            renderBoard(ren, board, winningCells, gameOver);
                            SDL_RenderPresent(ren);
                            printf("Win at row %d col %d\n", winningCells[0].row, winningCells[0].col);
                        } else {
                            // later : trigger AI move here
                            int delay = 1000 + rand() % 2001; // 1000->5000ms
                            SDL_Delay(delay);

                            int aiCol = ai[difficulty](board);
                            int aiRow = nextRow(board, aiCol);
                            animateDrop(ren, board, aiCol, aiRow, AI, winningCells);
                            board[aiRow][aiCol] = AI;

                            renderBoard(ren, board, winningCells, gameOver);
                            SDL_RenderPresent(ren);

                            // check if ai win
                            if (checkWinV2(board, AI, winningCells)) {
                                printBoard(board);
                                printf("Player loses!\nTry again\n");
                                gameOver = 1;
                                renderBoard(ren, board, winningCells, gameOver);
                                SDL_RenderPresent(ren);
                                printf("Win at row %d col %d\n", winningCells[0].row, winningCells[0].col);
                            }
                        }
                    }
                } else if (x >= 66 && x <= 366 && y >= 680 && y <= 770) {
                    // reset button
                    if (confirmReset()) {
                        initializeBoard(board);
                        gameOver = 0;
                        renderBoard(ren, board, winningCells, gameOver);
                        SDL_RenderPresent(ren);
                    }
                } else  if (x >= 433 && x <= 733 && y >= 680 && y <= 770) {
                    // difficulty button
                    difficulty = selectDifficulty();
                    if (gameOver == 1) {
                        initializeBoard(board);
                        gameOver = 0;
                        renderBoard(ren, board, winningCells, gameOver);
                        SDL_RenderPresent(ren);
                    }
                }
            } 
        }
    }

    TTF_CloseFont(font);
    TTF_Quit();

    SDL_DestroyRenderer(ren);
    SDL_DestroyWindow(win);
    SDL_Quit();
    return 0;
}
