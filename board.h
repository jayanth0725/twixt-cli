#ifndef BOARD_H
#define BOARD_H

typedef enum { Unused, Red, Blue, RConnected, BConnected } pinType;

void printBoard(pinType board[24][24]);

int validPos(char* letter, short* number, short count, pinType board[24][24]);

#endif
