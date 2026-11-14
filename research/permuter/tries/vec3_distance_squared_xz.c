/* vec3_distance_squared_xz: the least of decomp-permuter's try that matches the original word for word (minimise.py), where src/vec3_distance_squared_xz.c had 5 words differing.
 * Not a file for src/: the permuter's formatting, macros expanded, no comments. The change it shows is made in the src file
 * by hand (research/permuter/README.md). */
float vec3_distance_squared_xz(RwV3d *a, RwV3d *b)
{
  float dz;
  float dx = a->x - b->x;
  dz = a->z - b->z;
  return (dx * dx) + (dz * dz);
}
