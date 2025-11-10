#include <stdio.h>
#include <stdlib.h>

int main(){
    typedef enum pinType { Unused, Red, Blue} pinType;
    enum pinType board[22][22]={};
    board[1][2]=1;
    board[1][3]=2;
    int chr=65;
    printf("    ");
    for(int k=0;k<22;k++){
        printf("%c  ",chr+k);
        if(k==0) printf("   ");
        if(k==20) printf("   ");
    } 
    printf("\n\n");
    int num=0;
    for(int i=0;i<22;i++){
        if(i==1 || i==21) printf("        \033[1;31m--------------------------------------------------------------\033[0m\n");
        if(num<10) printf("%d   ",num++);
        else if(num>9) printf("%d  ",num++);
        if(i==0 || i==21) printf("   ");
        for(int j=0;j<22;j++){
            if((i==0 && j==0) || (i==21 && j==0)){
                printf("   ");
                continue;
            } 
            if((i==0 && j==21) || (i==21 && j==21)) continue;
            if(board[i][j]==Unused) printf("*  ");
            if(board[i][j]==Red) printf("\033[1;31m*  \033[0m");
            if(board[i][j]==Blue) printf("\x1b[1m\x1b[34m*  \x1b[0m");
            if((i!=0 && i!=21) && (j==0 || j==20)) printf("\x1b[1m\x1b[34m|\x1b[0m  ");
        }
        printf("\n");
    }
    return 0;
} 


