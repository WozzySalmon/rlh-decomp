/* impact_spread_vectors: the least of decomp-permuter's try that matches the original word for word (minimise.py), where src/impact_spread_vectors.c had 29 words differing.
 * Not a file for src/: the permuter's formatting, macros expanded, no comments. The change it shows is made in the src file
 * by hand (research/permuter/README.md). */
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
