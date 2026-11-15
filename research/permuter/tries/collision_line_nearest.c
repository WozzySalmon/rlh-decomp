/* collision_line_nearest: decomp-permuter's try (2026-11-15): 14 words differ from the original's, where src/collision_line_nearest.c has 49.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
int collision_line_nearest(void *world, RwV3d *from, RwV3d *to, float *out)
{
  LineIntersection line;
  RwV3d new_var2;
  RwV3d new_var;
  line.type = 1;
  line.start = (new_var = *from);
  new_var2 = *to;
  line.end = new_var2;
  *out = 32768.0f;
  rw_world_line_intersect(world, &line, line_nearest_hit_cb, out);
  return (*out) < 32768.0f;
}
