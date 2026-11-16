/* creature_ignite: decomp-permuter's try (2026-11-16): 31 words differ from the original's, where src/creature_ignite.c has 36.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void creature_ignite(float scale, Creature *creature, int count, int effect)
{
  BurnEntry *e;
  int *p;
  Creature *new_var;
  int *words;
  int i;
  int j;
  int n;
  for (i = 0; i < 8; i++)
  {
    if (creature_burn_table[i].creature == creature)
    {
      creature_extinguish(&creature_burn_table[i]);
    }
  }

  e = creature_burn_table;
  p = (int *) e;
  p = p + 12;
  i = 0;
  new_var = creature;
  while ((*p) != 0)
  {
    i++;
    p += 13;
  }

  if (i == 8)
  {
    return;
  }
  n = (count > 9) ? (count) : (10);
  words = (int *) (&creature_burn_table[i]);
  words[12] = 1;
  ((int *) (&creature_burn_table[i]))[1] = n;
  creature_burn_table[i].creature = new_var;
  for (j = 0; j < ((int *) (&creature_burn_table[i]))[1]; j++)
  {
    ((int *) (&creature_burn_table[i]))[2 + j] = effect_start((Actor *) creature, effect, scale, 0, 1, creature_burn_joints[j]);
  }

}
