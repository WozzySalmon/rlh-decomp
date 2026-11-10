/* spawner_update: the least of decomp-permuter's try that matches the original word for word (minimise.py), where src/spawner_update.c had 5 words differing.
 * Not a file for src/: the permuter's formatting, macros expanded, no comments. The change it shows is made in the src file
 * by hand (research/permuter/README.md). */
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
