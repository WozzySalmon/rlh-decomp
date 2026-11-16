/* creature_ambush_run: decomp-permuter's try (2026-11-16): 39 words differ from the original's, where src/creature_ambush_run.c has 40.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void creature_ambush_run(Creature *creature)
{
  Actor *self = (Actor *) creature;
  volatile unsigned char new_var;
  Actor *target = creature->target;
  if (target)
  {
    creature->ambush_target = target;
    if (!path_follow_step(self, 0))
    {
      return;
    }
    creature->route_flags &= ~0x20000000u;
    creature->route_node = 0;
    if ((creature->route_flags & 0x40000000) == 0)
    {
      if (!path_step_run(self, (PathNode *) (&creature->move_target), *((float *) (((char *) creature) + (new_var = 0x1d0)))))
      {
        return;
      }
      actor_start_idle(self);
      creature_ambush_pose(creature, target);
      return;
    }
  }
  creature->state = 0xd;
}
