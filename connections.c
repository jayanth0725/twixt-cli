#include <stdio.h>
#include <stdlib.h>
#include "connections.h"

void redAutoLink(char letter, int number, pinType board[24][24]){

    if(number-1>=0 && letter-2>'A'){
        if(board[number-1][letter-'A'-2]==Red || board[number-1][letter-'A'-2]==RConnected && crossLink(number-1,letter-2,board)){
            board[number-1][letter-'A'-2]=RConnected;
            board[number][letter-'A']=RConnected;
            printf("Pin %c%d auto-linked to pin %c%d\n",letter,number,letter-2,number-1);
        }
    }

    if(number-2>=0 && letter-1>'A'){
        if(board[number-2][letter-'A'-1]==Red || board[number-2][letter-'A'-1]==RConnected && crossLink(number-2,letter-1,board)){
            board[number-2][letter-'A'-1]=RConnected;
            board[number][letter-'A']=RConnected;
            printf("Pin %c%d auto-linked to pin %c%d\n",letter,number,letter-1,number-2);
        }
    }

    if(number-2>=0 && letter+1<'X'){
        if(board[number-2][letter-'A'+1]==Red || board[number-2][letter-'A'+1]==RConnected && crossLink(number-2,letter+1,board)){
            board[number-2][letter-'A'+1]=RConnected;
            board[number][letter-'A']=RConnected;
            printf("Pin %c%d auto-linked to pin %c%d\n",letter,number,letter+1,number-2);
        }
    }

    if(number-1>=0 && letter+2<'X'){
        if(board[number-1][letter-'A'+2]==Red || board[number-1][letter-'A'+2]==RConnected && crossLink(number-1,letter+2,board)){
            board[number-1][letter-'A'+2]=RConnected;
            board[number][letter-'A']=RConnected;
            printf("Pin %c%d auto-linked to pin %c%d\n",letter,number,letter+2,number-1);
        }
    }

    if(number+1<=23 && letter-2>'A'){
        if(board[number+1][letter-'A'-2]==Red || board[number+1][letter-'A'-2]==RConnected && crossLink(number+1,letter-2,board)){
            board[number+1][letter-'A'-2]=RConnected;
            board[number][letter-'A']=RConnected;
            printf("Pin %c%d auto-linked to pin %c%d\n",letter,number,letter-2,number+1);
        }
    }

    if(number+2<=23 && letter-1>'A'){
        if(board[number+2][letter-'A'-1]==Red || board[number+2][letter-'A'-1]==RConnected && crossLink(number+2,letter-1,board)){
            board[number+2][letter-'A'-1]=RConnected;
            board[number][letter-'A']=RConnected;
            printf("Pin %c%d auto-linked to pin %c%d\n",letter,number,letter-1,number+2);
        }
    }

    if(number+2<=23 && letter+1<'X'){
        if(board[number+2][letter-'A'+1]==Red || board[number+2][letter-'A'+1]==RConnected && crossLink(number+2,letter+1,board)){
            board[number+2][letter-'A'+1]=RConnected;
            board[number][letter-'A']=RConnected;
            printf("Pin %c%d auto-linked to pin %c%d\n",letter,number,letter+1,number+2);
        }
    }

    if(number+1<=23 && letter+2<'X'){
        if(board[number+1][letter-'A'+2]==Red || board[number+1][letter-'A'+2]==RConnected && crossLink(number+1,letter+2,board)){
            board[number+1][letter-'A'+2]=RConnected;
            board[number][letter-'A']=RConnected;
            printf("Pin %c%d auto-linked to pin %c%d\n",letter,number,letter+2,number+1);
        }
    }

    if(board[number][letter-'A']==Unused) board[number][letter-'A']=Red;

    return;
}

void blueAutoLink(char letter, int number, pinType board[24][24]){

    if(number-1>0 && letter-2>='A'){
        if(board[number-1][letter-'A'-2]==Blue || board[number-1][letter-'A'-2]==BConnected && crossLink(number-1,letter-2,board)){
            board[number-1][letter-'A'-2]=BConnected;
            board[number][letter-'A']=BConnected;
            printf("Pin %c%d auto-linked to pin %c%d\n",letter,number,letter-2,number-1);
        }
    }

    if(number-2>0 && letter-1>='A'){
        if(board[number-2][letter-'A'-1]==Blue || board[number-2][letter-'A'-1]==BConnected && crossLink(number-2,letter-1,board)){
            board[number-2][letter-'A'-1]=BConnected;
            board[number][letter-'A']=BConnected;
            printf("Pin %c%d auto-linked to pin %c%d\n",letter,number,letter-1,number-2);
        }
    }

    if(number-2>0 && letter+1<='X'){
        if(board[number-2][letter-'A'+1]==Blue || board[number-2][letter-'A'+1]==BConnected && crossLink(number-2,letter+1,board)){
            board[number-2][letter-'A'+1]=BConnected;
            board[number][letter-'A']=BConnected;
            printf("Pin %c%d auto-linked to pin %c%d\n",letter,number,letter+1,number-2);
        }
    }

    if(number-1>0 && letter+2<='X'){
        if(board[number-1][letter-'A'+2]==Blue || board[number-1][letter-'A'+2]==BConnected && crossLink(number-1,letter+2,board)){
            board[number-1][letter-'A'+2]=BConnected;
            board[number][letter-'A']=BConnected;
            printf("Pin %c%d auto-linked to pin %c%d\n",letter,number,letter+2,number-1);
        }
    }

    if(number+1<23 && letter-2>='A'){
        if(board[number+1][letter-'A'-2]==Blue || board[number+1][letter-'A'-2]==BConnected && crossLink(number+1,letter-2,board)){
            board[number+1][letter-'A'-2]=BConnected;
            board[number][letter-'A']=BConnected;
            printf("Pin %c%d auto-linked to pin %c%d\n",letter,number,letter-2,number+1);
        }
    }

    if(number+2<23 && letter-1>='A'){
        if(board[number+2][letter-'A'-1]==Blue || board[number+2][letter-'A'-1]==BConnected && crossLink(number+2,letter-1,board)){
            board[number+2][letter-'A'-1]=BConnected;
            board[number][letter-'A']=BConnected;
            printf("Pin %c%d auto-linked to pin %c%d\n",letter,number,letter-1,number+2);
        }
    }

    if(number+2<23 && letter+1<='X'){
        if(board[number+2][letter-'A'+1]==Blue || board[number+2][letter-'A'+1]==BConnected && crossLink(number+2,letter+1,board)){
            board[number+2][letter-'A'+1]=BConnected;
            board[number][letter-'A']=BConnected;
            printf("Pin %c%d auto-linked to pin %c%d\n",letter,number,letter+1,number+2);
        }
    }

    if(number+1<23 && letter+2<='X'){
        if(board[number+1][letter-'A'+2]==Blue || board[number+1][letter-'A'+2]==BConnected && crossLink(number+1,letter+2,board)){
            board[number+1][letter-'A'+2]=BConnected;
            board[number][letter-'A']=BConnected;
            printf("Pin %c%d auto-linked to pin %c%d\n",letter,number,letter+2,number+1);
        }
    }

    if(board[number][letter-'A']==Unused) board[number][letter-'A']=Blue;

    return;
}

int crossLink(char letter, int number, pinType board[24][24]){

    if((board[number][letter-'A'-1]==RConnected && board[number-2][letter-'A'+1]==RConnected) || (board[number][letter-'A'-1]==BConnected && board[number-2][letter-'A'+1]==BConnected)){
        return 0;
    }

    if((board[number][letter-'A'+1]==RConnected && board[number-2][letter-'A']==RConnected) || (board[number][letter-'A'+1]==BConnected && board[number-2][letter-'A']==BConnected)){
        return 0;
    }

    if((board[number+1][letter-'A'+1]==RConnected && board[number-1][letter-'A']==RConnected) || (board[number+1][letter-'A'+1]==BConnected && board[number-1][letter-'A']==BConnected)){
        return 0;
    }

    if((board[number-1][letter-'A']==RConnected && board[number][letter-'A'+2]==RConnected) || (board[number-1][letter-'A']==BConnected && board[number][letter-'A'+2]==BConnected)){
        return 0;
    }

    if((board[number][letter-'A'+1]==RConnected && board[number-2][letter-'A']==RConnected) || (board[number][letter-'A'+1]==BConnected && board[number-2][letter-'A']==BConnected)){
        return 0;
    }

    if((board[number-2][letter-'A'-1]==RConnected && board[number-1][letter-'A'+1]==RConnected) || (board[number-2][letter-'A'-1]==BConnected && board[number-1][letter-'A'+1]==BConnected)){
        return 0;
    }

    if((board[number-2][letter-'A']==RConnected && board[number-1][letter-'A'+2]==RConnected) || (board[number-2][letter-'A']==BConnected && board[number-1][letter-'A'+2]==BConnected)){
        return 0;
    }

    if((board[number-3][letter-'A']==RConnected && board[number-1][letter-'A'+1]==RConnected) || (board[number-3][letter-'A']==BConnected && board[number-1][letter-'A'+1]==BConnected)){
        return 0;
    }

    if((board[number-1][letter-'A']==RConnected && board[number-2][letter-'A'+2]==RConnected) || (board[number-1][letter-'A']==BConnected && board[number-2][letter-'A'+2]==BConnected)){
        return 0;
    }

    return 1;
}