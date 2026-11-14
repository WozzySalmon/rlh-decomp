/* triangle_normal: the least of decomp-permuter's try that matches the original word for word (minimise.py), where src/triangle_normal.c had 27 words differing.
 * Not a file for src/: the permuter's formatting, macros expanded, no comments. The change it shows is made in the src file
 * by hand (research/permuter/README.md). */
void triangle_normal(RwV3d *out, RwV3d *p0, RwV3d *p1, RwV3d *p2)
{
  RwV3d e1;
  RwV3d e2;
  e1.x = p1->x - p0->x;
  e1.y = p1->y - p0->y;
  e1.z = p1->z - p0->z;
  e2.x = p2->x - p0->x;
  e2.y = p2->y - p0->y;
  e2.z = p2->z - p0->z;
  out->x = (e1.y * e2.z) - (e1.z * e2.y);
  out->y = (e1.z * e2.x) - (e1.x * e2.z);
  out->z = (e1.x * e2.y) - (e1.y * e2.x);
  out->x = (e1.y * e2.z) - (e1.z * e2.y);
  vec3_normalize_unguarded(out);
}
