/* creature_follow_path_target: decomp-permuter's try (2026-11-15): 0 words differ from the original's, where src/creature_follow_path_target.c has 4.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void creature_follow_path_target(Creature *creature)
{
  Actor *self = (Actor *) creature;
  Actor *target;
  char *data = (char *) (&creature->template_model);
  RwV3d point;
  RwV3d *source;
  target = creature->target;
  if (target->kind == 0x37)
  {
    if (!path_follow_step(self, 0))
    {
      return;
    }
    creature->route_flags &= ~0x20000000u;
    creature->route_node = 0;
    if ((creature->route_flags & 0x40000000) == 0)
    {
      if (!path_step_run(self, (PathNode *) (&creature->move_target), *((float *) (data + 0x68))))
      {
        return;
      }
      actor_start_idle(self);
      creature->state = 0xc;
      return;
    }
    creature->state = 0xd;
    return;
  }
  if (target)
  {
    void *attach = *((void **) (((char *) target) + 0xa4));
    if (attach != 0)
    {
      source = actor_target_position(attach);
    }
    else
    {
      source = &target->pos;
    }
    point.x = source->x;
    point.y = source->y;
    point.z = source->z;
  }
  else
  {
    float f;
    float g;
    RwV3d *mt = &creature->move_target;
    f = mt->x;
    do
    {
      point.x = f;
      g = mt->y;
    }
    while (0);
    point.y = g;
    f = (point.z = mt->z);
  }
  if ((*((CreatureLink **) (data + 0xe4)))->actor->unknown_00 < creature->health)
  {
    creature->state = 0xd;
    return;
  }
  if (!actor_keep_away(self, &point, *((float *) (data + 0x68))))
  {
    return;
  }
  creature->state = 0xd;
}
