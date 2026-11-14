/* creature_is_down: the least of decomp-permuter's try that matches the original word for word (minimise.py), where src/creature_is_down.c had 13 words differing.
 * Not a file for src/: the permuter's formatting, macros expanded, no comments. The change it shows is made in the src file
 * by hand (research/permuter/README.md). */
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
