#include "ext_nm.h"
#include "ext_mydefs.h"
#include <stdint.h>

static board list[B_LIST];
static unsigned int hash_v[B_LIST];
static int hash_num = 0;

static unsigned int hash_n(board *b);
static bool dfs_pc(board b);
static bool board_blk(board *b);
static bool hash_c(board *b);

bool solve(int seed)
{
   board board_f = randfill(seed);
   hash_cl();
   return dfs_pc(board_f);
}

bool take(board *p, pair z)
{
   if (p == NULL)
   {
      return false;
   }
   // w and h
   int aw = z.x1;
   int ah = z.y1;
   int bw = z.x2;
   int bh = z.y2;
   // check edge
   if (!WH_EDGE(ah, aw) || !WH_EDGE(bh, bw))
   {
      return false;
   }

   int A = p->b_s[ah][aw];
   int B = p->b_s[bh][bw];

   if ((A == 0 || B == 0 || (ah == bh && aw == bw)))
   {
      return false;
   }

   if (A != B && A + B != 10)
   {
      return false;
   }

   // 8_connect
   if (CONNECT_8(ah, bh, aw, bw))
   {
      p->b_s[ah][aw] = 0;
      p->b_s[bh][bw] = 0;
      return true;
   }

   if (!check_hw(p, ah, aw, bh, bw))
   {
      return false;
   }
   p->b_s[ah][aw] = 0;
   p->b_s[bh][bw] = 0;
   return true;
}

board randfill(int n)
{
   srand(n);
   board b_n;
   for (int h = 0; h < B_H; h++)
   {
      for (int w = 0; w < B_W; w++)
      {
         b_n.b_s[h][w] = (rand() % RAND_NUM) + 1;
      }
   }
   return b_n;
}

void test(void)
{
   board b = randfill(6);
   // edge
   assert(!take(&b, (pair){-1, 0, 0, 0}));
   assert(!take(&b, (pair){5, 0, 0, 0}));
   assert(!take(&b, (pair){0, 4, 0, 0}));
   assert(!take(&b, (pair){0, -1, 0, 0}));

   // 6 6 Horiz
   assert(take(&b, (pair){3, 0, 4, 0}));
   // 7 7 Vertical
   assert(take(&b, (pair){2, 1, 2, 2}));
   // 2 2 Vertical across gap
   assert(take(&b, (pair){1, 1, 3, 1}));
   assert(!take(&b, (pair){1, 3, 3, 3}));
   assert(!take(&b, (pair){0, 1, 2, 1}));
   assert(!take(&b, (pair){1, 0, 3, 2}));

   // positions reversed
   b = randfill(6);
   assert(take(&b, (pair){4, 0, 3, 0}));
   assert(take(&b, (pair){2, 2, 2, 1}));
   assert(take(&b, (pair){3, 1, 1, 1}));

   //! take
   assert(take(&b, (pair){4, 1, 4, 2}));
   // 0
   assert(!take(&b, (pair){2, 1, 2, 2}));
   // same
   assert(!take(&b, (pair){0, 0, 0, 0}));

   b = randfill(15);
   // 8 8 diagonal
   assert(take(&b, (pair){1, 2, 2, 3}));
   // 9 9 Horiz
   assert(take(&b, (pair){3, 0, 4, 0}));
   // 2 2 Vertical across gap
   assert(take(&b, (pair){1, 1, 0, 2}));
   assert(take(&b, (pair){0, 0, 2, 2}));
   assert(!take(&b, (pair){1, 2, 2, 3}));
   assert(!take(&b, (pair){0, 0, 0, 1}));
}

bool check_hw(board *p, int ah, int aw, int bh, int bw)
{
   int min_h = MIN(ah, bh);
   int max_h = MAX(ah, bh);
   int min_w = MIN(aw, bw);
   int max_w = MAX(aw, bw);
   // check v
   if (aw == bw)
   {
      for (int h = min_h + 1; h < max_h; h++)
      {
         if (p->b_s[h][aw] != 0)
         {
            return false;
         }
      }
      return true;
   }
   // check h
   if (ah == bh)
   {
      for (int w = min_w + 1; w < max_w; w++)
      {
         if (p->b_s[ah][w] != 0)
         {
            return false;
         }
      }
      return true;
   }
   // check d
   int h_g = MAX(ah, bh) - MIN(ah, bh);
   int w_g = MAX(aw, bw) - MIN(aw, bw);
   if (h_g != w_g)
   {
      return false;
   }

   int w_w;
   int w_n;
   if ((ah < bh && aw < bw) || (ah > bh && aw > bw))
   {
      w_w = 1;
   }
   else
   {
      w_w = -1;
   }

   if (min_h == ah)
   {
      w_n = aw;
   }
   else
   {
      w_n = bw;
   }

   for (int h = min_h + 1; h < max_h; h++)
   {
      w_n += w_w;
      if (w_n < 0 || w_n >= B_W)
      {
         return false;
      }
      if (p->b_s[h][w_n] != 0)
      {
         return false;
      }
   }
   return true;
}

static bool hash_c(board *b)
{
   unsigned int h = hash_n(b);
   for (int i = 0; i < hash_num; i++)
   {
      if (hash_v[i] == h)
      {
         bool board_eq = true;
         for (int h = 0; h < B_H && board_eq; h++)
         {
            for (int w = 0; w < B_W && board_eq; w++)
            {
               if (list[i].b_s[h][w] != b->b_s[h][w])
               {
                  board_eq = false;
               }
            }
         }
         if (board_eq)
         {
            return false;
         }
      }
   }
   if (hash_num < B_LIST)
   {
      hash_v[hash_num] = h;
      list[hash_num] = *b;
      hash_num++;
      return true;
   }
   return false;
}

static bool dfs_pc(board b)
{
   if (board_blk(&b))
   {
      return true;
   }
   if (!hash_c(&b))
   {
      return false;
   }
   for (int x = 0; x < B_SIZE; x++)
   {
      for (int y = 0; y < B_SIZE; y++)
      {
         int ah = x / B_W;
         int aw = x % B_W;
         int bh = y / B_W;
         int bw = y % B_W;

         board next = b;
         // rm
         if (take(&next, (pair){aw, ah, bw, bh}))
         {
            if (dfs_pc(next))
            {
               return true;
            }
         }
      }
   }
   return false;
}

void hash_cl(void)
{
   hash_num = 0;
}

static bool board_blk(board *b)
{
   for (int i = 0; i < B_SIZE; i++)
   {
      if (b->b_s[i / B_W][i % B_W])
         return false;
   }
   return true;
}

static unsigned int hash_n(board *b)
{
   int hash = HASH_5381;

   for (int i = 0; i < B_SIZE; i++)
   {
      hash = hash * HASH_33 + b->b_s[i / B_W][i % B_W];
   }
   return hash;
}

bool board_eq(board *a, board *b)
{
   for (int h = 0; h < B_H; h++)
   {
      for (int w = 0; w < B_W; w++)
      {
         if (a->b_s[h][w] != b->b_s[h][w])
         {
            return false;
         }
      }
   }
   return true;
}
