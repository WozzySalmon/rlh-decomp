/* spline_walker_init: decomp-permuter's try (2026-11-14): 38 words differ from the original's, where src/spline_walker_init.c has 42.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void spline_walker_init(SplineWalker *w, Spline *spline, RwV3d *target, float from, float radius)
{
  w->spline = spline;
  if (spline->count < 4)
  {
    w->looped = 0;
  }
  else
  {
    w->looped = spline->flags & 1;
  }
  if (w->looped)
  {
    w->segments = spline->count;
  }
  else
  {
    w->radius2 = w->radius * w->radius;
    w->segments = spline->count - 1;
  }
  spline_seek(w, from);
  w->radius = radius;
  w->from = from;
  w->reached = 0;
  w->target = *target;
}
