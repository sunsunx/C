#include "csa.h"
#include "mydefs.h"

csa *csa_init(void){
   csa *c = (csa *)malloc(sizeof(csa));
   if (c == NULL){
      return NULL;
   }
   c->b = NULL;
   c->n = 0;
   return c;
}

bool csa_get(csa *c, int idx, int *val){
   if (c == NULL || idx < 0 || val == NULL){
      return false;
   }

   unsigned int offset = idx / MSKLEN * MSKLEN;
   int in_num = idx % MSKLEN;

   block *b = b_isin(c, offset);
   if (b == NULL){
      return false;
   }
   if (!bit_and(b->msk, in_num)){
      return false;
   }
   int idx_f = bit_f(b->msk, in_num);
   *val = b->vals[idx_f];
   return true;
}

bool csa_set(csa *c, int idx, int val)
{
   if (c == NULL || idx < 0){
      return false;
   }
   unsigned int offset = idx / MSKLEN * MSKLEN;
   int in_num = idx % MSKLEN;
   int b_num = idx / MSKLEN;
   
   b_in(c, b_num);
   block *b = b_isin(c, offset);

   int cnt = bit_f(b->msk, in_num);
   int cnt_o = bit_f(b->msk, MSKLEN);
   int cnt_n = cnt_o + 1;

   if (bit_and(b->msk, in_num)){ // new msk
      b->vals[cnt] = val;
   }
   else{ // no, then ++
      b->vals = realloc(b->vals, cnt_n * sizeof(int));
      for (int i = cnt_o - 1; i >= cnt; i--){
         b->vals[i + 1] = b->vals[i];
      }
      b->vals[cnt] = val;
      b->msk = b->msk | (mask_t)1 << in_num;
   }
   return true;
}

void csa_tostring(csa *c, char *s)
{
   if (c == NULL){
      s[0] = '\0';
      return;
   }else{
      s[0] = '\0';
      int b_numb = 0;
      for (int i = 0; i < c->n; i++){
         if (bit_f(c->b[i].msk, MSKLEN) > 0){
            b_numb++;
         }
      }
      cont_f(s, b_numb); // front
      cont_e(c, s);      // end
   }
}

void csa_free(csa **l)
{
   if (l && *l){
      csa *c = *l;
      for (int i = 0; i < c->n; i++){
         free(c->b[i].vals);
      }
      free(c->b);
      free(c);
      *l = NULL;
   }
}

void test(void)
{
   csa *c = NULL;
   char str[BIGSTR];
   int n = 0;

   c = csa_init();
   csa_tostring(c, str);
   assert(!csa_get(c, 4, &n));
   assert(!csa_get(c, 5, &n));
   // ++
   assert(csa_set(c, 4, 30));
   assert(csa_set(c, 5, 40));
   assert(csa_set(c, 10, 50));
   assert(csa_set(c, 60, 80));

   // Getters
   assert(csa_get(c, 4, &n));
   assert(n == 30);
   assert(csa_get(c, 5, &n));
   assert(n == 40);
   assert(csa_get(c, 10, &n));
   assert(n == 50);
   assert(csa_get(c, 60, &n));
   assert(n == 80);
   csa_tostring(c, str);
   assert(strcmp(str, "1 block {4|[4]=30:"
                      "[5]=40:[10]=50:[60]=80}") == 0);
   
   // put same pos
   assert(csa_set(c, 60, 90));
   assert(csa_get(c, 60, &n));
   assert(n == 90);
   csa_tostring(c, str);
   assert(strcmp(str, "1 block {4|[4]=30:"
      "[5]=40:[10]=50:[60]=90}") == 0);

   // csa[i]=i*20
   for (int i = 0; i < 64; i++){
      assert(csa_set(c, i, i * 20));
      assert(csa_get(c, i, &n));
      assert(n == i * 20);
   }
   csa_free(&c);
   assert(c == NULL);

   // +500
   c = csa_init();
   csa_tostring(c, str);
   assert(strcmp(str, "0 blocks") == 0);
   assert(csa_set(c, 504, 30)); // 7
   assert(csa_set(c, 505, 40)); // 7
   assert(csa_set(c, 510, 50)); // 7
   assert(csa_set(c, 560, 80)); // 8
   assert(csa_get(c, 504, &n));
   assert(n == 30);
   assert(csa_get(c, 505, &n));
   assert(n == 40);
   assert(csa_get(c, 510, &n));
   assert(n == 50);
   assert(csa_get(c, 560, &n));
   assert(n == 80);
   csa_tostring(c, str);
   assert(strcmp(str, "2 blocks {3|[504]=30:"
                      "[505]=40:[510]=50}{1|[560]=80}") == 0);
   csa_free(&c);
   assert(c == NULL);

   //large 
   c = csa_init();
   assert(csa_set(c, 99999, 9999));
   assert(csa_get(c, 99999, &n));
   assert(n==9999);
   csa_tostring(c, str);
   assert(strcmp(str, "1 block {1|[99999]=9999}") == 0);

   csa_free(&c);
   assert(c == NULL);
#ifdef EXT
   // EXT foreach
   c = csa_init();
   int accumulator = 0;
   assert(csa_set(c, 10, 20));
   assert(csa_set(c, 60, 80));
   csa_foreach(sum_t, c, &accumulator);
   assert(accumulator == 100);
   csa_foreach(gap_t, c, &accumulator);
   assert(accumulator == 1);

   assert(csa_set(c, 66, 100));
   assert(csa_set(c, 130, 200));
   accumulator = 0;
   csa_foreach(sum_t, c, &accumulator);
   assert(accumulator == 400);
   csa_foreach(dblit_t, c, &accumulator);
   csa_tostring(c, str);
   assert(strcmp(str, "3 blocks {2|[10]=40:[60]=160}"
                      "{1|[66]=200}{1|[130]=400}") == 0);
   csa_foreach(gap_t, c, &accumulator);
   assert(accumulator != 1);

   // EXTE : delete
   assert(!csa_delete(c, 2));
   assert(csa_delete(c, 60));
   csa_tostring(c, str);
   assert(strcmp(str, "3 blocks {1|[10]=40}"
                      "{1|[66]=200}{1|[130]=400}") == 0);
   assert(csa_delete(c, 130));
   csa_tostring(c, str);
   assert(strcmp(str, "2 blocks {1|[10]=40}"
                      "{1|[66]=200}") == 0);
   assert(csa_delete(c, 10));
   csa_tostring(c, str);
   assert(strcmp(str, "1 block {1|[66]=200}") == 0);
   assert(csa_delete(c, 66));
   
   //not exist
   assert(!csa_delete(c, 67));
   assert(!csa_delete(c, 999));

   csa_tostring(c, str);
   assert(strcmp(str, "0 blocks") == 0);

   free(c);
#endif
}

#ifdef EXT
void csa_foreach(void (*func)(int *p, int *ac), csa *c, int *ac)
{
   if (c){
      for (int i = 0; i < c->n; i++){
         block *b = &c->b[i];
         for (int in_num = 0; in_num < MSKLEN; in_num++){
            if (bit_and(b->msk, in_num)){  //check
               int bit_idx = bit_f(b->msk, in_num);//num?
               func(&b->vals[bit_idx], ac);
            }
         }
      }
   }
}

bool csa_delete(csa *c, int idx)
{
   if (c == NULL || idx < 0){
      return false;
   }
   unsigned int offset = idx / MSKLEN * MSKLEN;
   int in_num = idx % MSKLEN;
   block *b = b_isin(c, offset);
   if (b==NULL){
      return false;
   }
   int cnt = bit_f(b->msk, in_num);
   int cnt_o = bit_f(b->msk, MSKLEN);  //orig
   int cnt_n = cnt_o - 1;  //new
   if (!bit_and(b->msk, in_num)){
      return false;
   }
   for (int i = cnt; i < cnt_o - 1; i++){
      b->vals[i] = b->vals[i + 1];
   }   
   if (cnt_n == 0){
      free(b->vals);
      b->vals = NULL;
   }
   else{
      b->vals = realloc(b->vals, cnt_n * sizeof(int));
   }
   b->msk = b->msk - ((mask_t)1 << in_num); //--
   return true;
}
#endif

block *b_isin(csa *c, unsigned int offset){
   if (c == NULL){
      return NULL;
   }

   for (int i = 0; i < c->n; i++){
      if (c->b[i].offset == offset){
         return &c->b[i];
      }
   }
   return NULL;
}

// and + left shift
bool bit_and(mask_t msk, int in_num){
   if ((msk & (mask_t)1 << in_num) != 0){
      return true;
   }
   return false;
}

// cnt bit 1
int bit_f(mask_t msk, int in_num){
   int cnt = 0;
   for (int i = 0; i < in_num; i++){
      if (bit_and(msk, i)){
         cnt++;
      }
   }
   return cnt;
}

void b_in(csa *c, int b_num)
{
   if (b_num < c->n){
      return;
   }

   int o_n = c->n;
   c->n = b_num + 1;

   c->b = realloc(c->b, c->n * sizeof(block));

   for (int i = o_n; i < c->n; i++){
      c->b[i].vals = NULL;
      c->b[i].msk = 0;
      c->b[i].offset = i * MSKLEN;
   }
}

void cont_f(char *s, int b_numb)
{

   if (b_numb == 0){
      sprintf(s, "0 blocks");
   }
   else if (b_numb == 1){
      sprintf(s, "1 block ");
   }
   else if (b_numb > 1){
      sprintf(s, "%d blocks ", b_numb);
   }
}

void cont_e(csa *c, char *s){
   char tmp[MSKLEN];
   for (int i = 0; i < c->n; i++){
      block *b = &c->b[i];
      int cnt = bit_f(b->msk, MSKLEN);

      if (cnt > 0){
         sprintf(tmp, "{%d|", cnt);
         strcat(s, tmp);
         int p_num = 0;
         for (int in_num = 0; in_num < MSKLEN; in_num++){
            if (bit_and(b->msk, in_num)){
               int idx = b->offset + in_num;
               int bit_idx = bit_f(b->msk, in_num);

               if (p_num > 0){
                  strcat(s, ":");
               }
               sprintf(tmp, "[%d]=%d",
                       idx, b->vals[bit_idx]);
               strcat(s, tmp);
               p_num++;
            }
         }
         strcat(s, "}");
      }
   }
}

void sum_t(int *p, int *ac){
   *ac += *p;
}

void dblit_t(int *p, int *ac){
   *ac = 0;
   *p *= 2;
}

void gap_t(int *p, int *ac){
   static int *prv = NULL;
   *ac = (int)(p - prv);
   prv = p;
}
