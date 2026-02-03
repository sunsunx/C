#pragma once

// Prototypes for other "private" functions etc.

#define BIGSTR 100000

block *b_isin(csa *c, unsigned int offset);
bool bit_and(mask_t msk, int in_num);
int bit_f(mask_t msk, int in_num);
void b_in(csa *c, int b_num);
void cont_f(char *s, int b_numb);
void cont_e(csa *c, char *s);
// test
void sum_t(int *p, int *ac);
void dblit_t(int *p, int *ac);
void gap_t(int *p, int *ac);
