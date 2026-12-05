#ifndef CONNECTIONS_H
#define CONNECTIONS_H

#include <stdbool.h>
#include "board.h"

#define KNIGHT_MOVE_COUNT 8

/* Opposite directions are paired at indices i and (KNIGHT_MOVE_COUNT - 1 - i). */
extern const int KNIGHT_MOVES[KNIGHT_MOVE_COUNT][2];

bool arePinsConnected(const GameState *game, int row1, int col1, int row2, int col2);

bool crossLink(const GameState *game, int row1, int col1, int row2, int col2);

void autoLink(GameState *game, char letter, int number, pinType player);

void printLinks(const GameState *game);

#endif
