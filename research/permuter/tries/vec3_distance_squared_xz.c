/* vec3_distance_squared_xz: decomp-permuter's try (2026-11-16): 0 words differ from the original's, where src/vec3_distance_squared_xz.c has 5.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
float vec3_distance_squared_xz(RwV3d *a, RwV3d *b)
{
  float dz;
  float dx = a->x - b->x;
  dz = a->z - b->z;
  return (dx * dx) + (dz * dz);
}
