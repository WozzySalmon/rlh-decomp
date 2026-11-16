/* inventory_clear: decomp-permuter's try (2026-11-16): 0 words differ from the original's, where src/inventory_clear.c has 1.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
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
