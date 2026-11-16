/* curve_range: decomp-permuter's try (2026-11-16): 0 words differ from the original's, where src/curve_range.c has 25.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
float curve_range(Curve *curve, float t)
{
  float *keys = curve->keys;
  float new_var2;
  int hi = curve->count - 1;
  int mid = 0;
  int m;
  float *k0;
  float *k1;
  float **new_var3;
  float d;
  float r;
  float new_var;
  float v[4] __attribute__((aligned(16)));
  int lo = 0;
  for (;;)
  {
    m = ((unsigned int) (hi + lo)) >> 1;
    if (mid == m)
    {
      break;
    }
    mid = m;
    new_var3 = &keys;
    d = t - (*new_var3)[mid * 3];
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

  k0 = keys + (mid * 3);
  k1 = k0 + 3;
  r = (t - (new_var = k0[0])) / (k1[0] - k0[0]);
  new_var2 = (r * (k1[1] - k0[1])) + k0[1];
  v[0] = (r * (k1[2] - k0[2])) + k0[2];
  v[1] = new_var2;
  asm __volatile__("lqc2 $vf1, %0\n\tvrnext.x $vf2, R\n\tvsubw.x $vf2, $vf2, $vf0\n\tvsuby.x $vf1, $vf1, $vf1\n\tvmulx.x $vf3, $vf1, $vf2\n\tvaddy.x $vf3, $vf3, $vf1\n\tsqc2 $vf3, %0" : "+m"(v));
  return v[0];
}
