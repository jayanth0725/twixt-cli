#ifndef WINCHECK_H
#define WINCHECK_H
#include "board.h"
#include "connections.h"

short prelimCheck(pinType board[24][24], pinType player);

short checkRedPath(pinType board[24][24], short curr, short curc, short visited[24][24]);

short redWin(pinType board[24][24]);

short checkBluePath(pinType board[24][24], short curr, short curc, short visited[24][24]);

short blueWin(pinType board[24][24]);

#endif