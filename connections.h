#ifndef CONNECTIONS_H
#define CONNECTIONS_H
#include "board.h"

int arePinsConnected(int row1, int col1, int row2, int col2, pinType board[24][24]);

int check(int row1, int col1, int rowDiff1, int colDiff1, int rowDiff2, int colDiff2, pinType board[24][24]);

int crossLink(int row1, int col1, int row2, int col2, pinType board[24][24]);

void AutoLink(char letter, int number, pinType board[24][24], pinType player);

#endif