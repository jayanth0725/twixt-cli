#include <stdio.h>
#include "board.h"
#include "wincheck.h"
#include "connections.h"

short prelimCheck(pinType board[24][24], pinType player){

    if(player==Red){
        short topConnected=0;
        short bottomConnected=0;
        for(short i=0;i<24;i++){
            if(board[0][i]==RConnected){
                topConnected++;
                break;
            }
        }
        for(short i=0;i<24;i++){
            if(board[23][i]==RConnected){
                bottomConnected++;
                break;
            }
        }
        if(topConnected && bottomConnected) return 1;
        else return 0;
    }

    if(player==Blue){
        short leftConnected=0;
        short rightConnected=0;
        for(short i=0;i<24;i++){
            if(board[i][0]==BConnected){
                leftConnected++;
                break;
            }
        }
        for(short i=0;i<24;i++){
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

short checkPath(pinType board[24][24], short curr, short curc, short visited[24][24], pinType player){

    if(player==Red){
        if(curr==23) return 1;
        visited[curr][curc]=1;
        short moves[8][2]={{-1,-2},{-2,-1},{-2,1},{-1,2},{1,-2},{2,-1},{1,2},{2,1}};
        for(short i=0;i<8;i++){
            int nextLinkx=curr+moves[i][0];
            int nextLinky=curc+moves[i][1];
            if(nextLinkx>=0 && nextLinkx<=23 && nextLinky>0 && nextLinky<23){
                if(!visited[nextLinkx][nextLinky]){
                    if(board[nextLinkx][nextLinky]==RConnected){
                        if(arePinsConnected(curr,curc,(short)nextLinkx,(short)nextLinky)){
                            if(checkPath(board,(short)nextLinkx,(short)nextLinky,visited,Red)) return 1;
                        }
                    }
                }
            }
        }  
        return 0;
    }

    else{
        if(curc==23) return 1;
        visited[curr][curc]=1;
        short moves[8][2]={{-1,-2},{-2,-1},{-2,1},{-1,2},{1,-2},{2,-1},{1,2},{2,1}};
        for(short i=0;i<8;i++){
            int nextLinkx=curr+moves[i][0];
            int nextLinky=curc+moves[i][1];
            if(nextLinkx>0 && nextLinkx<23 && nextLinky>=0 && nextLinky<=23){
                if(!visited[nextLinkx][nextLinky]){
                    if(board[nextLinkx][nextLinky]==BConnected){
                        if(arePinsConnected(curr,curc,(short)nextLinkx,(short)nextLinky)){
                            if(checkPath(board,(short)nextLinkx,(short)nextLinky,visited,Blue)) return 1;
                        }
                    }
                }
            }
        }
        return 0;
    }
    
}

short winCheck(pinType board[24][24], pinType player){

    if(player==Red){
        if(prelimCheck(board,Red)){
            short visited[24][24] = {0};
            for(short i=0;i<24;i++){
                if(board[0][i]==RConnected)
                    if(checkPath(board,0,i,visited,Red)) return 1;   
            }
            return 0;
        }
        else return 0;
    }

    else{
        if(prelimCheck(board,Blue)){
            short visited[24][24] = {0};
            for(short i=0;i<24;i++){
                if(board[i][0]==BConnected) 
                    if(checkPath(board,i,0,visited,Blue)) return 1;
            }        
            return 0;
        }
        else return 0;
    }
    
}

