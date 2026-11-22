/* spawn_copy: decomp-permuter's try (2026-11-22): 2 words differ from the original's, where src/spawn_copy.c has 4.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
Actor *spawn_copy(Actor *spawner, int slot)
{
  SpawnerData *d = (SpawnerData *) (((char *) spawner) + 0x168);
  Actor *copy = actor_by_decl_index(d->template_decl[slot]);
  RwV3d *pos;
  RwMatrix *matrix;
  int message;
  int kind;
  int n;
  ActorListNode *node;
  if (d)
  {
    *((volatile int *) (&spawn_list_length)) = 0;
  }
  else
  {
    *((volatile int *) (&spawn_list_length)) = 0;
  }
  if ((node = actor_spawn_list) != 0)
  {
    n = 0;
    for (; node; node = node->next)
    {
      kind = copy->kind;
      spawn_list_length = ++n;
    }

  }
  else
  {
    kind = copy->kind;
  }
  if ((((kind == 0x07) && (!((creature_spawned_count + spawn_list_length) < creature_cap))) && (game_state != 0x44)) && (!scriptent_make_room_under_cap()))
  {
    return 0;
  }
  if (((d->messages[1] == (-1)) && (d->messages[2] == (-1))) && (d->messages[3] == (-1)))
  {
    message = d->messages[0];
  }
  else
  {
    message = slot[d->messages];
  }
  pos = (d->at_template) ? ((copy->attach) ? (actor_target_position(copy->attach)) : (&copy->pos)) : ((spawner->attach) ? (actor_target_position(spawner->attach)) : (&spawner->pos));
  matrix = (d->at_template) ? ((copy->attach) ? ((RwMatrix *) path_point_position(copy->attach)) : ((RwMatrix *) (&copy->right))) : ((spawner->attach) ? ((RwMatrix *) path_point_position(spawner->attach)) : ((RwMatrix *) (&spawner->right)));
  copy = actor_create(copy->kind, 0, pos, matrix, ((char *) copy) + 0x168, 0, 0);
  shadow_add_spawned(copy);
  *((Actor **) (((char *) copy) + 0x178)) = spawner;
  if (message != 0xffffffff)
  {
    actor_send_message(copy, 0, 0x2b, message, 0);
  }
  d->total++;
  d->busy++;
  if (copy && d->clip_pending)
  {
    actor_start_clip(spawner, 0x68, 0x12);
    d->clip_pending = 0;
  }
  if (copy->kind == 0x07)
  {
    creature_spawned_count++;
  }
  return copy;
}
