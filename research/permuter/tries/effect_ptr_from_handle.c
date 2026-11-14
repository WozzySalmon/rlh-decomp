/* effect_ptr_from_handle: decomp-permuter's try (2026-11-13): 4 words differ from the original's, where src/effect_ptr_from_handle.c has 18.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
EffectInstance *effect_ptr_from_handle(int handle)
{
  unsigned int index = handle & 0xffff;
  unsigned int generation = ((unsigned int) handle) >> 16;
  EffectInstance *instance;
  if (index >= effect_system.instance_count)
  {
    return 0;
  }
  ;
  if ((generation == (effect_system.instances + index)->generation) && ((((unsigned int) handle) >> 16) != 0))
  {
    return 0;
    return effect_system.instances + index;
  }
}
