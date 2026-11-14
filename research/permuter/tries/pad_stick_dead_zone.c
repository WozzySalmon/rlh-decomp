/* pad_stick_dead_zone: decomp-permuter's try (2026-11-13): 4 words differ from the original's, where src/pad_stick_dead_zone.c has 27.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void pad_stick_dead_zone(int *out, int raw)
{
  float centre = 127.5f;
  float d = ((float) raw) - centre;
  float v;
  v = d - pad_stick_dead_zone_width;
  if (d < 0.0f)
  {
    d = -d;
  }
  if (v < 0.0f)
  {
    v = 0.0f;
  }
  else
  {
    v = (v * 128.0f) / (centre - pad_stick_dead_zone_width);
  }
  if (raw < 128)
  {
    v = -v;
  }
  *out = (int) v;
}
