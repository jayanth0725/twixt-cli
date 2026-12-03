#include <stdio.h>
#include <string.h>
#include "board.h"
#include "connections.h"
#include "wincheck.h"

//To make the program, type 'make' and to run the program type './twixt'. To clean up the objects created type 'make clean'
//Please use dark mode in VS Code to properly see the pin colours

int main(void){
    GameState game;
    initGame(&game);

    int number = 0;
    char letter = '\0', cont = 'y';

    printf("INSTRUCTIONS: Please enter the input for placing pins as '<Letter><Number>'. Ex: Type B1 to place a pin at column B, row 1.\n");
    printf("1. Player Red starts the game. Each player must place their pin only in an empty position.\n");
    printf("2. If two pins of the same player are a knight's move apart, and there aren't any other links crossing their path, they are automatically linked.\n");
    printf("3. Only Player Red can place their pins in the first and last row. Similarly, only Player Blue can place their pins in the first and last column.\n");
    printf("4. The first player to make a continuous, unbroken chain of links connecting both ends of their exclusive borders wins!\n\n");

    while(cont == 'y'){
        pinType player = currentPlayer(&game);
        const char *playerName = (player == Red) ? "Red" : "Blue";

        printBoard(&game);
        printf("Player %s's turn: ", playerName);

        if(!validPos(&letter, &number, &game)){
            printf("\nInput ended. Exiting game.\n");
            break;
        }

        autoLink(&game, letter, number, player);
        if(winCheck(&game, player)){
            printBoard(&game);
            printf("\nPlayer %s wins! Game over\n\n", playerName);
            break;
        }

        game.turn++;
        printf("Continue?(y/N) ");
        while(1){
            char line[64];
            if(fgets(line, sizeof(line), stdin) == NULL){
                printf("\nInput ended. Exiting game.\n");
                cont = '\0';
                break;
            }
            if(strchr(line, '\n') == NULL){
                int ch;
                while((ch = getchar()) != '\n' && ch != EOF);
            }
            char choice = '\0', extra = '\0';
            if(sscanf(line, " %c %c", &choice, &extra) == 1 && (choice == 'y' || choice == 'N')){
                cont = choice;
                break;
            }
            printf("Invalid input! Please enter only 'y' or 'N': ");
        }
    }

    if(cont == 'N'){
        pinType resigning = currentPlayer(&game);
        const char *loser = (resigning == Red) ? "Red" : "Blue";
        const char *winner = (resigning == Red) ? "Blue" : "Red";
        printBoard(&game);
        printf("\nPlayer %s resigned. Player %s wins!\n\n", loser, winner);
    }

    return 0;
}
