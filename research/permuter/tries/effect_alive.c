/* effect_alive: decomp-permuter's try (2026-11-16): 0 words differ from the original's, where src/effect_alive.c has 18.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
int effect_alive(int handle)
{
  unsigned int index = handle & 0xffff;
  int new_var;
  EffectInstance *new_var3;
  unsigned int generation = ((unsigned int) handle) >> 16;
  int new_var2;
  if (((int) index) > ((int) effect_system.instance_count))
  {
    return 2;
  }
  new_var3 = &effect_system.instances[index];
  new_var2 = (*new_var3).generation != generation;
  if (new_var2)
  {
    if (1)
    {
      return 2;
    }
  }
  if (generation == 0)
  {
    if (new_var || index)
    {
      return 2;
    }
    else
    {
      return 2;
    }
  }
  new_var = 0;
  return new_var;
}
