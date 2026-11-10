/* inventory_clear: the least of decomp-permuter's try that matches the original word for word (minimise.py), where src/inventory_clear.c had 1 words differing.
 * Not a file for src/: the permuter's formatting, macros expanded, no comments. The change it shows is made in the src file
 * by hand (research/permuter/README.md). */
void inventory_clear(void)
{
  int new_var;
  int i;
  new_var = 80;
  for (i = 39; i >= 0; i--)
  {
    item_table[i] = 0;
  }

  for (i = 0; i < 20; i++)
  {
    item_table[40 + i] = 0;
    ((int *) item_table)[60 + i] = 0;
  }

  for (i = 0; i < 3; i++)
  {
    ((int *) item_table)[new_var + i] = -1;
  }

}
