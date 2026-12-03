#ifndef BOARD_H
#define BOARD_H

#include <stdbool.h>
#include <stdint.h>

#define BOARD_SIZE 24

typedef enum { Unused, Red, Blue, RConnected, BConnected } pinType;

typedef struct {
    pinType board[BOARD_SIZE][BOARD_SIZE];
    uint8_t adj[BOARD_SIZE][BOARD_SIZE];
    int turn;
} GameState;

static inline pinType currentPlayer(const GameState *game){
    return (game->turn % 2 == 0) ? Red : Blue;
}

void initGame(GameState *game);

void printBoard(const GameState *game);

bool validPos(char *letter, int *number, const GameState *game);

#endif
