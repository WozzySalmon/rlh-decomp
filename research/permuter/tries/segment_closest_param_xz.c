/* segment_closest_param_xz: decomp-permuter's try (2026-11-15): 0 words differ from the original's, where src/segment_closest_param_xz.c has 2.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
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
