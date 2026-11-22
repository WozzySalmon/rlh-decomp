/* boss_far_point_from_target: decomp-permuter's try (2026-11-22): 0 words differ from the original's, where src/boss_far_point_from_target.c has 23.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
RwV3d *boss_far_point_from_target(RwV3d *out, Actor *target)
{
  RwV3d *r;
  RwV3d from;
  Actor *new_var;
  RwV3d *p;
  new_var = target;
  p = (target->attach) ? (actor_target_position(new_var->attach)) : (&target->pos);
  from.x = p->x;
  from.y = p->y;
  from.z = p->z;
  r = path_farthest_clear_point(&from, boss_ambush_group);
  if (!r)
  {
    r = (target->attach) ? (actor_target_position(target->attach)) : (&target->pos);
  }
  out->x = r->x;
  out->y = r->y;
 do { do { out->z = r->z; return out; } while (0); } while (0);
}
