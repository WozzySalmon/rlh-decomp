/* inventory_weapon_by_order: decomp-permuter's try (2026-11-15): 1 words differ from the original's, where src/inventory_weapon_by_order.c has 8.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
Weapon *inventory_weapon_by_order(int order)
{
  int i;
  Weapon **new_var2;
  int new_var;
  new_var2 = weapon_slots;
  do
  {
    for (i = 0; i < 20; i++)
    {
      Weapon *w = new_var2[i];
      if (w && (w->slot == ((unsigned char) order)))
      {
        return w;
      }
    }

    return new_var = 0;
  }
  while (0);
}
