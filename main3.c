#include <stdio.h>
#include <stdlib.h>
#include "board.h"
#include "connections.h"

// Try to modularise the code in this one

int main(){
    pinType board[24][24]={};
    int count=0,number;
    char letter,cont='y';
    while(cont=='y'){
        printBoard(board);

        if(count%2==0) printf("Player Red's turn: ");
        if(count%2) printf("Player Blue's turn: ");

        validPos(&letter,&number,count,board);

        if(count%2==0) redAutoLink(letter,number,board);
            
        if(count%2) blueAutoLink(letter,number,board);

        count++;
        printf("Continue?(y/N) ");
        scanf(" %c",&cont);
    }

    if(cont=='N') printBoard(board);
    
    return 0;
} 


