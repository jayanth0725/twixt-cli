#include <stdio.h>
#include <stdlib.h>
#include "connections.h"

Point links[100][2]={};

short linkCount=0;

short arePinsConnected(short row1, short col1, short row2, short col2, pinType board[24][24]) {
    if((board[row1][col1]==RConnected && board[row2][col2]==RConnected) || (board[row1][col1]==BConnected && board[row2][col2]==BConnected)){
        if((abs(row1-row2)==1 && abs(col1-col2)==2) ||(abs(row1-row2)==2 && abs(col1-col2)==1)){
            for(short i=0;i<100;i++){
                if(links[i][0].x==0 && links[i][0].y==0 && links[i][1].x==0 && links[i][1].y==0){
                    return 0;
                }
                if((links[i][0].x==row1 && links[i][0].y==col1 && links[i][1].x==row2 && links[i][1].y==col2) || (links[i][0].x==row2 && links[i][0].y==col2 && links[i][1].x==row1 && links[i][1].y==col1)){
                    return 1;
                }
                
            }
        }
    }
    return 0; 
}

short check(short row, short col, short rowDiff1, short colDiff1, short rowDiff2, short colDiff2, pinType board[24][24]) {
    short rowCrossLinkA = row + rowDiff1;
    short colCrossLinkA = col + colDiff1;
    short rowCrossLinkB = row + rowDiff2;
    short colCrossLinkB = col + colDiff2;

    if (rowCrossLinkA < 0 || rowCrossLinkA >= 24 || colCrossLinkA < 0 || colCrossLinkA >= 24) return 0;
    if (rowCrossLinkB < 0 || rowCrossLinkB >= 24 || colCrossLinkB < 0 || colCrossLinkB >= 24) return 0;

    return arePinsConnected(rowCrossLinkA, colCrossLinkA, rowCrossLinkB, colCrossLinkB, board);
}

short crossLink(short row1, short col1, short row2, short col2, pinType board[24][24]) {
    short rowDiff = row2 - row1;
    short colDiff = col2 - col1;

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

void AutoLink(char letter, short number, pinType board[24][24], pinType player){

    pinType pinColour,connectionColour;

    short moves[8][2]={{-1,-2},{-2,-1},{-2,1},{-1,2},{1,-2},{2,-1},{1,2},{2,1}};

    if(player==Red){
        pinColour=Red;
        connectionColour=RConnected;
        for(short i=0;i<8;i++){
            if((number+moves[i][0]>=0 && number+moves[i][0]<=23) && (letter+moves[i][1]>'A' && letter+moves[i][1]<'X')){
                if((board[number+moves[i][0]][letter-'A'+moves[i][1]]==pinColour || board[number+moves[i][0]][letter-'A'+moves[i][1]]==connectionColour) && !crossLink(number,letter-'A',number+moves[i][0],letter-'A'+moves[i][1],board)){
                    board[number+moves[i][0]][letter-'A'+moves[i][1]]=connectionColour;
                    board[number][letter-'A']=connectionColour;
                    links[linkCount][0].x=number;
                    links[linkCount][0].y=letter-'A';
                    links[linkCount][1].x=number+moves[i][0];
                    links[linkCount][1].y=letter-'A'+moves[i][1];
                    linkCount++;
                    printf("Pin %c%d auto-linked to pin %c%d\n",letter,number,letter+moves[i][1],number+moves[i][0]);
                }
            }
        }
        if(board[number][letter-'A']==Unused) board[number][letter-'A']=pinColour;
    }

    else{
        pinColour=Blue;
        connectionColour=BConnected;
        for(short i=0;i<8;i++){
            if((number+moves[i][0]>0 && number+moves[i][0]<23) && (letter+moves[i][1]>='A' && letter+moves[i][1]<='X')){
                if((board[number+moves[i][0]][letter-'A'+moves[i][1]]==pinColour || board[number+moves[i][0]][letter-'A'+moves[i][1]]==connectionColour) && !crossLink(number,letter-'A',number+moves[i][0],letter-'A'+moves[i][1],board)){
                    board[number+moves[i][0]][letter-'A'+moves[i][1]]=connectionColour;
                    board[number][letter-'A']=connectionColour;
                    Point p1={number,letter-'A'};
                    links[linkCount][0]=p1;
                    Point p2={number+moves[i][0],letter-'A'+moves[i][1]};
                    links[linkCount++][1]=p2;
                    printf("Pin %c%d auto-linked to pin %c%d\n",letter,number,letter+moves[i][1],number+moves[i][0]);
                }
            }
        }
        if(board[number][letter-'A']==Unused) board[number][letter-'A']=pinColour;
    }
    return;
}