/* path_spline_segment_points: decomp-permuter's try (2026-11-14): 22 words differ from the original's, where src/path_spline_segment_points.c has 43.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void path_spline_segment_points(Spline *spline, int i, SplinePoint **prev, SplinePoint **cur, SplinePoint **next, SplinePoint **after)
{
  SplinePoint *pts = spline->points;
  unsigned int count;
  int n;
  int k;
  int a;
  a = i;
  k = a;
  if (pts[a].type)
  {
    k = a - 1;
  }
  *cur = &pts[a];
  if (k < 0)
  {
    k = (spline->flags & 1) ? (spline->count - 1) : (0);
  }
  count = spline->count;
  *prev = &pts[k];
  n = 1;
  n = a + n;
  if (n == count)
  {
    n = (spline->flags & 1) ? (0) : (i);
  }
  a = n;
  *next = &pts[a];
  a = a;
  if (pts[a].type)
  {
    a = a + 1;
  }
  if (a == count)
  {
    a = count - 1;
    if (spline->flags & 1)
    {
      a = 0;
    }
  }
  *after = &pts[a];
}
