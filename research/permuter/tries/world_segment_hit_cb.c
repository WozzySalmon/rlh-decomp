/* world_segment_hit_cb: the least of decomp-permuter's try that matches the original word for word (minimise.py), where src/loading_image_default_init.c had 2 words differing.
 * Not a file for src/: the permuter's formatting, macros expanded, no comments. The change it shows is made in the src file
 * by hand (research/permuter/README.md). */
void *world_segment_hit_cb(void *intersection, void *sector, void *triangle, float distance, void *data)
{
  WorldSegmentHit *hit = data;
  if (distance < hit->distance)
  {
    int index = ((WorldTriangle *) triangle)->surface_index;
    hit->hit = 1;
 do { hit->sector = sector; hit->distance = distance; hit->triangle_index = index; } while (0);
  }
  return triangle;
}
