#include <stdio.h>
#include <stdlib.h>
#include "connections.h"

int arePinsConnected(int row1, int col1, int row2, int col2, pinType board[24][24]) {
    if((board[row1][col1]==RConnected && board[row2][col2]==RConnected) || (board[row1][col1]==BConnected && board[row2][col2]==BConnected)){
        if((abs(row1-row2)==1 && abs(col1-col2)==2) ||(abs(row1-row2)==2 && abs(col1-col2)==1)) return 1;
    }
    return 0; 
}

int check(int row, int col, int rowDiff1, int colDiff1, int rowDiff2, int colDiff2, pinType board[24][24]) {
    int rowCrossLinkA = row + rowDiff1;
    int colCrossLinkA = col + colDiff1;
    int rowCrossLinkB = row + rowDiff2;
    int colCrossLinkB = col + colDiff2;

    if (rowCrossLinkA < 0 || rowCrossLinkA >= 24 || colCrossLinkA < 0 || colCrossLinkA >= 24) return 0;
    if (rowCrossLinkB < 0 || rowCrossLinkB >= 24 || colCrossLinkB < 0 || colCrossLinkB >= 24) return 0;

    return arePinsConnected(rowCrossLinkA, colCrossLinkA, rowCrossLinkB, colCrossLinkB, board);
}

int crossLink(int row1, int col1, int row2, int col2, pinType board[24][24]) {
    int rowDiff = row2 - row1;
    int colDiff = col2 - col1;

    if (rowDiff == 1 && colDiff == 2) { 
        
        if (check(row1, col1,  0, 2,  1, 0, board)) return 1; 
        if (check(row1, col1,  0, 1,  2, 0, board)) return 1; 
        if (check(row1, col1,  0, 1,  2, 2, board)) return 1; 
        if (check(row1, col1, -1, 1,  1, 0, board)) return 1; 
        if (check(row1, col1,  0, 2,  2, 1, board)) return 1; 
        if (check(row1, col1, -1, 2,  1, 1, board)) return 1; 
        if (check(row1, col1,  1, 1,  2,-1, board)) return 1; 
        if (check(row1, col1, -1, 3,  0, 1, board)) return 1; 
        if (check(row1, col1, -1, 0,  1, 1, board)) return 1; 
    }
    else if (rowDiff == 1 && colDiff == -2) {
        
        if (check(row1, col1,  0, -2,  1,  0, board)) return 1;
        if (check(row1, col1,  0, -1,  2,  0, board)) return 1;
        if (check(row1, col1,  0, -1,  2, -2, board)) return 1;
        if (check(row1, col1, -1, -1,  1,  0, board)) return 1;
        if (check(row1, col1,  0, -2,  2, -1, board)) return 1;
        if (check(row1, col1, -1, -2,  1, -1, board)) return 1;
        if (check(row1, col1,  1, -1,  2,  1, board)) return 1;
        if (check(row1, col1, -1, -3,  0, -1, board)) return 1;
        if (check(row1, col1, -1,  0,  1, -1, board)) return 1;
    }
    else if (rowDiff == -1 && colDiff == 2) {
        
        if (check(row1, col1,  0, 2, -1, 0, board)) return 1;
        if (check(row1, col1,  0, 1, -2, 0, board)) return 1;
        if (check(row1, col1,  0, 1, -2, 2, board)) return 1;
        if (check(row1, col1,  1, 1, -1, 0, board)) return 1;
        if (check(row1, col1,  0, 2, -2, 1, board)) return 1;
        if (check(row1, col1,  1, 2, -1, 1, board)) return 1;
        if (check(row1, col1, -1, 1, -2,-1, board)) return 1;
        if (check(row1, col1,  1, 3,  0, 1, board)) return 1;
        if (check(row1, col1,  1, 0, -1, 1, board)) return 1;
    }
    else if (rowDiff == -1 && colDiff == -2) {
        
        if (check(row1, col1,  0, -2, -1,  0, board)) return 1;
        if (check(row1, col1,  0, -1, -2,  0, board)) return 1;
        if (check(row1, col1,  0, -1, -2, -2, board)) return 1;
        if (check(row1, col1,  1, -1, -1,  0, board)) return 1;
        if (check(row1, col1,  0, -2, -2, -1, board)) return 1;
        if (check(row1, col1,  1, -2, -1, -1, board)) return 1;
        if (check(row1, col1, -1, -1, -2,  1, board)) return 1;
        if (check(row1, col1,  1, -3,  0, -1, board)) return 1;
        if (check(row1, col1,  1,  0, -1, -1, board)) return 1;
    }
    else if (rowDiff == 2 && colDiff == 1) {
        
        if (check(row1, col1,  2, 0,  0, 1, board)) return 1;
        if (check(row1, col1,  1, 0,  0, 2, board)) return 1;
        if (check(row1, col1,  1, 0,  2, 2, board)) return 1;
        if (check(row1, col1,  1,-1,  0, 1, board)) return 1;
        if (check(row1, col1,  2, 0,  1, 2, board)) return 1;
        if (check(row1, col1,  2,-1,  1, 1, board)) return 1;
        if (check(row1, col1,  1, 1, -1, 2, board)) return 1;
        if (check(row1, col1,  3,-1,  1, 0, board)) return 1;
        if (check(row1, col1,  0,-1,  1, 1, board)) return 1;
    }
    else if (rowDiff == 2 && colDiff == -1) {
        
        if (check(row1, col1,  2,  0,  0, -1, board)) return 1;
        if (check(row1, col1,  1,  0,  0, -2, board)) return 1;
        if (check(row1, col1,  1,  0,  2, -2, board)) return 1;
        if (check(row1, col1,  1,  1,  0, -1, board)) return 1;
        if (check(row1, col1,  2,  0,  1, -2, board)) return 1;
        if (check(row1, col1,  2,  1,  1, -1, board)) return 1;
        if (check(row1, col1,  1, -1, -1, -2, board)) return 1;
        if (check(row1, col1,  3,  1,  1,  0, board)) return 1;
        if (check(row1, col1,  0,  1,  1, -1, board)) return 1;
    }
    else if (rowDiff == -2 && colDiff == 1) {
        
        if (check(row1, col1, -2,  0,  0, 1, board)) return 1;
        if (check(row1, col1, -1,  0,  0, 2, board)) return 1;
        if (check(row1, col1, -1,  0, -2, 2, board)) return 1;
        if (check(row1, col1, -1, -1,  0, 1, board)) return 1;
        if (check(row1, col1, -2,  0, -1, 2, board)) return 1;
        if (check(row1, col1, -2, -1, -1, 1, board)) return 1;
        if (check(row1, col1, -1, 1,   1, 2, board)) return 1;
        if (check(row1, col1, -3, -1, -1, 0, board)) return 1;
        if (check(row1, col1,  0, -1, -1, 1, board)) return 1;
    }
    else if (rowDiff == -2 && colDiff == -1) {
        
        if (check(row1, col1, -2,  0,  0, -1, board)) return 1;
        if (check(row1, col1, -1,  0,  0, -2, board)) return 1;
        if (check(row1, col1, -1,  0, -2, -2, board)) return 1;
        if (check(row1, col1, -1,  1,  0, -1, board)) return 1;
        if (check(row1, col1, -2,  0, -1, -2, board)) return 1;
        if (check(row1, col1, -2,  1, -1, -1, board)) return 1;
        if (check(row1, col1, -1, -1,  1, -2, board)) return 1;
        if (check(row1, col1, -3,  1, -1,  0, board)) return 1;
        if (check(row1, col1,  0,  1, -1, -1, board)) return 1;
    }

    return 0; 
}

void AutoLink(char letter, int number, pinType board[24][24], pinType player){

    pinType pinColour,connectionColour;

    int moves[8][2]={{-1,-2},{-2,-1},{-2,1},{-1,2},{1,-2},{2,-1},{1,2},{2,1}};

    if(player==Red){
        pinColour=Red;
        connectionColour=RConnected;
        for(int i=0;i<8;i++){
            if((number+moves[i][0]>=0 && number+moves[i][0]<=23) && (letter+moves[i][1]>'A' && letter+moves[i][1]<'X')){
                if((board[number+moves[i][0]][letter-'A'+moves[i][1]]==pinColour || board[number+moves[i][0]][letter-'A'+moves[i][1]]==connectionColour) && !crossLink(number,letter-'A',number+moves[i][0],letter-'A'+moves[i][1],board)){
                    board[number+moves[i][0]][letter-'A'+moves[i][1]]=connectionColour;
                    board[number][letter-'A']=connectionColour;
                    printf("Pin %c%d auto-linked to pin %c%d\n",letter,number,letter+moves[i][1],number+moves[i][0]);
                }
            }
        }
        if(board[number][letter-'A']==Unused) board[number][letter-'A']=pinColour;
    }
    else{
        pinColour=Blue;
        connectionColour=BConnected;
        for(int i=0;i<8;i++){
            if((number+moves[i][0]>0 && number+moves[i][0]<23) && (letter+moves[i][1]>='A' && letter+moves[i][1]<='X')){
                if((board[number+moves[i][0]][letter-'A'+moves[i][1]]==pinColour || board[number+moves[i][0]][letter-'A'+moves[i][1]]==connectionColour) && !crossLink(number,letter-'A',number+moves[i][0],letter-'A'+moves[i][1],board)){
                    board[number+moves[i][0]][letter-'A'+moves[i][1]]=connectionColour;
                    board[number][letter-'A']=connectionColour;
                    printf("Pin %c%d auto-linked to pin %c%d\n",letter,number,letter+moves[i][1],number+moves[i][0]);
                }
            }
        }
        if(board[number][letter-'A']==Unused) board[number][letter-'A']=pinColour;
    }
    return;
}