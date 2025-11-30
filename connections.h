#ifndef CONNECTIONS_H
#define CONNECTIONS_H
#include "board.h"

typedef struct Point{
    short x;
    short y;
}Point;

short arePinsConnected(short row1, short col1, short row2, short col2, pinType board[24][24]);

short check(short row1, short col1, short rowDiff1, short colDiff1, short rowDiff2, short colDiff2, pinType board[24][24]);

short crossLink(short row1, short col1, short row2, short col2, pinType board[24][24]);

void AutoLink(char letter, short number, pinType board[24][24], pinType player);

#endif