/* vermin_orbit_offset: decomp-permuter's try (2026-11-16): 48 words differ from the original's, where src/vermin_orbit_offset.c has 58.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
RwV3d *vermin_orbit_offset(RwV3d *out, RwV3d *main_axis, RwV3d *side_axis, float *angle, float *step, float *scale)
{
  float delta;
  float a;
  int idx;
  float new_var;
  float s;
  float c;
  float x;
  float y;
  float z;
  if (0.0f < rand_bell())
  {
    delta = 25.0f;
  }
  else
  {
    delta = -25.0f;
  }
  *step = delta;
  a = (*angle) + delta;
  *angle = a;
  if (a < 0.0f)
  {
    *angle = a + 360.0f;
  }
  else
    if (360.0f < a)
  {
    *angle = a - 360.0f;
  }
  idx = ((int) (((*angle) * 2048.0f) / 360.0f)) & 0x7ff;
  s = sin_table[idx] * 0.2f;
  c = (fabsf(cos_table[idx]) * 0.2f) + 1.0f;
  z = (s * side_axis->z) + (c * main_axis->z);
  x = (s * side_axis->x) + (c * (*main_axis).x);
  y = (s * side_axis->y) + (c * main_axis->y);
  new_var = *scale;
  out->z = new_var * z;
  out->x = new_var * x;
  out->y = new_var * y;
  return out;
}
