#ifndef WINCHECK_H
#define WINCHECK_H

#include <stdbool.h>
#include "board.h"
#include "connections.h"

bool prelimCheck(const GameState *game, pinType player);

bool checkPath(const GameState *game, int curr, int curc, bool visited[BOARD_SIZE][BOARD_SIZE], pinType player);

bool winCheck(const GameState *game, pinType player);

#endif
