#include "connect4.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include <SDL2_gfxPrimitives.h>
#include <SDL_ttf.h>

TTF_Font *font = NULL;
int (*ai[4])(char[ROWS][COLS]) = {
    getAIMove,
    getSmarterAIMove,
    getVeteranAIMove,
    getIntermediateAIMove,
};

void initializeBoard(char board[ROWS][COLS]) {
    // fill board with ' '
    for (int row = 0; row < ROWS; row++) {
        for (int col = 0; col < COLS; col++) {
            board[row][col] = EMPTY;
        }
    }
}

void printBoard(char board[ROWS][COLS]) {
    for (int row = 0; row < ROWS; row++) {
        printf("|");
        for (int col = 0; col < COLS; col++) {
            printf("%c|", board[row][col]);
        }
        printf("\n");
    }  

    for (int col = 1; col <= COLS; col++) {
        printf(" %d", col);
    }
    printf("\n");
}

int makeMove(char board[ROWS][COLS], int col, char player) {
    // drop a peice for player ('X' or 'O') in selected col
    // return 1 if succesful and 0 if failed
    for (int row = ROWS-1; row >= 0; row --) {
        if (board[row][col] == EMPTY) {
            board[row][col] = player;
            return 1;
        }
    }

    return 0;
}

int verticalWin(char board[ROWS][COLS], char player, int row, int col) {
    int count = 0;
    while ( row >= 0 && board[row][col] == player) {
        count++;
        row--;
    }

    if (count > 3) {
        return 1;
    } else {
        return 0;
    }
}

int horizontalWin(char board[ROWS][COLS], char player, int row, int col) {
    // 
    int count = 0;
    while (col < COLS && board[row][col] == player) {
        count++;
        col++;
    }

    if (count > 3) {
        return 1;
    } else {
        return 0;
    }
}

int diagonalUpRightWin(char board[ROWS][COLS], char player, int row, int col) {
    int count = 0;

    while (row >= 0 && col < COLS && board[row][col] == player) {
        count++;
        col++;
        row--;
    }
    
    if (count > 3) {
        return 1;
    } else {
        return 0;
    }
}

int diagonalUpLeftWin(char board[ROWS][COLS], char player, int row, int col) {
    int count = 0;

    while (row >= 0 && col >= 0 && board[row][col] == player) {
        count++;
        col--;
        row--;
    }
    
    if (count > 3) {
        return 1;
    } else {
        return 0;
    }
}

int checkWin(char board[ROWS][COLS], char player) {
    // checks if a player has 4 in a row
    // return 1 if successful and 0 if failed
    for (int row = ROWS-1; row >= 0; row--) {
        for (int col = 0; col < COLS; col++) {
            // vertical ALL
            if (row > 2) {
                if (verticalWin(board, player, row, col)) return 1;
                
                if (col < 4) {
                    if (diagonalUpRightWin(board, player, row, col)) return 1;
                }
            } 
            
            if (col < 4) {
                if (horizontalWin(board, player, row, col)) return 1;
            } 
            
            if (col > 2) {
                if (diagonalUpLeftWin(board, player, row, col)) return 1;
            }
        }
    }

    return 0;
}

int isBoardFull(char board[ROWS][COLS]) {
    //return 1 if full (DRAW) and 0 if not
    for (int row = 0; row < ROWS; row++) {
        for (int col = 0; col < COLS; col++) {
            if (board[row][col] == EMPTY) {
                return 0;
            }
        }
    }
    return 1;
}

void switchPlayer(char *player) {
    // toggles the current player between 'X' and 'O'
    *player = *player ^ ('X' ^ 'O'); // XOR swap
}

// rookie AI (random unless can win next move)

int canWinNextMove(char board[ROWS][COLS], char player) {
    for (int col = 0; col < COLS; col ++) {
        if (board[0][col] != EMPTY) continue;

        int row;
        for (row = ROWS-1; row >= 0; row--) {
            if (board[row][col] == EMPTY) break;
        }

        board[row][col] = player;
        int win = checkWin(board, player);
        board[row][col] = EMPTY;

        if (win) return col;
    }

    return -1;
}

int getAIMove(char board[ROWS][COLS]) {
    int winCol = canWinNextMove(board, AI);
    if (winCol != -1) return winCol;

    int avail[COLS], n = 0;
    for (int col = 0; col < COLS; col++) {
        if (board[0][col] == EMPTY) avail[n++] = col;
    } 

    return avail[rand() % n];
}

// regular AI (Heuristics)

int extendAIleft(char board[ROWS][COLS], int row, int col) {
    if (col < 1) return -1; // col already at left edge
    col--;
    return board[row][col] == EMPTY ? col : -1;
}

int extendAIdiagonalUpLeft(char board[ROWS][COLS], int row, int col) {
    if (col < 1 || row < 1) return -1; // col already at left edge || row already at top
    col--;
    if (board[row][col] == EMPTY) return -1; // sprite will fall past desired cell if selected
    row--;
    return board[row][col] == EMPTY ? col : -1;
}

int extendAIdiagonalDownLeft(char board[ROWS][COLS], int row, int col) {
    if (col < 1 || row > 4) return -1; // col already at left edge || row already at bottom
    col--;
    if (board[row][col] == EMPTY) return -1; // sprite will fall past desired cell if selected
    row++;
    return board[row][col] == EMPTY ? col : -1;
}

int extendAIvertical(char board[ROWS][COLS], int row, int col) {
    if (row < 1) return -1; // row already at top
    row++;
    return board[row][col] == EMPTY ? col : -1;
}

int extendAIright(char board[ROWS][COLS], int row, int col) {
    if (col > 5) return -1; // col already at left edge
    col++;
    return board[row][col] == EMPTY ? col : -1;
}

int extendAIdiagonalUpRight(char board[ROWS][COLS], int row, int col) {
    if (col > 5 || row < 1) return -1; // col already at right edge || row already at top
    col++;
    if (board[row][col] == EMPTY) return -1; // sprite will fall past desired cell if selected
    row--;
    return board[row][col] == EMPTY ? col : -1;
}

int extendAIdiagonalDownRight(char board[ROWS][COLS], int row, int col) {
    if (col > 5 || row > 4) return -1; // col already at right edge || row already at bottom
    col++;
    if (board[row][col] == EMPTY) return -1; // sprite will fall past desired cell if selected
    row++;
    return board[row][col] == EMPTY ? col : -1;
}

void shuffleAIextends(int (*arr[])(char[ROWS][COLS], int, int), size_t n) {
    for (size_t i = n - 1; i > 0; --i) {
        size_t j = rand() % (i + 1);
        int (*tmp)(char[ROWS][COLS], int, int) = arr[i];
        arr[i] = arr[j];
        arr[j] = tmp;
    }
}

int extendCurrentChain(char board[ROWS][COLS], char player) {
    int (*AIextends[7])(char[ROWS][COLS], int, int) = { 
        extendAIleft, 
        extendAIdiagonalUpLeft,
        extendAIdiagonalDownLeft,
        extendAIvertical,
        extendAIright,
        extendAIdiagonalUpRight,
        extendAIdiagonalDownRight,
    };

    shuffleAIextends(AIextends, 7);
    
    int move;
    for (int row = ROWS-1; row >= 0; row--) {
        for (int col = 0; col < COLS; col ++) {
            if (board[row][col] == player) {
                for (int i = 0; i < 7; i++) {
                    move = AIextends[i](board, row, col);
                    if (move != -1) return move;
                }
            }
        }
    }

    return -1;
}

int getSmarterAIMove(char board[ROWS][COLS]) {
    int winCol = canWinNextMove(board, AI);
    if (winCol != -1) return winCol;

    int blockCol = canWinNextMove(board, USER);
    if (blockCol != -1) return blockCol;

    int extendCol = extendCurrentChain(board, AI);
    if (extendCol != -1) return extendCol;

    int pC[] = {3, 2, 4, 1, 5, 0, 6}; // preferredCols
    for (int col = 0; col < COLS; col++) {
        if (board[0][pC[col]] == EMPTY) return pC[col];
    }

    return -1;
}

// intermediate AI (Monte Carlo playouts)
int nextRow(char board[ROWS][COLS], int col) {
    for (int row = ROWS-1; row >= 0; row--) {
        if (board[row][col] == EMPTY) return row;
    }
    return -1;
}

char simulateRandomGame(char board[ROWS][COLS], char player) {
    char b[ROWS][COLS];
    memcpy(b, board, sizeof b);

    while (1) {
        int avail[COLS], n = 0;
        for (int c = 0; c < COLS; c++) {
            if (b[0][c] == EMPTY) avail[n++] = c;
        } 
        if (n == 0) return 'D';

        int choice = avail[rand() % n];
        makeMove(b, choice, player);

        if (checkWin(b, player)) return player;
        switchPlayer(&player);
    }
}

int getIntermediateAIMove(char board[ROWS][COLS]) {
    int bestMove = 0;
    double bestRate = -1.0;

    for (int col = 0; col < COLS; col++) {
        if (board[0][col] != EMPTY) continue;
        int row = nextRow(board, col);

        board[row][col] = AI;

        int wins = 0;
        for (int sim = 0; sim < SIMULATIONS; sim++) {
            if (simulateRandomGame(board, USER) == AI) wins++;
        }

        board[row][col] = EMPTY;
        double rate = (double)wins / SIMULATIONS;
        if (rate > bestRate) {
            bestRate = rate;
            bestMove = col;
        }
    }
    return bestMove;
}

// veteran AI (M=minimax)

int countVertical (char board[ROWS][COLS], int player, int row, int col) {
    if (row < 5 && board[(row+1)][col] == player) return 0; // would otherwise be a duplicate.
    int count = 0;
    while (board[row][col] == player && row >= 0) {
        count++;
        row--;
    }
    if (player == AI) {
        return count == 2 ? 10 : count == 3 ? 100 : 0;
    } else {
        return count == 2 ? -10 : count == 3 ? -100 : 0;
    }
    
}

int countHorizontal (char board[ROWS][COLS], int player, int row, int col) {
    if (col > 0 && board[row][(col-1)] == player) return 0; // would otherwise be a duplicate.
    int count = 0;
    while (board[row][col] == player && row >= 0) {
        count++;
        col++;
    }
    if (player == AI) {
        return count == 2 ? 10 : count == 3 ? 100 : 0;
    } else {
        return count == 2 ? -10 : count == 3 ? -100 : 0;
    }
}

int countDiagUpLeft (char board[ROWS][COLS], int player, int row, int col) {
    if (col < 6 && row < 5 && board[(row+1)][(col+1)] == player) return 0; // would otherwise be a duplicate.
    int count = 0;
    while (board[row][col] == player && row >= 0) {
        count++;
        col--;
        row--;
    }
    if (player == AI) {
        return count == 2 ? 10 : count == 3 ? 100 : 0;
    } else {
        return count == 2 ? -10 : count == 3 ? -100 : 0;
    }
}

int countDiagUpRight (char board[ROWS][COLS], int player, int row, int col) {
    if (col > 0 && row < 5 && board[(row+1)][(col-1)] == player) return 0; // would otherwise be a duplicate.
    int count = 0;
    while (board[row][col] == player && row >= 0) {
        count++;
        col++;
        row--;
    }
    if (player == AI) {
        return count == 2 ? 10 : count == 3 ? 100 : 0;
    } else {
        return count == 2 ? -10 : count == 3 ? -100 : 0;
    }
}

int scoreboard(char board[ROWS][COLS]) {
    // +5 for each 3-in-a-row by AI (COUNT EACH DIRECTION { VERTICAL, HORIZONTAL, DIAGUPLEFT, DIAGUPRIGHT})
    // -5 for each 3-in-a-row by USER 
    // +2 for 2-in-a-rows, and so on 
    int total = 0;

    for (int row = ROWS-1; row >= 0; row--) {
        for (int col = 0; col < COLS; col++) {
            if (board[row][col] == EMPTY) continue;
            total += countVertical(board, board[row][col], row, col);
            total += countHorizontal(board, board[row][col], row, col);
            total += countDiagUpLeft(board, board[row][col], row, col);
            total += countDiagUpRight(board, board[row][col], row, col);
        }
    }
    return total;
}

int minimax(char board[ROWS][COLS], int depth, int player) {
    int result = canWinNextMove(board, player); // function used for earlier code. Returns the winning col or -1 if not a win. 
    if (result != -1) return player == AI ? 1000 : -1000;

    if (depth == 5) return scoreboard(board);

    int score;
    if (player == AI) {
        int bestScore = INT16_MIN;
        for (int col = 0; col < COLS; col++) {
            if (board[0][col] == EMPTY) {
                int row = nextRow(board, col);
                if (row == -1) continue;
                board[row][col] = AI;
                score = minimax(board, depth+1, USER);
                board[row][col] = EMPTY;
                if (score > bestScore) bestScore = score;
            }
        }
        return bestScore;
    } else {
        int bestScore = INT16_MAX;
        for (int col = 0; col < COLS; col++) {
            if (board[0][col] == EMPTY) {
                int row = nextRow(board, col);
                if (row == -1) continue;
                board[row][col] = USER;
                score = minimax(board, depth+1, AI);
                board[row][col] = EMPTY;
                if (score < bestScore) bestScore = score;
            }
        }
        return bestScore;
    }
}

int getVeteranAIMove(char board[ROWS][COLS]) {
    int bestScore = INT16_MIN;
    int bestMove, score;

    for (int col = 0; col < COLS; col++) {
        if (board[0][col] == EMPTY) {
            int row = nextRow(board, col);
            if (row == -1) continue;
            board[row][col] = AI;
            score = minimax(board, 0, USER);
            board[row][col] = EMPTY;

            if (score > bestScore) {
                bestScore = score;
                bestMove = col;
            }
        }
    }
    return bestMove;
}

/* - game display logic - */
void renderBoard(SDL_Renderer *ren, const char board[ROWS][COLS], Cell winningCells[4], int gameOver) {
    // fill the background
    SDL_SetRenderDrawColor(ren, 0, 0, 0, 255);
    SDL_RenderClear(ren);

    // paint the lines
    SDL_SetRenderDrawColor(ren, 255, 255, 255, 255);
    for (int lineRow = 0; lineRow < ROWS+1; lineRow++) {
        int y = lineRow * 100 + 50;
        SDL_RenderDrawLine(ren, 50, y, 750, y);
    }

    for (int lineCol = 0; lineCol < COLS+1; lineCol++) {
        int x = lineCol * 100 + 50;
        SDL_RenderDrawLine(ren, x, 50, x, 650);
    }

    // add the pieces
    int radius = 40;
    for (int row = 0; row < ROWS; row++) {
        for (int col = 0; col < COLS; col++) {
            int cell = board[row][col];
            if (cell == EMPTY) continue;
            
            int cellX = 50 + col * 100;
            int cellY = 50 + row * 100;
            int centerX = cellX + 50;
            int centerY = cellY + 50;

            if (cell == USER) {
                filledCircleRGBA(ren, centerX, centerY, radius, 255, 0, 0, 255);
            } else {
                filledCircleRGBA(ren, centerX, centerY, radius, 255, 255, 0, 255);
            }
        }
    }

    if (gameOver) {
        for (int i = 0; i < 4; i++) {
            int row = winningCells[i].row;
            int col = winningCells[i].col;

            int centerY = 50 + row * 100 + 50;
            int centerX = 50 + col * 100 + 50;

            for (int r = 42; r < 46; r += 2) {
                aacircleRGBA(ren, centerX, centerY, radius + 4, 255, 255, 0, 150);
            }
        }
        int startX = 50 + winningCells[0].col * 100 + 25;
        int startY = 50 + winningCells[0].row * 100 + 50;
        int endX = 50 + winningCells[3].col * 100 + 75;
        int endY = 50 + winningCells[3].row * 100 + 50;
        thickLineRGBA(ren, startX, startY, endX, endY, 5, 0, 0, 0, 255);
    }

    SDL_Rect reset = { 66, 680, 300, 90 };
    SDL_Rect difficulty = { 433, 680, 300, 90 };

    SDL_SetRenderDrawColor(ren, 255, 0, 0, 222);
    SDL_RenderFillRect(ren, &reset);
    SDL_SetRenderDrawColor(ren, 0, 255, 0, 222);
    SDL_RenderFillRect(ren, &difficulty);

    renderText(ren, font, "Reset", reset.x + 120, reset.y + 30);
    renderText(ren, font, "Difficulty", difficulty.x + 110, difficulty.y + 30);
    renderText(ren, font, "Logan's Connect4!", 310, 10);
 }

void animateDrop(SDL_Renderer *ren, char board[ROWS][COLS], int col, int finalRow, char player, Cell winninwCells[4]) {
    for (int row = 0; row <= finalRow; row++) {
        board[row][col] = player;
        renderBoard(ren, board, winninwCells, 0);
        SDL_RenderPresent(ren);
        SDL_Delay(50);
        board[row][col] = EMPTY;
    }
}

int checkWinV2(char board[ROWS][COLS], char player, Cell out[4]) {
    for (int row = ROWS-1; row >= 0; row--) {
        for (int col = 0; col < COLS; col++) {
            // vertical ALL
            if (row > 2) {
                if (verticalWin(board, player, row, col)) {
                    out[0] = (Cell){row, col};
                    out[1] = (Cell){row - 1, col};
                    out[2] = (Cell){row - 2, col};
                    out[3] = (Cell){row - 3, col};
                    return 1;
                }
                
                if (col < 4) {
                    if (diagonalUpRightWin(board, player, row, col)) {
                        out[0] = (Cell){row, col };
                        out[1] = (Cell){row - 1, col + 1};
                        out[2] = (Cell){row - 2, col + 2};
                        out[3] = (Cell){row - 3, col + 3};
                        return 1;
                    }
                }
            } 
            
            if (col < 4) {
                if (horizontalWin(board, player, row, col)) {
                    out[0] = (Cell){row, col};
                    out[1] = (Cell){row, col + 1};
                    out[2] = (Cell){row, col + 2};
                    out[3] = (Cell){row, col + 3};
                    return 1;
                }
            } 
            
            if (col > 2) {
                if (diagonalUpLeftWin(board, player, row, col)) {
                    out[0] = (Cell){row, col};
                    out[1] = (Cell){row - 1, col - 1};
                    out[2] = (Cell){row - 2, col - 2};
                    out[3] = (Cell){row - 3, col - 3};
                    return 1;
                }
            }
        }
    }

    return 0;
}

int confirmReset() {
    const SDL_MessageBoxButtonData buttons[] = {
        { SDL_MESSAGEBOX_BUTTON_RETURNKEY_DEFAULT, 1, "Yes" },
        { SDL_MESSAGEBOX_BUTTON_ESCAPEKEY_DEFAULT, 0, "No" },
    };

    const SDL_MessageBoxData messageBoxData = {
        SDL_MESSAGEBOX_INFORMATION,
        NULL,
        "Reset Game",
        "Are you sure you want to reset the game?",
        SDL_arraysize(buttons),
        buttons,
        NULL
    };

    int buttonid;
    if (SDL_ShowMessageBox(&messageBoxData, &buttonid) < 0) {
        printf("Error displaying message box: %s\n", SDL_GetError());
        return 0;
    }
    return buttonid == 1;
}

int selectDifficulty() {
    const SDL_MessageBoxButtonData buttons[] = {
        { SDL_MESSAGEBOX_BUTTON_RETURNKEY_DEFAULT, 0, "Recruit" },
        { SDL_MESSAGEBOX_BUTTON_RETURNKEY_DEFAULT, 1, "Novice" },
        { SDL_MESSAGEBOX_BUTTON_RETURNKEY_DEFAULT, 2, "Advanced" },
        { SDL_MESSAGEBOX_BUTTON_RETURNKEY_DEFAULT, 3, "Veteran" }
    };

    const SDL_MessageBoxData messageBoxData = {
        SDL_MESSAGEBOX_INFORMATION,
        NULL,
        "Select Difficulty",
        "Choose your difficulty. Don't worry, you can always come back later.",
        SDL_arraysize(buttons),
        buttons,
        NULL
    };

    int buttonid;
    if (SDL_ShowMessageBox(&messageBoxData, &buttonid) < 0) {
        printf("Error displaying message box: %s\n", SDL_GetError());
        return 0;
    }
    return buttonid;
}

void renderText(SDL_Renderer *ren, TTF_Font *font, const char *text, int x, int y) {
    SDL_Color color = {255, 255, 255, 255};
    SDL_Surface *surf = TTF_RenderText_Blended(font, text, color);
    SDL_Texture *tex = SDL_CreateTextureFromSurface(ren, surf);
    SDL_Rect dst = {x, y, surf->w, surf->h};
    SDL_FreeSurface(surf);
    SDL_RenderCopy(ren, tex, NULL, &dst);
    SDL_DestroyTexture(tex);
}