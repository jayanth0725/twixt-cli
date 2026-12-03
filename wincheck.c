#include "wincheck.h"

static pinType connectedPinFor(pinType player){
    return (player == Red) ? RConnected : BConnected;
}

bool prelimCheck(const GameState *game, pinType player){
    if(player != Red && player != Blue) return false;

    pinType target = connectedPinFor(player);
    bool startConnected = false;
    bool endConnected = false;

    for(int i = 0; i < BOARD_SIZE; i++){
        pinType startCell = (player == Red) ? game->board[0][i] : game->board[i][0];
        pinType endCell = (player == Red) ? game->board[BOARD_SIZE - 1][i] : game->board[i][BOARD_SIZE - 1];

        if(startCell == target) startConnected = true;
        if(endCell == target) endConnected = true;
        if(startConnected && endConnected) return true;
    }

    return false;
}

bool checkPath(const GameState *game, int curr, int curc, bool visited[BOARD_SIZE][BOARD_SIZE], pinType player){
    if(player == Red && curr == BOARD_SIZE - 1) return true;
    if(player == Blue && curc == BOARD_SIZE - 1) return true;

    visited[curr][curc] = true;

    pinType target = connectedPinFor(player);
    int minRow = (player == Red) ? 0 : 1;
    int maxRow = (player == Red) ? BOARD_SIZE - 1 : BOARD_SIZE - 2;
    int minCol = (player == Red) ? 1 : 0;
    int maxCol = (player == Red) ? BOARD_SIZE - 2 : BOARD_SIZE - 1;

    for(int i = 0; i < KNIGHT_MOVE_COUNT; i++){
        int nextR = curr + KNIGHT_MOVES[i][0];
        int nextC = curc + KNIGHT_MOVES[i][1];

        if(nextR >= minRow && nextR <= maxRow && nextC >= minCol && nextC <= maxCol){
            if(!visited[nextR][nextC] && game->board[nextR][nextC] == target){
                if(arePinsConnected(game, curr, curc, nextR, nextC)){
                    if(checkPath(game, nextR, nextC, visited, player)) return true;
                }
            }
        }
    }

    return false;
}

bool winCheck(const GameState *game, pinType player){
    if(!prelimCheck(game, player)) return false;

    pinType target = connectedPinFor(player);
    bool visited[BOARD_SIZE][BOARD_SIZE] = {0};

    for(int i = 0; i < BOARD_SIZE; i++){
        int startR = (player == Red) ? 0 : i;
        int startC = (player == Red) ? i : 0;
        if(game->board[startR][startC] == target){
            if(checkPath(game, startR, startC, visited, player)) return true;
        }
    }

    return false;
}
