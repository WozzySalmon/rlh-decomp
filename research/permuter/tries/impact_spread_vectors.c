/* impact_spread_vectors: decomp-permuter's try (2026-11-14): 0 words differ from the original's, where src/impact_spread_vectors.c has 29.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void impact_spread_vectors(RwV3d *axis, RwV3d *a, RwV3d *b, float degrees)
{
  float new_var;
  float scale;
  impact_random_perpendicular_pair(axis, a, b);
  scale = sin_table[((int) ((degrees * 2048.0f) / 360.0f)) & 0x7ff];
  a->x *= scale;
  a->y *= scale;
  a->z *= scale;
  new_var = sin_table[((int) ((degrees * 2048.0f) / 360.0f)) & 0x7ff];
  scale = new_var;
  b->x *= scale;
  b->y *= scale;
  b->z *= scale;
}
