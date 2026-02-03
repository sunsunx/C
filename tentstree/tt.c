#include "tentstrees.h"

bool rule1(board *p);
bool rule2(board *p);
bool rule3(board *p);
bool rule4(board *p);
bool rule5(board *p);
bool check_s(board *p);

void test(void)
{

   // test 0 - 9
#if BSIZE == 0
   board b;
   char s[BSIZE * (BSIZE + 1)];
   assert(inputboard("", "", "", &b) == false);
#endif

#if BSIZE == 1
   board b;
   assert(inputboard("*", "1", "0", &b) == false);
   assert(inputboard(" ", "0", "0", &b) == true);
   assert(inputboard(" ", "1", "0", &b) == false);
#endif

#if BSIZE == 2
   board b;
   assert(inputboard("* | *", "11", "11", &b) == true);
   assert(inputboard("* |   ", "01", "01", &b) == false);
   assert(inputboard("* | 0", "01", "01", &b) == false);
#endif

#if BSIZE == 3
   board b;
   assert(inputboard("  *|  *|   ", "011", "101", &b) == true);
   assert(inputboard("  *|  *|. *", "001", "001", &b) == false);
   assert(inputboard("  *|  *|  *", "001", "NULL", &b) == false);
#endif

#if BSIZE == 4
   board b;
   assert(inputboard("  * |  * |  * | *  ", "1111", "1111", &b) == true);
   assert(inputboard("  * |  * /  * | *  ", "1111", "1111", &b) == false);
   assert(inputboard("  +*|   *|   *| *  ", "1111", "1111", &b) == false);
#endif

#if BSIZE == 5
   board b;
   char s[BSIZE * (BSIZE + 1)];
   assert(inputboard("* *  | *   |* *  |    |     ", "11231", "11211", &b) == false);
   assert(inputboard("* *  | *   |* *  | *   |     ", "12201", "12201", &b) == true);
   assert(inputboard("  *  |  *  |      |     |    *", "12211", "21211", &b) == false);

   // Solvable
   assert(inputboard("*   *|     |    *|   * |     ", "10021", "12001", &b) == true);
   assert(solve(&b) == true);
   assert(board2str(b, s));
   assert(strcmp("*..+*|+...+|....*|...*.|...+.", s) == 0);
#endif

#if BSIZE == 6
   board b;
   assert(inputboard("    * | *   *|   *  |   *  |      |*   * ", " ", "202012", &b) == false);
   assert(inputboard("    * | *   *|   *  |   *  |      |*   * ", "021103", " ", &b) == false);
   assert(inputboard("    * | *   *|   *  |   *  |      |*   * ", "021103", "202012", &b) == true);
   assert(inputboard("    * | *   *|   *  |   *  |      |*   * ", "021103", "2020122", &b) == false);
   assert(inputboard("    * | *   *|   *  |   *  |      |*   *  ", "021103", "202012", &b) == false);
#endif

#if BSIZE == 7
   board b;
   char s[BSIZE * (BSIZE + 1)];
   assert(inputboard("    *  | *   * |   *   |   *   |       |*   *  |      *", "0211121", "2010112", &b) == false);
   assert(inputboard("    *  | *   * |   *   |   *   |       |*   *  |      *", "0211031", "2011112", &b) == true);
   assert(inputboard("    *  | *   * |   *   |   *   |    .  |*   *  |      *", "0211121", "2010122", &b) == false);
   // not Solvable
   assert(inputboard("*  *   |  *    |   **  | *     |    *  |  *   *|*  *   ", "1231031", "1201322", &b) == true);
   assert(solve(&b) == false);
   assert(board2str(b, s));
   assert(strcmp("*  *...|  * ...|...**..| *  ...|.   *  |  * . *|*  *.. ", s) == 0);
#endif

#if BSIZE == 8
   board b;
   char s[BSIZE * (BSIZE + 1)];
   assert(inputboard("     *  | *    * |    *   |    *   |        |*    *  |      * |        ", "02111111", "02111111", &b) == true);
   assert(inputboard("     *  | *    * |    *   |    *   |        |*    * |     * |        ", "02111111", "02111111", &b) == false);
   assert(inputboard("     *  | *    * |    *   |    *   |        |*    *  |      * |        ", "NULL", "20210122", &b) == false);

   // Solvable
   assert(inputboard("   *    | *      |        | **     | *   ** |*    *  | *      |    *  *", "30402030", "11122131", &b) == true);
   assert(solve(&b) == true);
   assert(board2str(b, s));
   assert(strcmp("..+*....|+*......|..+.....|+**...+.|.*+.+**.|*....*+.|+*+.+...|....*.+*", s) == 0);
#endif

#if BSIZE == 9
   board b;
   assert(inputboard("      *  | *     * |     *   |     *   |         |*     *  |      *  |   ***   |      *  ", "021122112", "021122112", &b) == true);
   assert(inputboard("      *  | *     * |     *   |     *   |         |*     *  |      *  |   ***    |      *  ", "021122112", "021122112", &b) == false);
   assert(inputboard("      *  | *     * |     *   |     *   |    1    |*     *  |      *  |   ***   |      *  ", "021122112", "021122112", &b) == false);
#endif
}

bool inputboard(char *s, char *top, char *side, board *p)
{
   int s_len = strlen(s);
   int top_len = strlen(top);
   int side_len = strlen(side);
   int tents_r = 0;
   int tents_c = 0;

   if (s == NULL || top == NULL || side == NULL || p == NULL)
   {
      return false;
   }

   if (side_len != BSIZE || top_len != BSIZE || s_len != (BSIZE * BSIZE) + BSIZE - 1)
   {
      return false;
   }

   for (int i = 0; i < BSIZE; i++)
   {
      p->tents_col[i] = top[i] - '0';
      tents_c += p->tents_col[i];
   }
   for (int j = 0; j < BSIZE; j++)
   {
      p->tents_row[j] = side[j] - '0';
      tents_r += p->tents_row[j];
   }

   if (tents_r != tents_c)
   {
      return false;
   }

   int s_num = 0;
   for (int i = 0; i < BSIZE; i++)
   {
      if (i > 0)
      {
         if (s[s_num] != '|')
         {
            return false;
         }
         s_num++;
      }

      for (int j = 0; j < BSIZE; j++)
      {
         char cur_word = s[s_num];
         if (cur_word != ' ' && cur_word != '*' && cur_word != '|')
         {
            return false;
         }
         p->f[i][j] = cur_word;
         s_num++;
      }
   }
   int tree_num = 0;
   for (int i = 0; i < BSIZE; i++)
   {
      for (int j = 0; j < BSIZE; j++)
      {
         if (p->f[i][j] == '*')
            tree_num++;
      }
   }

   if (tents_r != tree_num)
   {
      return false;
   }

   return true;
}

bool solve(board *p)
{
   bool revise = false;
   do
   {
      revise = false;
      if (rule1(p))
      {
         revise = true;
      }
      if (rule2(p))
      {
         revise = true;
      }
      if (rule4(p))
      {
         revise = true;
      }
      if (rule3(p))
      {
         revise = true;
      }
      if (rule5(p))
      {
         revise = true;
      }
   } while (revise);

   return check_s(p);
}

bool board2str(board b, char *s)
{
   if (s == NULL)
   {
      return false;
   }
   int s_num = 0;
   for (int i = 0; i < BSIZE; i++)
   {
      if (i > 0)
      {
         s[s_num] = '|';
         s_num++;
      }

      for (int j = 0; j < BSIZE; j++)
      {
         s[s_num] = b.f[i][j];
         s_num++;
      }
   }
   s[s_num] = '\0';

   return true;
}

bool rule1(board *p)
{
   bool revise = false;

   for (int i = 0; i < BSIZE; i++)
   {
      int t_row = 0; // tent_number_row

      for (int j = 0; j < BSIZE; j++)
      {
         if (p->f[i][j] == '+')
         {
            t_row++;
         }
      }
      if (t_row == p->tents_row[i])
      {
         for (int j = 0; j < BSIZE; j++)
         {
            if (p->f[i][j] == ' ')
            {
               p->f[i][j] = '.';
               revise = true;
            }
         }
      }
   }

   for (int j = 0; j < BSIZE; j++)
   {
      int t_col = 0; // tent_number_col
      for (int i = 0; i < BSIZE; i++)
      {
         if (p->f[i][j] == '+')
         {
            t_col++;
         }
      }

      if (t_col == p->tents_col[j])
      {
         for (int i = 0; i < BSIZE; i++)
         {
            if (p->f[i][j] == ' ')
            {
               p->f[i][j] = '.';
               revise = true;
            }
         }
      }
   }
   return revise;
}

bool rule2(board *p)
{
   bool revise = false;
   for (int i = 0; i < BSIZE; i++)
   {
      for (int j = 0; j < BSIZE; j++)
      {
         if (p->f[i][j] == ' ')
         {
            bool rule_2 = true;
            if (i > 0 && p->f[i - 1][j] == '*')
            {
               rule_2 = false;
            }
            if (j > 0 && p->f[i][j - 1] == '*')
            {
               rule_2 = false;
            }
            if (i < BSIZE - 1 && p->f[i + 1][j] == '*')
            {
               rule_2 = false;
            }
            if (j < BSIZE - 1 && p->f[i][j + 1] == '*')
            {
               rule_2 = false;
            }
            if (rule_2 == true)
            {
               p->f[i][j] = '.';
               revise = true;
            }
         }
      }
   }
   return revise;
}

bool rule3(board *p)
{
   bool revise = false;

   for (int i = 0; i < BSIZE; i++)
   {
      int unk_row = 0;
      int t_row = 0;

      for (int j = 0; j < BSIZE; j++)
      {
         if (p->f[i][j] == ' ')
         {
            unk_row++;
         }

         if (p->f[i][j] == '+')
         {
            t_row++;
         }
      }

      if (unk_row == p->tents_row[i] - t_row)
      {
         for (int j = 0; j < BSIZE; j++)
         {
            if (p->f[i][j] == ' ')
            {
               p->f[i][j] = '+';
               revise = true;
            }
         }
      }
   }
   for (int j = 0; j < BSIZE; j++)
   {
      int unk_col = 0;
      int t_col = 0;

      for (int i = 0; i < BSIZE; i++)
      {
         if (p->f[i][j] == ' ')
         {
            unk_col++;
         }
         if (p->f[i][j] == '+')
         {
            t_col++;
         }
      }

      if (unk_col == p->tents_col[j] - t_col)
      {
         for (int i = 0; i < BSIZE; i++)
         {
            if (p->f[i][j] == ' ')
            {
               p->f[i][j] = '+';
               revise = true;
            }
         }
      }
   }
   return revise;
}

bool rule4(board *p)
{
   bool revise = false;

   for (int i = 0; i < BSIZE; i++)
   {
      for (int j = 0; j < BSIZE; j++)
      {
         if (p->f[i][j] == ' ')
         {
            bool rule_4 = false;

            if ((i > 0 && j > 0) && p->f[i - 1][j - 1] == '+')
            {
               rule_4 = true;
            }
            if (i > 0 && p->f[i - 1][j] == '+')
            {
               rule_4 = true;
            }
            if ((i > 0 && j < (BSIZE - 1)) && p->f[i - 1][j + 1] == '+')
            {
               rule_4 = true;
            }

            if (j > 0 && p->f[i][j - 1] == '+')
            {
               rule_4 = true;
            }
            if ((j > 0 && i < (BSIZE - 1)) && p->f[i + 1][j - 1] == '+')
            {
               rule_4 = true;
            }
            if (i < BSIZE - 1 && p->f[i + 1][j] == '+')
            {
               rule_4 = true;
            }
            if ((i < BSIZE - 1 && j < (BSIZE - 1)) && p->f[i + 1][j + 1] == '+')
            {
               rule_4 = true;
            }
            if ((j < BSIZE - 1) && p->f[i][j + 1] == '+')
            {
               rule_4 = true;
            }
            if (rule_4 == true)
            {
               p->f[i][j] = '.';
               revise = true;
            }
         }
      }
   }
   return revise;
}

bool rule5(board *p)
{
   bool revise = false;

   for (int i = 0; i < BSIZE; i++)
   {
      for (int j = 0; j < BSIZE; j++)
      {
         if (p->f[i][j] == '*')
         {
            int unk_num = 0;
            int t_num = 0;
            int t_i;
            int t_j;

            if (i > 0 && (p->f[i - 1][j] == ' '))
            {
               unk_num++;
               t_i = i - 1;
               t_j = j;
            }
            if (i < BSIZE - 1 && (p->f[i + 1][j] == ' '))
            {
               unk_num++;
               t_i = i + 1;
               t_j = j;
            }
            if (j > 0 && (p->f[i][j - 1] == ' '))
            {
               unk_num++;
               t_i = i;
               t_j = j - 1;
            }
            if (j < BSIZE - 1 && (p->f[i][j + 1] == ' '))
            {
               unk_num++;
               t_i = i;
               t_j = j + 1;
            }

            // tent
            if (i > 0 && p->f[i - 1][j] == '+')
            {
               t_num++;
            }
            if (i < BSIZE - 1 && p->f[i + 1][j] == '+')
            {
               t_num++;
            }
            if (j > 0 && p->f[i][j - 1] == '+')
            {
               t_num++;
            }
            if (j < BSIZE - 1 && p->f[i][j + 1] == '+')
            {
               t_num++;
            }

            if ((unk_num == 1 && t_num == 0))
            {
               p->f[t_i][t_j] = '+';
               revise = true;
            }
         }
      }
   }
   return revise;
}

bool check_s(board *p)
{
   for (int i = 0; i < BSIZE; i++)
   {
      for (int j = 0; j < BSIZE; j++)
      {
         if (p->f[i][j] == ' ')
         {
            return false;
         }
      }
   }
   return true;
}