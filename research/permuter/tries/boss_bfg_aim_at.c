/* boss_bfg_aim_at: decomp-permuter's try (2026-11-22): 3 words differ from the original's, where src/boss_bfg_aim_at.c has 11.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
RwV3d *boss_bfg_aim_at(RwV3d *out, Creature *boss, RwV3d *from, RwV3d *to, float y)
{
  RwV3d p1;
  RwV3d p2;
  RwV3d t1;
  RwV3d t2;
  RwV3d d1;
  RwV3d d2;
  RwV3d *p;
  float x;
  float z;
 do { p = (boss->attach) ? (actor_target_position(boss->attach)) : (&boss->pos); p1.x = p->x; p1.y = p->y; p1.z = p->z; if (boss->attach) { p = (RwV3d *) (((char *) path_point_position(boss->attach)) + 32); x = p->x; p2.x = x; } else { p = (RwV3d *) (((char *) boss) + 128); x = p->x; p2.x = x; } p2.y = p->y; z = p->z; } while (0);
  p2.z = z;
  tangent_points_to_circle_xz(&p1, from, &t1, &t2, y);
  d1.x = t1.x - to->x;
  d1.y = t1.y - to->y;
  d1.z = t1.z - to->z;
  d2.x = t2.x - to->x;
  d2.y = t2.y - to->y;
  d2.z = t2.z - to->z;
  if (((d1.x * d1.x) + (d1.z * d1.z)) < ((d2.x * d2.x) + (d2.z * d2.z)))
  {
    out->x = t1.x;
    out->y = t1.y;
    out->z = t1.z;
  }
  else
  {
    out->x = t2.x;
    out->y = t2.y;
    out->z = t2.z;
  }
  return out;
}
