/* inventory_find_weapon: decomp-permuter's try (2026-11-14): 2 words differ from the original's, where src/inventory_find_weapon.c has 8.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
Weapon *inventory_find_weapon(int type)
{
  int i;
  for (i = 0; i < 20; i++)
  {
    Weapon *w = weapon_slots[i];
    if (w && (w->kind == type))
    {
      if (weapon_slots || type)
      {
        return w;
      }
      else
      {
        return w;
      }
    }
  }

  return 0;
}
