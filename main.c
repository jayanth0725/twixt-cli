#include <stdbool.h>
#include <stdio.h>
#include "board.h"
#include "connections.h"
#include "wincheck.h"

//To make the program, type 'make' and to run the program type './twixt'. To clean up the objects created type 'make clean'
//Please use dark mode in VS Code to properly see the pin colours

static void printHelp(void){
    printf("Commands:\n");
    printf("  <Letter><Number>  Place a pin (e.g. B1 or b1)\n");
    printf("  links             List all active links\n");
    printf("  board             Reprint the board\n");
    printf("  help              Show this command list\n");
    printf("  resign            Resign the game\n");
    printf("  quit              Exit without declaring a winner\n");
}

int main(void){
    GameState game;
    initGame(&game);

    int number = 0;
    char letter = '\0';
    bool running = true;
    bool showBoard = true;

    printf("INSTRUCTIONS: Enter pin coordinates as '<Letter><Number>' (e.g. B1 or b1), or type 'help' for commands.\n");
    printf("1. Player Red starts the game. Each player must place their pin only in an empty position.\n");
    printf("2. If two pins of the same player are a knight's move apart, and there aren't any other links crossing their path, they are automatically linked.\n");
    printf("3. Only Player Red can place their pins in the first and last row. Similarly, only Player Blue can place their pins in the first and last column.\n");
    printf("4. The first player to make a continuous, unbroken chain of links connecting both ends of their exclusive borders wins!\n\n");

    while(running){
        pinType player = currentPlayer(&game);
        const char *playerName = (player == Red) ? "Red" : "Blue";

        if(showBoard){
            printBoard(&game);
            showBoard = false;
        }

        printf("Player %s's turn: ", playerName);

        switch(readInput(&letter, &number, &game)){
            case ACTION_MOVE:
                autoLink(&game, letter, number, player);
                if(winCheck(&game, player)){
                    printBoard(&game);
                    printf("\nPlayer %s wins! Game over\n\n", playerName);
                    running = false;
                    break;
                }
                game.turn++;
                showBoard = true;
                break;

            case ACTION_LINKS:
                printLinks(&game);
                break;

            case ACTION_BOARD:
                showBoard = true;
                break;

            case ACTION_HELP:
                printHelp();
                break;

            case ACTION_RESIGN: {
                const char *winner = (player == Red) ? "Blue" : "Red";
                printBoard(&game);
                printf("\nPlayer %s resigned. Player %s wins!\n\n", playerName, winner);
                running = false;
                break;
            }

            case ACTION_QUIT:
                printf("\nGame ended.\n");
                running = false;
                break;

            case ACTION_EOF:
                printf("\nInput ended. Exiting game.\n");
                running = false;
                break;
        }
    }

    return 0;
}
