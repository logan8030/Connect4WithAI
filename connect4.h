#ifndef CONNECT4_H
#define CONNECT4_H

#include <stddef.h>
#include <SDL.h>
#include <SDL_ttf.h>

/* — board dimensions & pieces — */
#define ROWS 6
#define COLS 7
#define EMPTY ' '
#define AI 'O'
#define USER 'X'
#define SIMULATIONS 50 // change Intermediate AI difficulty (Simple future variable difficulty AI)

typedef struct {
    int row, col;
} Cell;

extern TTF_Font *font;
extern int (*ai[4])(char[ROWS][COLS]);

/* — core game-engine API — */
void initializeBoard(char board[ROWS][COLS]);
void printBoard(char board[ROWS][COLS]);
int makeMove(char board[ROWS][COLS], int col, char player);
int checkWin(char board[ROWS][COLS], char player);
int isBoardFull(char board[ROWS][COLS]);
void switchPlayer(char *player);

/* - game logic helper functions - */
int nextRow(char board[ROWS][COLS], int col);

/* — AI difficulty levels — */
int getAIMove(char board[ROWS][COLS]);
int getSmarterAIMove(char board[ROWS][COLS]);
int getIntermediateAIMove(char board[ROWS][COLS]);
int getVeteranAIMove(char board[ROWS][COLS]);

/* - game display logic - */
void renderBoard(SDL_Renderer *ren, const char board[ROWS][COLS], Cell winningCells[4], int gameOver);
void animateDrop(SDL_Renderer *ren, char board[ROWS][COLS], int col, int finalRow, char player, Cell winningCells[4]);
int checkWinV2(char board[ROWS][COLS], char player, Cell out[4]);
int confirmReset();
int selectDifficulty();
void renderText(SDL_Renderer *ren, TTF_Font *font, const char *text, int x, int y);

#endif /* CONNECT4_H */