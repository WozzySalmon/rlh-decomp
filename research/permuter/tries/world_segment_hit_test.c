/* world_segment_hit_test: decomp-permuter's try (2026-11-16): 14 words differ from the original's, where src/world_segment_hit_test.c has 44.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
int world_segment_hit_test(void *world, RwV3d *from, RwV3d *to, WorldSegmentHit *hit)
{
  LineIntersection line;
  RwV3d new_var2;
  RwV3d new_var;
  line.type = 1;
  new_var2 = *from;
  line.start = new_var2;
  new_var = *to;
  line.end = new_var;
  hit->distance = 32768.0f;
  rw_world_line_intersect(world, &line, world_segment_hit_cb, hit);
  if (hit->hit)
  {
    hit->world = world;
  }
  return hit->hit;
}
