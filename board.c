#include <ctype.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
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


int validPos(char* letter, short* number, short count, pinType board[24][24]){
    char buf[64];

    while(1){
        if(fgets(buf,sizeof(buf),stdin)==NULL){
            return 0;
        }
        if(strchr(buf,'\n')==NULL){
            int ch;
            while((ch=getchar())!='\n' && ch!=EOF);
        }

        const char* p=buf;
        while(*p==' ' || *p=='\t'){
            p++;
        }

        char colChar=*p;
        if(colChar<'A' || colChar>'X'){
            printf("Invalid input! Please enter only capital letter and number from 0 to 23: ");
            continue;
        }
        p++;

        if(!isdigit((unsigned char)*p)){
            printf("Invalid input! Please enter only capital letter and number from 0 to 23: ");
            continue;
        }

        errno=0;
        char* endptr=NULL;
        long rowVal=strtol(p,&endptr,10);
        const char* trail=endptr;
        while(*trail==' ' || *trail=='\t' || *trail=='\r' || *trail=='\n'){
            trail++;
        }
        if(errno==ERANGE || endptr==p || *trail!='\0' || rowVal<0 || rowVal>23){
            printf("Invalid input! Please enter only capital letter and number from 0 to 23: ");
            continue;
        }

        *letter=colChar;
        *number=(short)rowVal;

        if((*letter=='A' || *letter=='X') && (*number==0 || *number==23)){
            printf("Invalid pin position. Please enter a different pin position: ");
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
            return 1;
        }

        printf("Pin %c%d has already been used! Please enter a different pin position: ",*letter,*number);
    }
}


