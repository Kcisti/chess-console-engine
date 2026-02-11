#ifndef BOARD_H
#define BOARD_H

void new_plyrs(char pplayers[2][20]);

void new_board(char *pos_board[9][9]);

int upd_game(char *pos_board[9][9],
    char *mov_board[8][8],char pplayers[2][20],
    int *movemt);

#endif
