#ifndef CONNECTIONS_H
#define CONNECTIONS_H
#include "board.h"

short arePinsConnected(short row1, short col1, short row2, short col2);

short crossLink(short row1, short col1, short row2, short col2);

void AutoLink(char letter, short number, pinType board[24][24], pinType player);

#endif
