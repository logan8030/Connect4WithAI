#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "connect4.h"


int main(void){
    srand((unsigned)time(NULL));

    char board[ROWS][COLS];
    initializeBoard(board);
    char currentPlayer = USER;

    int (*ai[4])(char[ROWS][COLS]) = { 
        getAIMove,
        getSmarterAIMove,
        getIntermediateAIMove,
        getVeteranAIMove,
    };

    int difficulty;
    while (1) {
        printf("Player %c, select a difficulty (0, 1, 2, or 3)", currentPlayer);
        scanf("%d", &difficulty);

        if (difficulty >= 0 && difficulty <= 3) break;
    }
    

    while (1) {
        printBoard(board);

        
        if (currentPlayer == USER) {
            while (1) {
                //prompt user for input
                printf("Player %c, select a column (1-%d): ", currentPlayer, COLS);
                int move;
                scanf("%d", &move);
    
                // validate and make move
                if (move > 0 && move <= COLS) {
                    move--; // zero index
    
                    if(makeMove(board, move, currentPlayer)) break;
                    else printf("Column full. Try another.\n");
                }
            }
        } else {
            int aiMove = ai[difficulty](board);
            printf("AI chooses column %d\n", aiMove + 1);
            makeMove(board, aiMove, currentPlayer);
        }

        if (checkWin(board, currentPlayer)) {
            printBoard(board);
            printf("Player %c wins!\n", currentPlayer);
            break;
        }

        if (isBoardFull(board)) {
            printBoard(board);
            printf("Draw!\nBoard Full\n");
            break;
        }

        switchPlayer(&currentPlayer);
    }

    return 0;
}