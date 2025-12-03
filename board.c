#include <stdio.h>
#include <stdlib.h>
#include "board.h"

void printBoard(pinType board[24][24]){

    short num,chr;
    chr=65;
    printf("    ");

    for(short k=0;k<24;k++){
        printf("%c  ",chr+k);
        if(k==0) printf("   ");
        if(k==22) printf("   ");
    } 
    printf("\n\n");
    num=0;

    for(short i=0;i<24;i++){
        if(i==1 || i==23) printf("        \033[1;31m____________________________________________________________________\033[0m\n");
        if(num<10) printf("%d   ",num++);
        else if(num>9) printf("%d  ",num++);
        if(i==0 || i==23) printf("   ");

        for(short j=0;j<24;j++){

            if((i==0 && j==0) || (i==23 && j==0)){
                printf("   ");
                continue;
            } 

            if((i==0 && j==23) || (i==23 && j==23)) continue;
            if(board[i][j]==Unused) printf("*  ");
            if(board[i][j]==Red) printf("\033[1;31m*  \033[0m");
            if(board[i][j]==Blue) printf("\x1b[1m\x1b[34m*  \x1b[0m");
            if(board[i][j]==RConnected) printf("\033[1;31mR  \033[0m");
            if(board[i][j]==BConnected) printf("\x1b[1m\x1b[34mB  \x1b[0m");
            if((i!=0 && i!=23) && (j==0 || j==22)) printf("\x1b[1m\x1b[34m|\x1b[0m  ");

        }
        printf("\n");
    }
    return;
} 


void validPos(char* letter, short* number, short count, pinType board[24][24]){

    short valid=0;
    while(!valid){
        *number=-1;
        scanf(" %c%hd",letter,number);
        short c;
        while ((c = getchar()) != '\n' && c != EOF);

        if(*letter<'A' || *letter>'X' || *number==-1){
            printf("Invalid input! Please enter only capital letter and number from 0 to 23: ");
            continue;
        }

        if((*letter=='A' && *number==0) || (*letter=='X' && *number==0) || (*letter=='A' && *number==23) || (*letter=='X' && *number==23)){
            printf("Invalid pin postion. Please enter a different pin position: ");
            continue;
        }

        if(count%2==0 && (*letter=='A' || *letter=='X')){
            printf("Red Player's pins cannot be placed in this column. Please enter a different pin position: ");
            continue;
        }

        if(count%2 && (*number==0 || *number==23)){
            printf("Blue Player's pins cannot be placed in this row. Please enter a different pin position: ");
            continue;
        }  

        if(board[*number][*letter-'A']==Unused){
            return;
        }
        
        else printf("Pin %c%d has already been used! Please enter different pin position: ",*letter,*number);
    } 
    return;
}


