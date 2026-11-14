/* effects_update: the least of decomp-permuter's try that matches the original word for word (minimise.py), where src/effects_update.c had 6 words differing.
 * Not a file for src/: the permuter's formatting, macros expanded, no comments. The change it shows is made in the src file
 * by hand (research/permuter/README.md). */
void effects_update(float step)
{
  EffectInstance *e = effect_system.active;
  EffectInstance *next;
  while (e != 0)
  {
    next = e->next;
    effect_update(e, step);
    if ((e->emitters == 0) && (e->particles == 0))
    {
      effect_stop(effect_handle_from_ptr(e), 0);
    }
    e = next;
  }

  return 0;
}
