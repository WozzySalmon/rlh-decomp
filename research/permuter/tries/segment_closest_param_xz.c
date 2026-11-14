/* segment_closest_param_xz: the least of decomp-permuter's try that matches the original word for word (minimise.py), where src/segment_closest_param_xz.c had 2 words differing.
 * Not a file for src/: the permuter's formatting, macros expanded, no comments. The change it shows is made in the src file
 * by hand (research/permuter/README.md). */
float segment_closest_param_xz(RwV3d *a, RwV3d *b, RwV3d *p)
{
  float dx = b->x - a->x;
  float dz = b->z - a->z;
  float len2 = (dx * dx) + (dz * dz);
  if (((double) len2) < 1e-6)
  {
    return 0.0f;
  }
  return (((p->x - a->x) * dx) + ((p->z - a->z) * dz)) / len2;
}
