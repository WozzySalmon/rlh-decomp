/* collision_floor_height_below: decomp-permuter's try (2026-11-13): 26 words differ from the original's, where src/collision_floor_height_below.c has 33.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
float collision_floor_height_below(RwV3d *p, int *hit, float distance)
{
  volatile int pad;
  RwV3d from;
  RwV3d to;
  float t;
  int found;
  from.x = p->x;
  from.y = p->y;
  from.z = p->z;
  to.x = p->x;
  to.y = p->y - distance;
  to.z = p->z;
  found = collision_line_nearest(world_sections[31].world, &from, &to, &t);
  if (hit)
  {
    *hit = found;
  }
  if (!found)
  {
    return p->y;
  }
  return p->y + (t * (to.y - p->y));
}
