#include <stdio.h>
#include <stdlib.h>
#include "board.h"
#include "connections.h"
#include "wincheck.h"

//To make the program, type 'make' and to run the program type './twixt'. To clean up the objects created type 'make clean'
//Please use dark mode in VS Code to properly see the pin colours

int main(){
    pinType board[24][24]={};
    short count=0,number;
    char letter,cont='y';
    printf("INSTRUCTIONS: Please enter the input for placing pins as '<Letter><Number>'. Ex: Type B1 to place pin at 1st row and Bth column.\n");
    printf("1. Player Red starts the game. Each player must place their pin only in an empty position.\n");
    printf("2. If two pins of same player are a knight's move apart, and there aren't any other links crossing their path, they are automatically linked.\n");
    printf("3. Only Player Red can place his pins in the first and last row. Similarly, only Player Blue can place his pins in the first and last column.\n");
    printf("4. The first player to make a continuous, unbroken chain of links connecting both ends of their exclusive borders wins!\n\n");

    while(cont=='y'){
        printBoard(board);

        if(count%2==0) printf("Player Red's turn: ");
        if(count%2) printf("Player Blue's turn: ");

        validPos(&letter,&number,count,board);

        if(count%2==0){
            AutoLink(letter,number,board,Red);
            if(winCheck(board,Red)){
                printBoard(board);
                printf("\nPlayer Red wins! Game over\n\n");
                break;
            } 
        }
            
        if(count%2){
            AutoLink(letter,number,board,Blue);
            if(winCheck(board,Blue)){
                printBoard(board);
                printf("\nPlayer Blue wins! Game over\n\n");
                break;
            } 
        }

        count++;
        printf("Continue?(y/N) ");
        scanf(" %c",&cont);
        if(cont!='y' && cont!='N'){
            printf("Invalid input! Please enter only 'y' or 'N': ");
            short c;
            while ((c = getchar()) != '\n' && c != EOF);
            scanf(" %c",&cont);
        }
    }

    if(cont=='N') printBoard(board);

    if(cont=='N' && (count-1)%2==0) printf("\nPlayer Red resigned. Player Blue wins!\n\n");
    
    if(cont=='N' && (count-1)%2) printf("\nPlayer Blue resigned. Player Red wins!\n\n");    

    return 0;
} 


