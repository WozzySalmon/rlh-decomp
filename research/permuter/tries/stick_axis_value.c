/* stick_axis_value: decomp-permuter's try (2026-11-13): 11 words differ from the original's, where src/stick_axis_value.c has 13.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
float stick_axis_value(int raw)
{
  double d = (float) raw;
  float v;
  if (d < 0.0)
  {
    d = 0.0 - d;
  }
  v = ((float) d) * (1.0f / 127.0f);
  v = v - 0.35f;
  if (v < 0.0f)
  {
    v = 0.0f;
  }
  v = v / 0.65f;
  return (raw < 0) ? (-v) : (v);
}
