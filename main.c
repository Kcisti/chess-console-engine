#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <ctype.h>

void new_plyrs(char pplayers[2][20]);
void new_board(char board[8][8]);
void print_board(char board[8][8]);
bool upd_game(char board[8][8], char pplayers[2][20], int *movemt);

int main(void) {
    char board[8][8];
    int movemt = 0; 
    char pplayers[2][20];

    system("clear");
    new_plyrs(pplayers);
    new_board(board);

    while(true) {
        print_board(board);
        
        if (upd_game(board, pplayers, &movemt)) {
            movemt = (movemt == 0) ? 1 : 0;
        }
    }

    return 0;
}

void new_plyrs(char pplayers[2][20]) {
    printf("\n\tPlayer One (Green): ");
    scanf("%19s", pplayers[0]);

    printf("\n\tPlayer Two (Blue): ");
    scanf("%19s", pplayers[1]);
}

void new_board(char board[8][8]) {
    char initial_row_black[8] = {'t','c','a','q','k','a','c','t'};
    char initial_row_white[8] = {'T','C','A','Q','K','A','C','T'};

    for(int j = 0; j < 8; j++) {
        board[0][j] = initial_row_black[j];
        board[1][j] = 'p';
        board[6][j] = 'P';
        board[7][j] = initial_row_white[j];
    }

    for(int i = 2; i < 6; i++) {
        for(int j = 0; j < 8; j++) {
            board[i][j] = ' ';
        }
    }
}

void print_board(char board[8][8]) {
    system("clear");
    printf("\n\n\t\t");
    
    for(int i = 0; i < 8; i++) {
        for(int j = 0; j < 8; j++) {
            char piece = board[i][j];
            
            if (piece == ' ') {
                if ((i + j) % 2 == 0) {
                    printf(" \033[1;37m00\033[0m ");
                } else {
                    printf(" \033[1;30m11\033[0m ");
                }
            } else if (isupper(piece)) {
                printf(" \033[1;32mW%c\033[0m ", piece);
            } else if (islower(piece)) {
                printf(" \033[1;34mB%c\033[0m ", toupper(piece));
            }
        }
        printf(" \033[1;37m%d\033[0m \n\n\t\t", 8 - i);
    }
    
    printf("  A   B   C   D   E   F   G   H  \n\n");
}

bool upd_game(char board[8][8], char pplayers[2][20], int *movemt) {
    char src[4], dst[4];
    
    printf("\t%s (Ex. e2 e4): ", pplayers[*movemt]);
    if (scanf("%3s %3s", src, dst) != 2) {
        while (getchar() != '\n'); 
        return false;
    }

    int c1 = src[0] - 'a';       
    int r1 = 8 - (src[1] - '0'); 
    int c2 = dst[0] - 'a';       
    int r2 = 8 - (dst[1] - '0'); 

    if (r1 < 0 || r1 > 7 || c1 < 0 || c1 > 7 || r2 < 0 || r2 > 7 || c2 < 0 || c2 > 7) {
        printf("\t\033[1;31mCoordinates out of bounds!\033[0m\n");
        return false;
    }

    char piece = board[r1][c1];

    if (piece == ' ') {
        printf("\t\033[1;31mNo piece in that square!\033[0m\n");
        return false;
    }

    if (*movemt == 0 && !isupper(piece)) {
        printf("\t\033[1;31mYou cannot move the opponent's pieces!\033[0m\n");
        return false;
    }
    if (*movemt == 1 && !islower(piece)) {
        printf("\t\033[1;31mYou cannot move the opponent's pieces!\033[0m\n");
        return false;
    }

    char target = board[r2][c2];
    if (target != ' ') {
        if (*movemt == 0 && isupper(target)) return false;
        if (*movemt == 1 && islower(target)) return false;
    }

    board[r2][c2] = board[r1][c1];
    board[r1][c1] = ' '; 

    return true; 
}