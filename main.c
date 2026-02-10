//gcc main.c -o main
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

void new_plyrs(char pplayers[2][20]);

void new_board(char *pos_board[9][9]);

int upd_game(char *pos_board[9][9],
    char *mov_board[8][8],char pplayers[2][20],
    int *movemt);


int main(void){
    char *pos_board[9][9];
    char *mov_board[8][8] = {
        {"a8","b8","c8","d8","e8","f8","g8","h8"},
        {"a7","b7","c7","d7","e7","f7","g7","h7"},
        {"a6","b6","c6","d6","e6","f6","g6","h6"},
        {"a5","b5","c5","d5","e5","f5","g5","h5"},
        {"a4","b4","c4","d4","e4","f4","g4","h4"},
        {"a3","b3","c3","d3","e3","f3","g3","h3"},
        {"a2","b2","c2","d2","e2","f2","g2","h2"},
        {"a1","b1","c1","d1","e1","f1","g1","h1"}
    };

    int movemt=0;

    char pplayers[2][20];

    system("clear");

    new_plyrs(pplayers);

    new_board(pos_board);

    while(true) {
        upd_game(pos_board,
        mov_board,pplayers,
        &movemt);
    }

    return 0;
}

void new_plyrs(char pplayers[2][20]){
    //Prendo in input i nomi dei giocatori
    printf("\n\tPlayer One: ");
    scanf("%s",pplayers[0]);

    printf("\n\n\tPlayer Two: ");
    scanf("%s",pplayers[1]);
}

void new_board(char *pos_board[9][9]){

    /*inizializzo la pos_board a zero ed uno
    in modo che ogni casella risulti libera
    ed emuli un bianco-nero style*/
    for(size_t i=0;i<8;i++){
        for(size_t j=0;j<8;j++){
            if(i%2==0){
                if(j%2==0)
                    pos_board[i][j] = "\033[1;37m""00""\033[1;0m";
                else 
                    pos_board[i][j] = "\033[1;30m""11""\033[1;0m";
            }else{
                if(j%2==0)
                    pos_board[i][j] = "\033[1;30m""11""\033[1;0m";
                else 
                    pos_board[i][j] = "\033[1;37m""00""\033[1;0m";
            }
        }
    }

    pos_board[0][8] = "\033[1;37m""8""\033[1;0m";
    pos_board[1][8] = "\033[1;37m""7""\033[1;0m";
    pos_board[2][8] = "\033[1;37m""6""\033[1;0m";
    pos_board[3][8] = "\033[1;37m""5""\033[1;0m";
    pos_board[4][8] = "\033[1;37m""4""\033[1;0m";
    pos_board[5][8] = "\033[1;37m""3""\033[1;0m";
    pos_board[6][8] = "\033[1;37m""2""\033[1;0m";
    pos_board[7][8] = "\033[1;37m""1""\033[1;0m";

    pos_board[8][0] = "\033[1;37m""A ""\033[1;0m";
    pos_board[8][1] = "\033[1;37m""B ""\033[1;0m";
    pos_board[8][2] = "\033[1;37m""C ""\033[1;0m";
    pos_board[8][3] = "\033[1;37m""D ""\033[1;0m";
    pos_board[8][4] = "\033[1;37m""E ""\033[1;0m";
    pos_board[8][5] = "\033[1;37m""F ""\033[1;0m";
    pos_board[8][6] = "\033[1;37m""G ""\033[1;0m";
    pos_board[8][7] = "\033[1;37m""H ""\033[1;0m";

    pos_board[8][8] = " ";


    /*inizializzo le caselle che 
    saranno occupate dalle pedine
    rispettivamente bianche e nere*/
    pos_board[0][0] = "\033[1;34m""BT""\033[1;0m";
    pos_board[0][1] = "\033[1;34m""BC""\033[1;0m";
    pos_board[0][2] = "\033[1;34m""BA""\033[1;0m";
    pos_board[0][3] = "\033[1;34m""BQ""\033[1;0m";
    pos_board[0][4] = "\033[1;34m""BK""\033[1;0m";
    pos_board[0][5] = "\033[1;34m""BA""\033[1;0m";
    pos_board[0][6] = "\033[1;34m""BC""\033[1;0m";
    pos_board[0][7] = "\033[1;34m""BT""\033[1;0m";

    for(size_t i=0;i<8;i++){
        pos_board[1][i]= "\033[1;34m""BP""\033[1;0m";
    }

    pos_board[7][0] = "\033[1;32m""WT""\033[1;0m";
    pos_board[7][1] = "\033[1;32m""WC""\033[1;0m";
    pos_board[7][2] = "\033[1;32m""WA""\033[1;0m";
    pos_board[7][3] = "\033[1;32m""WQ""\033[1;0m";
    pos_board[7][4] = "\033[1;32m""WK""\033[1;0m";
    pos_board[7][5] = "\033[1;32m""WA""\033[1;0m";
    pos_board[7][6] = "\033[1;32m""WC""\033[1;0m";
    pos_board[7][7] = "\033[1;32m""WT""\033[1;0m";

    for(size_t i=0;i<8;i++){
        pos_board[6][i]= "\033[1;32m""WP""\033[1;0m";
    }


    /*Pulisco la console e stampo la 
    scachiera iniziale*/
    system("clear");
    printf("\n\n\t\t");

    for(size_t i=0;i<9;i++){
        for(size_t j=0;j<9;j++){
            printf(" %3s ",pos_board[i][j]);
        }printf("\n\n\t\t");
    }
}

int upd_game(char *pos_board[9][9],
    char *mov_board[8][8],char pplayers[2][20],
    int *movemt){
    
    char src[4];char dst[4];
    int r1,c1,r2,c2;

    /*Prendo in input sorgente e destinazione
    sposto poi le pedine di conseguenza iterando
    sulla matrice delle mosse e delle posizioni*/
    
    printf("\n\n\t\t%s: ",pplayers[*movemt]);
    scanf(" %3s %3s",src,dst); 

    r1=-1;c1=-1;
    for(int i=0;i<8;i++){
        for(int j=0;j<8;j++){
            if(strcmp(mov_board[i][j],src)==0){
                r1=i;c1=j;
            }
        }
    }
    
    r2=-1;c2=-1;
    for(int i=0;i<8;i++){
        for(int j=0; j<8; j++){
            if(strcmp(mov_board[i][j],dst)==0){
                r2=i;c2=j;
            }
        }
    }

    char *piece_color = pos_board[r1][c1];

    if(*movemt==0 && strstr(piece_color,"W")==NULL)
    return 0;

    if(*movemt==1 && strstr(piece_color,"B")==NULL)
    return 0;

    pos_board[r2][c2]=pos_board[r1][c1];

    if(c1%2==0) {
        pos_board[r1][c1]="\033[1;37m""00""\033[1;0m";
    } else {
        pos_board[r1][c1]="\033[1;30m""11""\033[1;0m";
    }

    /*Stampo la scacchiera aggiornata e 
    cambio il giocatore*/

    system("clear"); 
    printf("\n\n\t\t");
    for(size_t i=0; i<9; i++){
        for(size_t j=0; j<9; j++){
            printf(" %3s ",pos_board[i][j]);
        }
        printf("\n\n\t\t");
    }

    if(*movemt==0)*movemt=1;
    else *movemt=0;
    
}