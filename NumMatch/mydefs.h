#pragma once

/* Put other #includes here,
   your struct board, helper function
   prototypes etc.
*/

#define B_LIST 100000
#define B_W 5
#define B_H 4
#define RAND_NUM 9
#define B_SIZE 20 // 4*5 (B_H*B_W)

#define MIN(x, y) (x < y ? x : y)
#define MAX(x, y) (x > y ? x : y)

struct board
{
   int b_s[B_H][B_W];
};
typedef struct board board;

bool wh_edge(int h, int w);
bool connect_8(int ah, int bh, int aw, int bw);
bool check_hw(board *p, int ah, int aw, int bh, int bw);
bool board_pc(board list[], int f, int e);
bool solve_f(board b);
bool board_check_pc(board board_f, board board_c);
bool board_dou(board board_c, board list[], int e);
