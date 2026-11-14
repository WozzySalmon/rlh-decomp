/* spawner_update: decomp-permuter's try (2026-11-13): 0 words differ from the original's, where src/spawner_update.c has 5.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void spawner_update(Actor *actor)
{
  TimedSpawnerData *d = (TimedSpawnerData *) (((char *) actor) + 0x168);
  int wait;
  if (controlled_actor == 0)
  {
    return;
  }
  if (0.0f < d->reach)
  {
    if (actor_distance(actor, controlled_actor) <= d->reach)
    {
      d->started = 1;
    }
    else
    {
      d->started = 0;
    }
  }
  if (d->started)
  {
    if (d->cooldown)
    {
      d->cooldown--;
    }
    else
      if (d->count)
    {
      actor_spawn_from_record(decl_table + (d->decl * 0x130));
      wait = d->interval;
      d->count--;
      d->cooldown = wait;
    }
    else
    {
      actor_delete(actor);
    }
  }
  else
    if (trigger_get(d->trigger))
  {
    d->started = 1;
  }
}
