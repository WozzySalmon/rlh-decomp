/* curve_vector: decomp-permuter's try (2026-11-16): 1 words differ from the original's, where src/curve_vector.c has 9.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void curve_vector(Curve *curve, float t, float *out)
{
  float *keys = curve->keys;
  int hi = curve->count - 1;
  float **new_var;
  int mid = 0;
  int m;
  float *k0;
  int lo = 0;
  float *k1;
  float d;
  float r;
  for (;;)
  {
    m = ((unsigned int) (hi + lo)) >> 1;
    if (mid == m)
    {
      break;
    }
    mid = m;
    d = t - (*(new_var = &keys))[(mid * 4) + 3];
    if (d < 0.0f)
    {
      hi = mid;
    }
    else
      if (0.0f < d)
    {
      lo = mid;
    }
    else
    {
      break;
    }
  }

  k0 = keys + (mid * 4);
  k1 = k0 + 4;
  r = (t - k0[3]) / (k1[3] - k0[3]);
  out[0] = (r * (k1[0] - k0[0])) + k0[0];
  out[1] = (r * (k1[1] - k0[1])) + k0[1];
  out[2] = (r * (k1[2] - (keys + (mid * 4))[2])) + (keys + (mid * 4))[2];
}
