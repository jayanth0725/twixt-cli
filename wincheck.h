#ifndef WINCHECK_H
#define WINCHECK_H
#include "board.h"

int prelimCheck(pinType board[24][24], pinType player);

int checkRedPath(pinType board[24][24], int curr, int curc, int visited[24][24]);

int redWin(pinType board[24][24]);

int checkBluePath(pinType board[24][24], int curr, int curc, int visited[24][24]);

int blueWin(pinType board[24][24]);

#endif