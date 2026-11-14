/* effect_instance_alloc: decomp-permuter's try (2026-11-14): 19 words differ from the original's, where src/effect_instance_alloc.c has 22.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
EffectInstance *effect_instance_alloc(void)
{
  EffectInstance *instance = effect_system.instance_free;
  int i;
  int new_var;
  if (instance == 0)
  {
    return 0;
  }
  effect_system.instance_free = instance->next;
  for (i = 0; i < 7; i++)
  {
    asm __volatile__("sq $0, %0" : "=m"(((char (*)[16]) instance)[i]));
  }

  new_var = effect_generation;
 do { } while (0);
  instance->generation = new_var;
  effect_generation = effect_generation + 1;
  if (effect_generation > 0x7fff)
  {
    effect_generation = 1;
  }
  return instance;
}
