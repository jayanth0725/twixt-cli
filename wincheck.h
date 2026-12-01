#ifndef WINCHECK_H
#define WINCHECK_H
#include "board.h"
#include "connections.h"

short prelimCheck(pinType board[24][24], pinType player);

short checkPath(pinType board[24][24], short curr, short curc, short visited[24][24], pinType player);

short winCheck(pinType board[24][24], pinType player);

#endif
