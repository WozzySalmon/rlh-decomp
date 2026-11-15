/* girder_update: decomp-permuter's try (2026-11-15): 21 words differ from the original's, where src/girder_update.c has 24.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void girder_update(Actor *actor)
{
  GirderData *g = (GirderData *) (((char *) actor) + 0x168);
  Actor *new_var;
  unsigned long new_var2;
  new_var2 = g->state == 0;
  if (new_var2)
  {
    if (trigger_get(g->trigger))
    {
      new_var = actor;
      girder_start_fall(new_var);
      g->state = 1;
    }
  }
  else
    if (g->state == 1)
  {
    if (girder_fall_step(actor))
    {
      g->state = 2;
    }
    girder_falling = 0;
  }
}
