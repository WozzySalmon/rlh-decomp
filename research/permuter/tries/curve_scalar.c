/* curve_scalar: decomp-permuter's try (2026-11-14): 1 words differ from the original's, where src/curve_scalar.c has 15.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
float curve_scalar(Curve *curve, float t)
{
  float **new_var;
  float *keys = curve->keys;
  int hi = curve->count - 1;
  int mid = 0;
  int lo = 0;
  int m;
  float *k0;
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
    d = t - keys[mid * 2];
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

  new_var = &keys;
  k0 = (*new_var) + (mid * 2);
  k1 = k0 + 2;
  r = (t - k0[0]) / (k1[0] - k0[0]);
  return (r * (k1[1] - k0[1])) + k0[1];
}
