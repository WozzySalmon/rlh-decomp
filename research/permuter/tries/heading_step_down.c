/* heading_step_down: decomp-permuter's try (2026-11-14): 4 words differ from the original's, where src/heading_step_down.c has 37.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
float heading_step_down(float from, float to, float rate)
{
  float d = from - to;
  float dead = rate * 0.1f;
  if ((d < dead) || ((360.0f - dead) < d))
  {
    return to;
  }
  if (d > 180.0f)
  {
    dead = rate * (((360.0f - from) + to) / 180.0f);
    return fmodf(from + dead, 360.0f);
  }
  return from - (rate * (d / 180.0f));
}
