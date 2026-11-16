/* vec3_bounce_off_plane: decomp-permuter's try (2026-11-16): 32 words differ from the original's, where src/vec3_bounce_off_plane.c has 39.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
RwV3d *vec3_bounce_off_plane(RwV3d *out, RwV3d *normal, RwV3d *v, float k)
{
  float f = 2.0f - k;
  float d = (((-v->x) * normal->x) + ((-v->y) * normal->y)) + ((-v->z) * normal->z);
  float new_var2[2];
  float new_var4[2];
  new_var2[1] = f * ((new_var4[1] = normal->z) * d);
  new_var2[0] = (f * (normal->y * d)) + v->y;
  if (1)
  {
    new_var4[0] = (f * (normal->x * d)) + v->x;
  }
  out->z = new_var2[1] + v->z;
  out->x = (float) new_var4[0];
  out->y = new_var2[0];
  return out;
}
