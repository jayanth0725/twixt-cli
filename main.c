#include <stdio.h>
#include <string.h>
#include "board.h"
#include "connections.h"
#include "wincheck.h"

//To make the program, type 'make' and to run the program type './twixt'. To clean up the objects created type 'make clean'
//Please use dark mode in VS Code to properly see the pin colours

int main(void){
    pinType board[24][24] = {0};
    short count=0,number=0;
    char letter='\0',cont='y';
    printf("INSTRUCTIONS: Please enter the input for placing pins as '<Letter><Number>'. Ex: Type B1 to place a pin at column B, row 1.\n");
    printf("1. Player Red starts the game. Each player must place their pin only in an empty position.\n");
    printf("2. If two pins of the same player are a knight's move apart, and there aren't any other links crossing their path, they are automatically linked.\n");
    printf("3. Only Player Red can place their pins in the first and last row. Similarly, only Player Blue can place their pins in the first and last column.\n");
    printf("4. The first player to make a continuous, unbroken chain of links connecting both ends of their exclusive borders wins!\n\n");

    while(cont=='y'){
        printBoard(board);

        if(count%2==0) printf("Player Red's turn: ");
        else printf("Player Blue's turn: ");

        if(!validPos(&letter,&number,count,board)){
            printf("\nInput ended. Exiting game.\n");
            break;
        }

        if(count%2==0){
            AutoLink(letter,number,board,Red);
            if(winCheck(board,Red)){
                printBoard(board);
                printf("\nPlayer Red wins! Game over\n\n");
                break;
            }
        }
        else{
            AutoLink(letter,number,board,Blue);
            if(winCheck(board,Blue)){
                printBoard(board);
                printf("\nPlayer Blue wins! Game over\n\n");
                break;
            }
        }

        count++;
        printf("Continue?(y/N) ");
        while(1){
            char line[64];
            if(fgets(line,sizeof(line),stdin)==NULL){
                printf("\nInput ended. Exiting game.\n");
                cont='\0';
                break;
            }
            if(strchr(line,'\n')==NULL){
                int ch;
                while((ch=getchar())!='\n' && ch!=EOF);
            }
            char choice='\0',extra='\0';
            if(sscanf(line," %c %c",&choice,&extra)==1 && (choice=='y' || choice=='N')){
                cont=choice;
                break;
            }
            printf("Invalid input! Please enter only 'y' or 'N': ");
        }
    }

    if(cont=='N'){
        printBoard(board);
        if(count%2==0) printf("\nPlayer Red resigned. Player Blue wins!\n\n");
        else printf("\nPlayer Blue resigned. Player Red wins!\n\n");
    }

    return 0;
}
