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
#define HASH_33 33
#define HASH_5381 5381

#define MIN(x, y) (x < y ? x : y)
#define MAX(x, y) (x > y ? x : y)

#define WH_EDGE(h, w) \
   (h >= 0 && h < B_H && w >= 0 && w < B_W)

#define CONNECT_8(ah, bh, aw, bw)      \
   ((ah - bh >= -1 && ah - bh <= 1) && \
    (aw - bw >= -1 && aw - bw <= 1) && \
    (ah != bh || aw != bw))

struct board
{
   unsigned char b_s[B_H][B_W];
};
typedef struct board board;

void hash_cl(void);
bool check_hw(board *p, int ah, int aw, int bh, int bw);
