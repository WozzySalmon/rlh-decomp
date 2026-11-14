/* effect_instance_free: decomp-permuter's try (2026-11-14): 0 words differ from the original's, where src/effect_instance_free.c has 2.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void effect_instance_free(EffectInstance *instance)
{
  EffectInstance *new_var;
  instance->generation = 0;
  new_var = effect_system.instance_free;
  instance->next = new_var;
 do { effect_system.instance_free = instance; } while (0);
}
