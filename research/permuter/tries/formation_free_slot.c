/* formation_free_slot: decomp-permuter's try (2026-11-16): 28 words differ from the original's, where src/formation_free_slot.c has 30.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
int formation_free_slot(Creature *creature)
{
  int first_free = -1;
  struct Creature *new_var;
  int new_var2;
  int i;
  new_var2 = 0;
  if (formation_nodes[new_var2].creature == creature)
  {
    return new_var2;
  }
  for (i = new_var2;;)
  {
    if ((formation_nodes[i].creature == new_var2) && (first_free < 0))
    {
      first_free = i;
    }
    i++;
    if (i >= 64)
    {
      break;
    }
    if (formation_nodes[i].creature == creature)
    {
      break;
 do { } while (0);
    }
  }

  new_var = formation_nodes[i].creature;
  if (new_var != creature)
  {
    return first_free;
  }
  return i;
}
