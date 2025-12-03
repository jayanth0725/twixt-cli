#include <stdio.h>
#include <stdlib.h>
#include "connections.h"

Point links[1000][2]={};

short linkCount=0;

short moves[8][2]={{-1,-2},{-2,-1},{-2,1},{-1,2},{1,-2},{2,-1},{1,2},{2,1}};


short arePinsConnected(short row1, short col1, short row2, short col2, pinType board[24][24]) {
    if((board[row1][col1]==RConnected && board[row2][col2]==RConnected) || (board[row1][col1]==BConnected && board[row2][col2]==BConnected)){
        if((abs(row1-row2)==1 && abs(col1-col2)==2) ||(abs(row1-row2)==2 && abs(col1-col2)==1)){
            for(short i=0;i<1000;i++){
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

    short possibleLinks[8][9][4]={
        {{0,-2,-1,0},{0,-1,-2,0},{0,-1,-2,-2},{1,-1,-1,0},{0,-2,-2,-1},{1,-2,-1,-1},{0,-1,-1,1},{0,-3,-1,-1},{1,0,-1,-1}},
        {{-2,0,0,-1},{-1,0,0,-2},{-1,0,-2,-2},{-1,1,0,-1},{-2,0,-1,-2},{-2,1,-1,-1},{1,-1,-1,0},{-1,-1,-3,0},{0,1,-1,-1}},
        {{-2,0,0,1},{-1,0,0,2},{-1,0,-2,2},{-1,-1,0,1},{-2,0,-1,2},{-2,-1,-1,1},{-1,0,1,1},{-3,0,-1,1},{0,-1,-1,1}},
        {{0,2,-1,0},{0, 1,-2,0},{0,1,-2,2},{1,1,-1,0},{0,2,-2,1},{1, 2,-1,1},{-1,-1,0,1},{-1,1,0,3},{1,0,-1,1}},
        {{0,-2,1,0},{0,-1,2,0},{0,-1,2,-2},{-1,-1,1,0},{0,-2,2,-1},{-1,-2,1,-1},{1,1,0,-1},{0,-3,1,-1},{-1,0,1,-1}},
        {{2,0,0,-1},{1,0,0,-2},{1,0,2,-2},{1,1,0,-1},{2,0,1,-2},{2,1,1,-1,},{-1,-1,1,0},{3,0,1,-1},{0,1,1,-1}},
        {{0,2,1,0},{0,1,2,0},{0,1,2,2},{-1,1,1,0},{0,2,2,1},{-1, 2,1,1},{1,-1,0,1},{1,1,0,-3},{-1,0,1,1}},
        {{2,0,0,1},{1,0,0,2},{1,0,2,2},{1,-1,0,1},{2,0,1,2},{2,-1,1,1},{1,0,-1,1},{3,0,1,1},{0,-1,1,1}}
    };

    for(int i=0;i<8;i++){
        if(rowDiff==moves[i][0] && colDiff==moves[i][1]){
            for(int j=0;j<9;j++){
                int crossLinkAx=possibleLinks[i][j][0];
                int crossLinkAy=possibleLinks[i][j][1];
                int crossLinkBx=possibleLinks[i][j][2];
                int crossLinkBy=possibleLinks[i][j][3];
                if(check(row1,col1,crossLinkAx,crossLinkAy,crossLinkBx,crossLinkBy,board)) return 1;
            }
        }
    }
    return 0; 

}


void AutoLink(char letter, short number, pinType board[24][24], pinType player){

    pinType pinColour,connectionColour;

    if(player==Red){

        pinColour=Red;
        connectionColour=RConnected;
        for(short i=0;i<8;i++){
            int knightMovex=number+moves[i][0];
            int knightMovey=letter+moves[i][1];
            if((knightMovex>=0 && knightMovex<=23) && (knightMovey>'A' && knightMovey<'X')){
                if((board[knightMovex][knightMovey-'A']==pinColour || board[knightMovex][knightMovey-'A']==connectionColour) && !crossLink(number,letter-'A',knightMovex,knightMovey-'A',board)){
                    board[knightMovex][knightMovey-'A']=connectionColour;
                    board[number][letter-'A']=connectionColour;
                    links[linkCount][0].x=number;
                    links[linkCount][0].y=letter-'A';
                    links[linkCount][1].x=knightMovex;
                    links[linkCount][1].y=knightMovey-'A';
                    linkCount++;
                    printf("Pin %c%d auto-linked to pin %c%d\n",letter,number,knightMovey,knightMovex);
                }
            }
        }
        if(board[number][letter-'A']==Unused) board[number][letter-'A']=pinColour;
    }

    else{

        pinColour=Blue;
        connectionColour=BConnected;
        for(short i=0;i<8;i++){
            int knightMovex=number+moves[i][0];
            int knightMovey=letter+moves[i][1];
            if((knightMovex>0 && knightMovex<23) && (knightMovey>='A' && knightMovey<='X')){
                if((board[knightMovex][knightMovey-'A']==pinColour || board[knightMovex][knightMovey-'A']==connectionColour) && !crossLink(number,letter-'A',knightMovex,knightMovey-'A',board)){
                    board[knightMovex][knightMovey-'A']=connectionColour;
                    board[number][letter-'A']=connectionColour;
                    links[linkCount][0].x=number;
                    links[linkCount][0].y=letter-'A';
                    links[linkCount][1].x=knightMovex;
                    links[linkCount][1].y=knightMovey-'A';
                    linkCount++;
                    printf("Pin %c%d auto-linked to pin %c%d\n",letter,number,knightMovey,knightMovex);
                }
            }
        }
        if(board[number][letter-'A']==Unused) board[number][letter-'A']=pinColour;
    }
    return;
}