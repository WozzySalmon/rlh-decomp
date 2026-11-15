/* creature_is_down: decomp-permuter's try (2026-11-15): 0 words differ from the original's, where src/creature_is_down.c has 13.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
int creature_is_down(Creature *creature)
{
  int state = creature->state;
  int new_var;
  new_var = ((state == 0x8000008) || (state == 0x8000027)) || (state == 0x1800000b);
  if (new_var)
  {
    return 1;
  }
  return 0;
}
