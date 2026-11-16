/* curve_scalar: decomp-permuter's try (2026-11-16): 0 words differ from the original's, where src/curve_scalar.c has 15.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
float curve_scalar(Curve *curve, float t)
{
  float **new_var;
  int new_var2;
  float *keys = curve->keys;
  int hi = curve->count - 1;
  int mid = 0;
  int lo = 0;
  int m;
  float new_var3;
  float *k0;
  float *k1;
  float new_var4;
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
    new_var3 = 0.0f;
    d = t - keys[mid * 2];
    if (d < new_var3)
    {
      hi = mid;
    }
    else
      if (new_var3 < d)
    {
      lo = mid;
    }
    else
    {
      break;
    }
  }

  new_var = &keys;
  new_var4 = ((*new_var) + (mid * 2))[1];
  k0 = (*new_var) + (mid * 2);
  k1 = k0 + 2;
  if (1)
  {
    new_var2 = 0;
    r = (t - k0[0]) / (k1[new_var2] - k0[new_var2]);
  }
  return (r * (k1[1] - new_var4)) + k0[1];
}
