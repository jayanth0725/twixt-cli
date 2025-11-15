#ifndef BOARD_H
#define BOARD_H

typedef enum { Unused, Red, Blue, RConnected, BConnected} pinType;

void printBoard(pinType board[24][24]);

void validPos(char* letter, int* number, int count, pinType board[24][24]);

#endif