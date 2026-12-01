#include <stdint.h>
#include <stdio.h>
#include "connections.h"

/* Bit i in adj[r][c] indicates a link from (r, c) along moves[i].
 * moves[7 - i] is always the exact opposite direction -moves[i]. */
static uint8_t adj[24][24] = {0};

static const short moves[8][2] = {
    {-1, -2}, {-2, -1}, {-2, 1}, {-1, 2},
    { 1, -2}, { 2, -1}, { 2, 1}, { 1, 2}
};

static int orient(int ax, int ay, int bx, int by, int cx, int cy){
    return (bx - ax) * (cy - ay) - (by - ay) * (cx - ax);
}

static int segmentsCross(int r1, int c1, int r2, int c2, int r3, int c3, int r4, int c4){
    int o1 = orient(r1, c1, r2, c2, r3, c3);
    int o2 = orient(r1, c1, r2, c2, r4, c4);
    int o3 = orient(r3, c3, r4, c4, r1, c1);
    int o4 = orient(r3, c3, r4, c4, r2, c2);
    return (o1 * o2 < 0) && (o3 * o4 < 0);
}

short arePinsConnected(short row1, short col1, short row2, short col2){
    if(row1 < 0 || row1 >= 24 || col1 < 0 || col1 >= 24) return 0;
    if(row2 < 0 || row2 >= 24 || col2 < 0 || col2 >= 24) return 0;

    short dr = row2 - row1;
    short dc = col2 - col1;
    for(short i = 0; i < 8; i++){
        if(dr == moves[i][0] && dc == moves[i][1]){
            return (adj[row1][col1] & (1u << i)) != 0;
        }
    }
    return 0;
}

short crossLink(short row1, short col1, short row2, short col2){
    int minR = (row1 < row2 ? row1 : row2) - 2;
    int maxR = (row1 > row2 ? row1 : row2) + 2;
    int minC = (col1 < col2 ? col1 : col2) - 2;
    int maxC = (col1 > col2 ? col1 : col2) + 2;

    if(minR < 0) minR = 0;
    if(maxR > 23) maxR = 23;
    if(minC < 0) minC = 0;
    if(maxC > 23) maxC = 23;

    for(int r = minR; r <= maxR; r++){
        for(int c = minC; c <= maxC; c++){
            if(adj[r][c] == 0) continue;
            for(int k = 0; k < 8; k++){
                if(adj[r][c] & (1u << k)){
                    int nr = r + moves[k][0];
                    int nc = c + moves[k][1];
                    if(segmentsCross(row1, col1, row2, col2, r, c, nr, nc)){
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

void AutoLink(char letter, short number, pinType board[24][24], pinType player){
    short col = (short)(letter - 'A');
    pinType pinColour = (player == Red) ? Red : Blue;
    pinType connectionColour = (player == Red) ? RConnected : BConnected;

    short minRow = (player == Red) ? 0 : 1;
    short maxRow = (player == Red) ? 23 : 22;
    short minCol = (player == Red) ? 1 : 0;
    short maxCol = (player == Red) ? 22 : 23;

    for(short i = 0; i < 8; i++){
        short nextRow = number + moves[i][0];
        short nextCol = col + moves[i][1];
        if(nextRow >= minRow && nextRow <= maxRow && nextCol >= minCol && nextCol <= maxCol){
            if((board[nextRow][nextCol] == pinColour || board[nextRow][nextCol] == connectionColour) &&
               !crossLink(number, col, nextRow, nextCol)){
                board[nextRow][nextCol] = connectionColour;
                board[number][col] = connectionColour;
                adj[number][col] |= (uint8_t)(1u << i);
                adj[nextRow][nextCol] |= (uint8_t)(1u << (7 - i));
                printf("Pin %c%d auto-linked to pin %c%d\n", letter, number, 'A' + nextCol, nextRow);
            }
        }
    }

    if(board[number][col] == Unused){
        board[number][col] = pinColour;
    }
}
