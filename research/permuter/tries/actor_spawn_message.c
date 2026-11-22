/* actor_spawn_message: decomp-permuter's try (2026-11-22): 0 words differ from the original's, where src/actor_spawn_message.c has 23.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
int actor_spawn_message(Actor *actor, Actor *sender, int message, int *data, int *reply)
{
  SpawnerData *d = (SpawnerData *) (((char *) actor) + 0x168);
  Actor *a;
  int i;
  if (message == 0x29)
  {
    int r = spawn_tick(actor);
    if (data)
    {
      *data = r;
    }
    return 1;
  }
  if (message == 0x12)
  {
    if ((d->allowed_decl && actor_by_decl_index(d->allowed_decl)) && data)
    {
      actor_send_message(actor_by_decl_index(d->allowed_decl), actor, 0x79, 0, 0);
    }
    if (d->last_spawn && (d->last_spawn == controlled_actor))
    {
      actor_send_message(d->last_spawn, sender, 0x12, 0, 0);
      d->last_spawn = 0;
    }
    else
    {
      for (i = 0; i < (*actor_list_count); i++)
      {
        a = actor_list_at(&actor_list_pool, i);
        if (((*((Actor **) (((char *) a) + 0x178))) == actor) && ((a->flags ^ 1) & 1))
        {
          actor_send_message(a, sender, 0x12, 0, 0);
        }
      }

    }
    if (!data)
    {
      return 1;
    }
  }
  else
    if (message == 0x72)
  {
    if ((!((d->max_total > 0) && (d->total < d->max_total))) && (!d->busy))
    {
      *data = 1;
      return 1;
    }
 do { *data = 0; return 1; } while (0);
  }
  else
    if (message == 0x78)
  {
    if (actor_by_decl_index(d->allowed_decl) == sender)
    {
      *data = 1;
    }
    else
    {
      *data = 0;
    }
    return 1;
  }
  else
    if (message == 0x01)
  {
    *reply = spawn_copy(actor, (int) data);
  }
  else
    if (d->busy)
  {
    for (i = 0; i < (*actor_list_count); i++)
    {
      a = actor_list_at(&actor_list_pool, i);
      if ((((*((Actor **) (((char *) a) + 0x178))) == actor) && ((*((short *) (((char *) a) + 0x26c))) > 0)) && ((a->flags ^ 1) & 1))
      {
        actor_send_message(a, sender, message, (int) data, reply);
        return 1;
      }
    }

  }
  return scriptent_use_message(actor, (int) sender, message, data, reply);
}
