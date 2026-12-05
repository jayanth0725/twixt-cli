#include <stdio.h>
#include "connections.h"

const int KNIGHT_MOVES[KNIGHT_MOVE_COUNT][2] = {
    {-1, -2}, {-2, -1}, {-2, 1}, {-1, 2},
    { 1, -2}, { 2, -1}, { 2, 1}, { 1, 2}
};

static int orient(int ax, int ay, int bx, int by, int cx, int cy){
    return (bx - ax) * (cy - ay) - (by - ay) * (cx - ax);
}

static bool segmentsCross(int r1, int c1, int r2, int c2, int r3, int c3, int r4, int c4){
    int o1 = orient(r1, c1, r2, c2, r3, c3);
    int o2 = orient(r1, c1, r2, c2, r4, c4);
    int o3 = orient(r3, c3, r4, c4, r1, c1);
    int o4 = orient(r3, c3, r4, c4, r2, c2);
    return (o1 * o2 < 0) && (o3 * o4 < 0);
}

bool arePinsConnected(const GameState *game, int row1, int col1, int row2, int col2){
    if(row1 < 0 || row1 >= BOARD_SIZE || col1 < 0 || col1 >= BOARD_SIZE) return false;
    if(row2 < 0 || row2 >= BOARD_SIZE || col2 < 0 || col2 >= BOARD_SIZE) return false;

    int dr = row2 - row1;
    int dc = col2 - col1;
    for(int i = 0; i < KNIGHT_MOVE_COUNT; i++){
        if(dr == KNIGHT_MOVES[i][0] && dc == KNIGHT_MOVES[i][1]){
            return (game->adj[row1][col1] & (1u << i)) != 0;
        }
    }
    return false;
}

bool crossLink(const GameState *game, int row1, int col1, int row2, int col2){
    int minR = (row1 < row2 ? row1 : row2) - 2;
    int maxR = (row1 > row2 ? row1 : row2) + 2;
    int minC = (col1 < col2 ? col1 : col2) - 2;
    int maxC = (col1 > col2 ? col1 : col2) + 2;

    if(minR < 0) minR = 0;
    if(maxR >= BOARD_SIZE) maxR = BOARD_SIZE - 1;
    if(minC < 0) minC = 0;
    if(maxC >= BOARD_SIZE) maxC = BOARD_SIZE - 1;

    for(int r = minR; r <= maxR; r++){
        for(int c = minC; c <= maxC; c++){
            if(game->adj[r][c] == 0) continue;
            for(int k = 0; k < KNIGHT_MOVE_COUNT; k++){
                if(game->adj[r][c] & (1u << k)){
                    int nr = r + KNIGHT_MOVES[k][0];
                    int nc = c + KNIGHT_MOVES[k][1];
                    if(segmentsCross(row1, col1, row2, col2, r, c, nr, nc)){
                        return true;
                    }
                }
            }
        }
    }
    return false;
}

void autoLink(GameState *game, char letter, int number, pinType player){
    int col = letter - 'A';
    pinType pinColour = (player == Red) ? Red : Blue;
    pinType connectionColour = (player == Red) ? RConnected : BConnected;

    int minRow = (player == Red) ? 0 : 1;
    int maxRow = (player == Red) ? BOARD_SIZE - 1 : BOARD_SIZE - 2;
    int minCol = (player == Red) ? 1 : 0;
    int maxCol = (player == Red) ? BOARD_SIZE - 2 : BOARD_SIZE - 1;

    for(int i = 0; i < KNIGHT_MOVE_COUNT; i++){
        int nextRow = number + KNIGHT_MOVES[i][0];
        int nextCol = col + KNIGHT_MOVES[i][1];
        if(nextRow >= minRow && nextRow <= maxRow && nextCol >= minCol && nextCol <= maxCol){
            if((game->board[nextRow][nextCol] == pinColour || game->board[nextRow][nextCol] == connectionColour) &&
               !crossLink(game, number, col, nextRow, nextCol)){
                game->board[nextRow][nextCol] = connectionColour;
                game->board[number][col] = connectionColour;
                game->adj[number][col] |= (uint8_t)(1u << i);
                game->adj[nextRow][nextCol] |= (uint8_t)(1u << (KNIGHT_MOVE_COUNT - 1 - i));
                printf("Pin %c%d auto-linked to pin %c%d\n", letter, number, 'A' + nextCol, nextRow);
            }
        }
    }

    if(game->board[number][col] == Unused){
        game->board[number][col] = pinColour;
    }
}

static void printPlayerLinks(const GameState *game, pinType connectedPin, const char *label){
    int count = 0;
    printf("  %-5s ", label);
    for(int r = 0; r < BOARD_SIZE; r++){
        for(int c = 0; c < BOARD_SIZE; c++){
            if(game->board[r][c] != connectedPin || game->adj[r][c] == 0) continue;
            for(int k = KNIGHT_MOVE_COUNT / 2; k < KNIGHT_MOVE_COUNT; k++){
                if(game->adj[r][c] & (1u << k)){
                    int nr = r + KNIGHT_MOVES[k][0];
                    int nc = c + KNIGHT_MOVES[k][1];
                    if(count > 0) printf(", ");
                    printf("%c%d-%c%d", 'A' + c, r, 'A' + nc, nr);
                    count++;
                }
            }
        }
    }
    if(count == 0) printf("(none)");
    printf("\n");
}

void printLinks(const GameState *game){
    bool hasAny = false;
    for(int r = 0; r < BOARD_SIZE && !hasAny; r++){
        for(int c = 0; c < BOARD_SIZE; c++){
            if(game->adj[r][c] != 0){
                hasAny = true;
                break;
            }
        }
    }

    if(!hasAny){
        printf("No active links yet.\n");
        return;
    }

    printf("Active links:\n");
    printPlayerLinks(game, RConnected, "Red:");
    printPlayerLinks(game, BConnected, "Blue:");
}
