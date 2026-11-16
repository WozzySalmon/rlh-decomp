/* inventory_free_all: decomp-permuter's try (2026-11-16): 0 words differ from the original's, where src/inventory_free_all.c has 16.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void inventory_free_all(void)
{
  int i;
  int new_var;
  int n;
  for (i = 0; i < 40; i++)
  {
    if (item_table[i])
    {
      actor_free(&item_table[i]->actor);
    }
    item_table[i] = 0;
  }

  for (i = 0; i < 20; i++)
  {
    if (item_table[40 + i])
    {
      actor_free(&item_table[40 + i]->actor);
    }
    item_table[40 + i] = 0;
    ((int *) item_table)[60 + i] = 0;
  }

  new_var = -1;
  for (n = 2; n >= 0; n--)
  {
    ((struct InventoryTables *) item_table)->classes[i = n] = new_var;
  }

}
