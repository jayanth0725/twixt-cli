#include <stdio.h>
#include <stdlib.h>

// Try to connect pins logic in this one

int main(){
    typedef enum pinType { Unused, Red, Blue, RConnected, BConnected} pinType;
    enum pinType board[24][24]={};
    int count=0,number;
    char letter,cont='y';
    int num,chr,valid;
    while(cont=='y'){
        chr=65;
        printf("    ");
        for(int k=0;k<24;k++){
            printf("%c  ",chr+k);
            if(k==0) printf("   ");
            if(k==22) printf("   ");
        } 
        printf("\n\n");
        num=0;
        for(int i=0;i<24;i++){
            if(i==1 || i==23) printf("        \033[1;31m____________________________________________________________________\033[0m\n");
            if(num<10) printf("%d   ",num++);
            else if(num>9) printf("%d  ",num++);
            if(i==0 || i==23) printf("   ");
            for(int j=0;j<24;j++){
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
        if(count%2==0) printf("Player Red's turn: ");
        if(count%2) printf("Player Blue's turn: ");
        valid=0;
        while(!valid){
            scanf(" %c%d",&letter,&number);
            if((letter=='A' && number==0) || (letter=='V' && number==0) || (letter=='A' && number==23) || (letter=='V' && number==23)){
                printf("Invalid pin postion. Please enter a different pin position: ");
                continue;
            }
            if(count%2==0 && (letter=='A' || letter=='V')){
                printf("Red Player's pins cannot be placed in this column. Please enter a different pin position: ");
                continue;
            }
            if(count%2 && (number==0 || number==23)){
                printf("Blue Player's pins cannot be placed in this row. Please enter a different pin position: ");
                continue;
            }  
            if(board[number][letter-'A']==Unused){
                valid =1;
            }
            else printf("Pin %c%d has already been used! Please enter different pin position: ",letter,number);
        } 
        if(count%2==0){
            if(number-1>=0 && letter-'A'-2>'A'){
                if(board[number-1][letter-'A'-2]==Red || board[number-1][letter-'A'-2]==RConnected){
                    board[number-1][letter-'A'-2]==RConnected;
                    board[number][letter-'A']=RConnected;
                    printf("Pin %c%d auto-linked to pin %c%d",letter,number,letter-2,number-1);
                }
            }
            if(number-2>=0 && letter-'A'-1>'A'){
                if(board[number-2][letter-'A'-1]==Red || board[number-2][letter-'A'-1]==RConnected){
                    board[number-2][letter-'A'-1]==RConnected;
                    board[number][letter-'A']==RConnected;
                    printf("Pin %c%d auto-linked to pin %c%d",letter,number,letter-1,number-2);
                }
            }
            if(number-2>=0 && letter-'A'+1<'X'){
                if(board[number-2][letter-'A'+1]==Red || board[number-2][letter-'A'+1]==RConnected){
                    board[number-2][letter-'A'+1]==RConnected;
                    board[number][letter-'A']=RConnected;
                    printf("Pin %c%d auto-linked to pin %c%d",letter,number,letter+1,number-2);
                }
            }
            if(number-1>=0 && letter-'A'+2<'X'){
                if(board[number-1][letter-'A'+2]==Red || board[number-1][letter-'A'+2]==RConnected){
                    board[number-1][letter-'A'+2]==RConnected;
                    board[number][letter-'A']==RConnected;
                    printf("Pin %c%d auto-linked to pin %c%d",letter,number,letter+2,number-1);
                }
            }
            if(number+1<=23 && letter-'A'-2>'A'){
                if(board[number+1][letter-'A'-2]==Red || board[number+1][letter-'A'-2]==RConnected){
                    board[number+1][letter-'A'-2]==RConnected;
                    board[number][letter-'A']=RConnected;
                    printf("Pin %c%d auto-linked to pin %c%d",letter,number,letter-2,number+1);
                }
            }
            if(number+2<=23 && letter-'A'-1>'A'){
                if(board[number+2][letter-'A'-1]==Red || board[number+2][letter-'A'-1]==RConnected){
                    board[number+2][letter-'A'-1]==RConnected;
                    board[number][letter-'A']==RConnected;
                    printf("Pin %c%d auto-linked to pin %c%d",letter,number,letter-1,number+2);
                }
            }
            if(number+2<=23 && letter-'A'+1<'X'){
                if(board[number+2][letter-'A'+1]==Red || board[number+2][letter-'A'+1]==RConnected){
                    board[number+2][letter-'A'+1]==RConnected;
                    board[number][letter-'A']=RConnected;
                    printf("Pin %c%d auto-linked to pin %c%d",letter,number,letter+1,number+2);
                }
            }
            if(number+1<=23 && letter-'A'+2<'X'){
                if(board[number+1][letter-'A'+2]==Red || board[number+1][letter-'A'+2]==RConnected){
                    board[number+1][letter-'A'+2]==RConnected;
                    board[number][letter-'A']==RConnected;
                    printf("Pin %c%d auto-linked to pin %c%d",letter,number,letter+2,number+1);
                }
            }
            if(board[number][letter-'A']==Unused) board[number][letter-'A']=Red;
        }

        if(count%2){
            if(number-1>0 && letter-'A'-2>='A'){
                if(board[number-1][letter-'A'-2]==Blue || board[number-1][letter-'A'-2]==BConnected){
                    board[number-1][letter-'A'-2]==BConnected;
                    board[number][letter-'A']=BConnected;
                    printf("Pin %c%d auto-linked to pin %c%d",letter,number,letter-2,number-1);
                }
            }
            if(number-2>0 && letter-'A'-1>='A'){
                if(board[number-2][letter-'A'-1]==Blue || board[number-2][letter-'A'-1]==BConnected){
                    board[number-2][letter-'A'-1]==BConnected;
                    board[number][letter-'A']==BConnected;
                    printf("Pin %c%d auto-linked to pin %c%d",letter,number,letter-1,number-2);
                }
            }
            if(number-2>0 && letter-'A'+1<='X'){
                if(board[number-2][letter-'A'+1]==Blue || board[number-2][letter-'A'+1]==BConnected){
                    board[number-2][letter-'A'+1]==BConnected;
                    board[number][letter-'A']=BConnected;
                    printf("Pin %c%d auto-linked to pin %c%d",letter,number,letter+1,number-2);
                }
            }
            if(number-1>0 && letter-'A'+2<='X'){
                if(board[number-1][letter-'A'+2]==Blue || board[number-1][letter-'A'+2]==BConnected){
                    board[number-1][letter-'A'+2]==BConnected;
                    board[number][letter-'A']==BConnected;
                    printf("Pin %c%d auto-linked to pin %c%d",letter,number,letter+2,number-1);
                }
            }
            if(number+1<23 && letter-'A'-2>='A'){
                if(board[number+1][letter-'A'-2]==Blue || board[number+1][letter-'A'-2]==BConnected){
                    board[number+1][letter-'A'-2]==BConnected;
                    board[number][letter-'A']=BConnected;
                    printf("Pin %c%d auto-linked to pin %c%d",letter,number,letter-2,number+1);
                }
            }
            if(number+2<23 && letter-'A'-1>='A'){
                if(board[number+2][letter-'A'-1]==Blue || board[number+2][letter-'A'-1]==BConnected){
                    board[number+2][letter-'A'-1]==BConnected;
                    board[number][letter-'A']==BConnected;
                    printf("Pin %c%d auto-linked to pin %c%d",letter,number,letter-1,number+2);
                }
            }
            if(number+2<23 && letter-'A'+1<='X'){
                if(board[number+2][letter-'A'+1]==Blue || board[number+2][letter-'A'+1]==BConnected){
                    board[number+2][letter-'A'+1]==BConnected;
                    board[number][letter-'A']=BConnected;
                    printf("Pin %c%d auto-linked to pin %c%d",letter,number,letter+1,number+2);
                }
            }
            if(number+1<23 && letter-'A'+2<='X'){
                if(board[number+1][letter-'A'+2]==Blue || board[number+1][letter-'A'+2]==BConnected){
                    board[number+1][letter-'A'+2]==BConnected;
                    board[number][letter-'A']==BConnected;
                    printf("Pin %c%d auto-linked to pin %c%d",letter,number,letter+2,number+1);
                }
            }
            if(board[number][letter-'A']==Unused) board[number][letter-'A']=Blue;
        }
        count++;
        printf("Continue?(y/N) ");
        scanf(" %c",&cont);
    }

    if(cont=='N'){
        chr=65;
        printf("    ");
        for(int k=0;k<24;k++){
            printf("%c  ",chr+k);
            if(k==0) printf("   ");
            if(k==20) printf("   ");
        } 
        printf("\n\n");
        num=0;
        for(int i=0;i<24;i++){
            if(i==1 || i==23) printf("        \033[1;31m____________________________________________________________________\033[0m\n");
            if(num<10) printf("%d   ",num++);
            else if(num>9) printf("%d  ",num++);
            if(i==0 || i==23) printf("   ");
            for(int j=0;j<24;j++){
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
    }
    
    return 0;
} 


