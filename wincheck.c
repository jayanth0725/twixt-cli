#include <stdio.h>
#include "board.h"
#include "wincheck.h"
#include "connections.h"

int moves[8][2]={{-1,-2},{-2,-1},{-2,1},{-1,2},{1,-2},{2,-1},{1,2},{2,1}};

int prelimCheck(pinType board[24][24], pinType player){
    if(player==Red){
        int topConnected=0;
        int bottomConnected=0;
        for(int i=0;i<24;i++){
            if(board[0][i]==RConnected){
                topConnected++;
                break;
            }
        }
        for(int i=0;i<24;i++){
            if(board[23][i]==RConnected){
                bottomConnected++;
                break;
            }
        }
        if(topConnected && bottomConnected) return 1;
        else return 0;
    }
    if(player==Blue){
        int leftConnected=0;
        int rightConnected=0;
        for(int i=0;i<24;i++){
            if(board[i][0]==BConnected){
                leftConnected++;
                break;
            }
        }
        for(int i=0;i<24;i++){
            if(board[i][23]==BConnected){
                rightConnected++;
                break;
            }
        }
        if(leftConnected && rightConnected) return 1;
        else return 0;
    }
    return 0;
}

int checkRedPath(pinType board[24][24], int curr, int curc, int visited[24][24]){
    if(curr==23) return 1;
    visited[curr][curc]=1;
    for(int i=0;i<8;i++){
        if(curr+moves[i][0]>=0 && curr+moves[i][0]<=23 && curc+moves[i][1]>0 && curc+moves[i][1]<23){
            if(!visited[curr+moves[i][0]][curc+moves[i][1]]){
                if(board[curr][curc]==RConnected && board[curr+moves[i][0]][curc+moves[i][1]]==RConnected){
                    if(!crossLink(curr,curc,curr+moves[i][0],curc+moves[i][1],board)){
                        if(checkRedPath(board,curr+moves[i][0],curc+moves[i][1],visited)) return 1;
                    }
                }
            }
        }
    }  
    return 0;
}

int redWin(pinType board[24][24]){
    if(prelimCheck(board,Red)){
        //printf("A");
        int visited[24][24]={};
        for(int i=0;i<24;i++){
            if(board[0][i]==RConnected){
                if(checkRedPath(board,0,i,visited)) {
                    //printf("B");
                    return 1;  
                }
            }   
        }
        return 0;
    }
    else return 0;
}

int checkBluePath(pinType board[24][24], int curr, int curc, int visited[24][24]){
    if(curc==23) return 1;
    visited[curr][curc]=1;
    for(int i=0;i<8;i++){
        if(curr+moves[i][0]>0 && curr+moves[i][0]<23 && curc+moves[i][1]>=0 && curc+moves[i][1]<=23){
            if(!visited[curr+moves[i][0]][curc+moves[i][1]]){
                if(board[curr][curc]==BConnected && board[curr+moves[i][0]][curc+moves[i][1]]==BConnected){
                    if(!crossLink(curr,curc,curr+moves[i][0],curc+moves[i][1],board)){
                        if(checkBluePath(board,curr+moves[i][0],curc+moves[i][1],visited)) return 1;
                    }
                }
            }
        }
    }
    return 0;
}

int blueWin(pinType board[24][24]){
    if(prelimCheck(board,Blue)){
        int visited[24][24]={};
        for(int i=0;i<24;i++){
            if(board[i][0]==BConnected) 
                if(checkBluePath(board,i,0,visited)) return 1;
        }        
        return 0;
    }
    else return 0;
}