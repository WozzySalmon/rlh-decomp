/* vec3_normalize_unguarded: the least of decomp-permuter's try that matches the original word for word (minimise.py), where src/vec3_normalize_unguarded.c had 9 words differing.
 * Not a file for src/: the permuter's formatting, macros expanded, no comments. The change it shows is made in the src file
 * by hand (research/permuter/README.md). */
void vec3_normalize_unguarded(RwV3d *v)
{
  float inv = 1.0f / vu0_sqrt(((v->x * v->x) + (v->y * v->y)) + (v->z * v->z));
  v->x *= inv;
  v->y *= inv;
  v->z *= inv;
}
