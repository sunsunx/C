#include "nm.h"

static board list[B_LIST];

bool solve(int seed)
{
   list[0] = randfill(seed);
   int f = 0;
   int e = 1;

   if (solve_f(list[0])){
      return true;
   }
   return board_pc(list, f, e);
}

bool take(board *p, pair z)
{
   if (p == NULL){
      return false;
   }
   // w and h
   int aw = z.x1;int ah = z.y1;
   int bw = z.x2;int bh = z.y2;
   // check edge
   if (aw < 0 || aw >= B_W || bw < 0 || bw >= B_W ||
       ah < 0 || ah >= B_H || bh < 0 || bh >= B_H){
      return false;
   }

   int A = p->b_s[ah][aw];
   int B = p->b_s[bh][bw];

   if ((A == 0 || B == 0 || (ah == bh && aw == bw))){
      return false;
   }

   if (A != B && A + B != 10){
      return false;
   }

   // 8_connect
   if ((ah - bh >= -1 && ah - bh <= 1) &&
       (aw - bw >= -1 && aw - bw <= 1) &&
       (ah != bh || aw != bw)){

      p->b_s[ah][aw] = 0;
      p->b_s[bh][bw] = 0;
      return true;
   }

   if (!check_hw(p, ah, aw, bh, bw)){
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
   for (int h = 0; h < B_H; h++){
      for (int w = 0; w < B_W; w++){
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

   // 6 6 H
   assert(take(&b, (pair){3, 0, 4, 0}));
   // 7 7 V
   assert(take(&b, (pair){2, 1, 2, 2}));
   // 2 2 V across gap
   assert(take(&b, (pair){1, 1, 3, 1}));
   assert(!take(&b, (pair){1, 3, 3, 3}));
   assert(!take(&b, (pair){0, 1, 2, 1}));
   assert(!take(&b, (pair){1, 0, 3, 2}));

   // positions reversed
   b = randfill(6);
   assert(take(&b, (pair){4, 0, 3, 0}));
   assert(take(&b, (pair){2, 2, 2, 1}));
   assert(take(&b, (pair){3, 1, 1, 1}));
   assert(take(&b, (pair){4, 1, 4, 2}));
   // 0
   assert(!take(&b, (pair){2, 1, 2, 2}));
   // same
   assert(!take(&b, (pair){0, 0, 0, 0}));

   b = randfill(15);
   // 8 8 D
   assert(take(&b, (pair){1, 2, 2, 3}));
   // 9 9 H
   assert(take(&b, (pair){3, 0, 4, 0}));
   // 2 2 V across gap
   assert(take(&b, (pair){1, 1, 0, 2}));
   assert(take(&b, (pair){0, 0, 2, 2}));
   assert(!take(&b, (pair){1, 2, 2, 3}));
   assert(!take(&b, (pair){0, 0, 0, 1}));
}

bool check_hw(board *p, int ah, int aw, int bh, int bw)
{
   int min_h = MIN(ah, bh);int max_h = MAX(ah, bh);
   int min_w = MIN(aw, bw);int max_w = MAX(aw, bw);
   // check v
   if (aw == bw){
      for (int h = min_h + 1; h < max_h; h++){
         if (p->b_s[h][aw] != 0){
            return false;}
      }
      return true;
   }
   // check h
   if (ah == bh){
      for (int w = min_w + 1; w < max_w; w++){
         if (p->b_s[ah][w] != 0){
            return false;}
      }
      return true;
   }
   // check d
   int h_g = MAX(ah, bh) - MIN(ah, bh);
   int w_g = MAX(aw, bw) - MIN(aw, bw);
   if (h_g != w_g){return false;}

   int w_w; int w_n;
   if ((ah < bh && aw < bw) || (ah > bh && aw > bw)){
      w_w = 1;
   }
   else {
      w_w = -1;
   }

   if (min_h == ah){
      w_n = aw;
   }
   else {
      w_n = bw;
   }

   for (int h = min_h + 1; h < max_h; h++){
      w_n += w_w;
      if (w_n < 0 || w_n >= B_W) {
         return false;
      }
      if (p->b_s[h][w_n] != 0) {
         return false;
      }
   }
   return true;
}

bool board_pc(board list[], int f, int e)
{
   while (f < e){
      board board_f = list[f];
      f++;
      for (int ah = 0; ah < B_H; ah++){
         for (int aw = 0; aw < B_W; aw++){
            for (int bh = 0; bh < B_H; bh++){
               for (int bw = 0; bw < B_W; bw++){

                  if (ah != bh || aw != bw){
                     board board_c = board_f;
                     pair z = (pair){aw, ah, bw, bh};

                     if (take(&board_c, z)){   // rm
                        if (solve_f(board_c)){
                           return true;
                        }
                        if (!board_dou(board_c, list, e)){
                           if (e < B_LIST){    //++
                              list[e] = board_c;
                              e++;
                           }
                        }
                     }
                  }
               }
            }
         }
      }
   }
   return false;
}

bool solve_f(board b) // complete board
{
   for (int h = 0; h < B_H; h++){
      for (int w = 0; w < B_W; w++){
         if (b.b_s[h][w] != 0){
            return false;
         }
      }
   }
   return true;
}

bool board_check_pc(board board_f, board board_c)
{
   for (int h = 0; h < B_H; h++){
      for (int w = 0; w < B_W; w++){
         if (board_f.b_s[h][w] != board_c.b_s[h][w]){
            return false;
         }
      }
   }
   return true;
}

bool board_dou(board board_c, board list[], int e)
{
   for (int i = 0; i < e; i++){
      if (board_check_pc(board_c, list[i])){
         return true;
      }
   }
   return false;
}
