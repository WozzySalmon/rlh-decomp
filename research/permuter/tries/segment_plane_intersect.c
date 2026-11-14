/* segment_plane_intersect: decomp-permuter's try (2026-11-14): 12 words differ from the original's, where src/segment_plane_intersect.c has 38.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
int segment_plane_intersect(RwV3d *start, RwV3d *dir, RwV3d *plane_point, RwV3d *normal, RwV3d *out_point, float *out_t)
{
  float denom;
  float t;
  float new_var;
  RwV3d w;
  new_var = normal->y;
  do
  {
    denom = ((normal->x * dir->x) + (normal->y * dir->y)) + (normal->z * dir->z);
    if (denom == 0.0f)
    {
      return 0;
    }
    w.x = plane_point->x - start->x;
    w.y = plane_point->y - start->y;
    w.z = plane_point->z - start->z;
  }
  while (0);
  t = (((normal->x * w.x) + (new_var * w.y)) + (normal->z * w.z)) / denom;
  *out_t = t;
  if (t < 0.0f)
  {
    return 0;
  }
  if (1.0f < t)
  {
    return 0;
  }
  *out_point = *start;
 do { out_point->x = out_point->x + (dir->x * (*out_t)); out_point->y = out_point->y + (dir->y * (*out_t)); out_point->z = out_point->z + (dir->z * (*out_t)); } while (0);
  return 1;
}
