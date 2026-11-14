/* effect_instance_free: the least of decomp-permuter's try that matches the original word for word (minimise.py), where src/effect_instance_free.c had 2 words differing.
 * Not a file for src/: the permuter's formatting, macros expanded, no comments. The change it shows is made in the src file
 * by hand (research/permuter/README.md). */
void effect_instance_free(EffectInstance *instance)
{
  EffectInstance *new_var;
  instance->generation = 0;
  new_var = effect_system.instance_free;
  instance->next = new_var;
 do { effect_system.instance_free = instance; } while (0);
}
