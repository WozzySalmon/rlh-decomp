/* effects_update: decomp-permuter's try (2026-11-15): 0 words differ from the original's, where src/effects_update.c has 6.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void effects_update(float step)
{
  EffectInstance *e = effect_system.active;
  EffectInstance *next;
  while (e != 0)
  {
    next = e->next;
    next = next;
    effect_update(e, step);
    if ((e->emitters == 0) && (e->particles == 0))
    {
      effect_stop(effect_handle_from_ptr(e), 0);
    }
    e = next;
  }

  return 0;
}
