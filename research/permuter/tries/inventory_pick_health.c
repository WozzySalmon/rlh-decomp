/* inventory_pick_health: the least of decomp-permuter's try that matches the original word for word (minimise.py), where src/inventory_pick_health.c had 9 words differing.
 * Not a file for src/: the permuter's formatting, macros expanded, no comments. The change it shows is made in the src file
 * by hand (research/permuter/README.md). */
Actor *inventory_pick_health(void)
{
  Actor *best;
  SpecialItemData *best_data;
  int i;
  best = 0;
  for (i = 0; i < 40; i++)
  {
    Actor *item = (Actor *) item_table[i];
    SpecialItemData *data;
    if ((item == 0) || (item->kind != 0x17))
    {
      continue;
    }
    data = (SpecialItemData *) (((char *) item) + 0x168);
    if (best == 0)
    {
      best = item;
      best_data = data;
    }
    else
      if (data->amount > best_data->amount)
    {
      best = item;
      best_data = data;
    }
  }

  return best;
}
