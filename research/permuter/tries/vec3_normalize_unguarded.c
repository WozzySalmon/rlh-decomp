/* vec3_normalize_unguarded: decomp-permuter's try (2026-11-15): 0 words differ from the original's, where src/vec3_normalize_unguarded.c has 9.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void vec3_normalize_unguarded(RwV3d *v)
{
  float inv = 1.0f / vu0_sqrt(((v->x * v->x) + (v->y * v->y)) + (v->z * v->z));
  v->x *= inv;
  v->y *= inv;
  v->z *= inv;
}
