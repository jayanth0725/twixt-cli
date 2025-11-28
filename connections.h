#ifndef CONNECTIONS_H
#define CONNECTIONS_H
#include "board.h"

void redAutoLink(char letter, int number, pinType board[24][24]);

void blueAutoLink(char letter, int number, pinType board[24][24]);

int crossLink(char letter, int number, pinType board[24][24]);

#endif