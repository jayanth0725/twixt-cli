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

static bool eqIgnoreCase(const char *a, const char *b){
    while(*a && *b){
        if(tolower((unsigned char)*a) != tolower((unsigned char)*b)){
            return false;
        }
        a++;
        b++;
    }
    return *a == *b;
}

InputAction readInput(char *letter, int *number, const GameState *game){
    char buf[64];
    pinType player = currentPlayer(game);

    while(1){
        if(fgets(buf, sizeof(buf), stdin) == NULL){
            return ACTION_EOF;
        }
        if(strchr(buf, '\n') == NULL){
            int ch;
            while((ch = getchar()) != '\n' && ch != EOF);
        }

        char *start = buf;
        while(*start == ' ' || *start == '\t' || *start == '\r' || *start == '\n'){
            start++;
        }

        size_t len = strlen(start);
        while(len > 0 && (start[len - 1] == ' ' || start[len - 1] == '\t' ||
                          start[len - 1] == '\r' || start[len - 1] == '\n')){
            start[--len] = '\0';
        }

        if(len == 0){
            printf("Please enter a coordinate (e.g. B1) or 'help': ");
            continue;
        }

        if(eqIgnoreCase(start, "resign")) return ACTION_RESIGN;
        if(eqIgnoreCase(start, "links"))  return ACTION_LINKS;
        if(eqIgnoreCase(start, "board"))  return ACTION_BOARD;
        if(eqIgnoreCase(start, "help") || strcmp(start, "?") == 0) return ACTION_HELP;
        if(eqIgnoreCase(start, "quit") || eqIgnoreCase(start, "exit")) return ACTION_QUIT;

        char colChar = (char)toupper((unsigned char)start[0]);
        if(colChar < 'A' || colChar > 'A' + BOARD_SIZE - 1 || !isdigit((unsigned char)start[1])){
            printf("Invalid input! Enter a coordinate (A0-X23) or 'help': ");
            continue;
        }

        errno = 0;
        char *endptr = NULL;
        long rowVal = strtol(start + 1, &endptr, 10);
        if(errno == ERANGE || endptr == start + 1 || *endptr != '\0' || rowVal < 0 || rowVal > BOARD_SIZE - 1){
            printf("Invalid input! Enter a coordinate (A0-X23) or 'help': ");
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
            return ACTION_MOVE;
        }

        printf("Pin %c%d has already been used! Please enter a different pin position: ", *letter, *number);
    }
}
