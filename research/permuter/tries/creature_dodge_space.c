/* creature_dodge_space: decomp-permuter's try (2026-11-14): 45 words differ from the original's, where src/creature_dodge_space.c has 48.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
int creature_dodge_space(Creature *creature, RwV3d *base, float distance)
{
  RwV3d start;
  RwV3d dir;
  RwV3d end;
  RwV3d step;
  Creature *new_var2;
  SegmentQuery query;
  RwV3d *p;
  float new_var;
  p = (creature->attach) ? (actor_target_position(creature->attach)) : (&creature->pos);
  start.x = p->x;
  start.y = p->y;
  start.z = p->z;
  if (creature->attach)
  {
    p = path_point_position(creature->attach);
    new_var = -p->z;
    dir.x = -p->x;
    dir.z = new_var;
    dir.y = -p->y;
    dir.y = -creature->back_axis.y;
  }
  else
  {
    dir.x = -creature->back_axis.x;
    dir.z = -creature->back_axis.z;
    dir.y = -creature->back_axis.y;
  }
  step.x = distance * dir.x;
  step.y = distance * dir.y;
  step.z = distance * dir.z;
  end.x = base->x + step.x;
  end.y = base->y + step.y;
  end.z = base->z + step.z;
  if (!collision_line_clear(&start, &end))
  {
    return 0;
  }
  segment_query_init(&query, &start, &end);
  segment_query_set_categories(&query, 39);
  segment_query_set_ignore(&query, new_var2 = creature);
  return actor_segment_iterate(&query) == 0;
}
