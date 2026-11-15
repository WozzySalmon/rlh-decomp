/* beam_segment_param: decomp-permuter's try (2026-11-15): 0 words differ from the original's, where src/beam_segment_param.c has 2.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
float beam_segment_param(RwV3d *a, RwV3d *b, RwV3d *p)
{
  float dx = b->x - a->x;
  float dz = b->z - a->z;
  float len2 = (dx * dx) + (dz * dz);
  RwV3d *new_var;
  double new_var2;
  new_var2 = 1e-6;
  new_var = p;
  if (((double) len2) < new_var2)
  {
    return 0.0f;
  }
  return (((p->x - a->x) * dx) + ((new_var->z - a->z) * dz)) / len2;
}
