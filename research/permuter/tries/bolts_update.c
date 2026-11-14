/* bolts_update: decomp-permuter's try (2026-11-14): 0 words differ from the original's, where src/bolts_update.c has 26.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
volatile short bolts_update(float step)
{
  float new_var;
  Bolt *bolt;
  Bolt *next;
  for (bolt = bolt_pool.active; bolt != 0; bolt = next)
  {
    next = bolt->next;
    bolt_advance_timer(bolt, step);
    new_var = bolt->age;
    if (bolt->life <= new_var)
    {
      Bolt **link;
      *bolt->prev_link = (*bolt).next;
      if (bolt->next != 0)
      {
        bolt->next->prev_link = bolt->prev_link;
      }
      bolt->next = bolt_pool.free;
      bolt_pool.free = bolt;
      bolt->prev_link = 0;
      bolt->generation = 0;
    }
  }

  return 0;
}
