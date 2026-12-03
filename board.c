#include <ctype.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "board.h"

#define COLOR_RESET "\033[0m"
#define COLOR_RED   "\033[1;31m"
#define COLOR_BLUE  "\033[1;34m"

void initGame(GameState *game){
    memset(game, 0, sizeof(*game));
}

void printBoard(const GameState *game){
    printf("    ");

    for(int k = 0; k < BOARD_SIZE; k++){
        printf("%c  ", 'A' + k);
        if(k == 0) printf("   ");
        if(k == BOARD_SIZE - 2) printf("   ");
    }
    printf("\n\n");

    for(int i = 0; i < BOARD_SIZE; i++){
        if(i == 1 || i == BOARD_SIZE - 1){
            printf("        " COLOR_RED "____________________________________________________________________" COLOR_RESET "\n");
        }
        if(i < 10) printf("%d   ", i);
        else printf("%d  ", i);
        if(i == 0 || i == BOARD_SIZE - 1) printf("   ");

        for(int j = 0; j < BOARD_SIZE; j++){
            if((i == 0 && j == 0) || (i == BOARD_SIZE - 1 && j == 0)){
                printf("   ");
                continue;
            }
            if((i == 0 && j == BOARD_SIZE - 1) || (i == BOARD_SIZE - 1 && j == BOARD_SIZE - 1)){
                continue;
            }

            switch(game->board[i][j]){
                case Unused:     printf("*  "); break;
                case Red:        printf(COLOR_RED "*  " COLOR_RESET); break;
                case Blue:       printf(COLOR_BLUE "*  " COLOR_RESET); break;
                case RConnected: printf(COLOR_RED "R  " COLOR_RESET); break;
                case BConnected: printf(COLOR_BLUE "B  " COLOR_RESET); break;
            }

            if((i != 0 && i != BOARD_SIZE - 1) && (j == 0 || j == BOARD_SIZE - 2)){
                printf(COLOR_BLUE "|" COLOR_RESET "  ");
            }
        }
        printf("\n");
    }
}

bool validPos(char *letter, int *number, const GameState *game){
    char buf[64];
    pinType player = currentPlayer(game);

    while(1){
        if(fgets(buf, sizeof(buf), stdin) == NULL){
            return false;
        }
        if(strchr(buf, '\n') == NULL){
            int ch;
            while((ch = getchar()) != '\n' && ch != EOF);
        }

        const char *p = buf;
        while(*p == ' ' || *p == '\t'){
            p++;
        }

        char colChar = *p;
        if(colChar < 'A' || colChar > 'A' + BOARD_SIZE - 1){
            printf("Invalid input! Please enter only capital letter and number from 0 to %d: ", BOARD_SIZE - 1);
            continue;
        }
        p++;

        if(!isdigit((unsigned char)*p)){
            printf("Invalid input! Please enter only capital letter and number from 0 to %d: ", BOARD_SIZE - 1);
            continue;
        }

        errno = 0;
        char *endptr = NULL;
        long rowVal = strtol(p, &endptr, 10);
        const char *trail = endptr;
        while(*trail == ' ' || *trail == '\t' || *trail == '\r' || *trail == '\n'){
            trail++;
        }
        if(errno == ERANGE || endptr == p || *trail != '\0' || rowVal < 0 || rowVal > BOARD_SIZE - 1){
            printf("Invalid input! Please enter only capital letter and number from 0 to %d: ", BOARD_SIZE - 1);
            continue;
        }

        *letter = colChar;
        *number = (int)rowVal;

        bool isEdgeCol = (*letter == 'A' || *letter == 'A' + BOARD_SIZE - 1);
        bool isEdgeRow = (*number == 0 || *number == BOARD_SIZE - 1);

        if(isEdgeCol && isEdgeRow){
            printf("Invalid pin position. Please enter a different pin position: ");
            continue;
        }

        if(player == Red && isEdgeCol){
            printf("Red Player's pins cannot be placed in this column. Please enter a different pin position: ");
            continue;
        }

        if(player == Blue && isEdgeRow){
            printf("Blue Player's pins cannot be placed in this row. Please enter a different pin position: ");
            continue;
        }

        if(game->board[*number][*letter - 'A'] == Unused){
            return true;
        }

        printf("Pin %c%d has already been used! Please enter a different pin position: ", *letter, *number);
    }
}
