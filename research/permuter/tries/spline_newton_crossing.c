/* spline_newton_crossing: decomp-permuter's try (2026-11-22): 25 words differ from the original's, where src/spline_newton_crossing.c has 27.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void spline_newton_crossing(SplineWalker *w, float tolerance)
{
  int i = 0;
  do
  {
    RwV3d diff;
    RwV3d p;
    float dot;
    float step;
    double length;
    if (w->spline->count == 2)
    {
      float t;
      float u;
      float z1;
      float x1;
      float y1;
      float x2;
      float y2;
      float z2;
      float az;
      float ax;
      float ay;
      float bx;
      float px;
      float by;
      float bz;
      float py;
      float pz;
      RwV3d *p1 = &w->control[1].pos;
      RwV3d *p2 = &w->control[2].pos;
      RwV3d a;
      RwV3d b;
      t = w->t;
      u = 1.0f - t;
      z1 = p1->z;
      x1 = p1->x;
      y1 = p1->y;
      x2 = p2->x;
      az = u * z1;
      a.z = az;
      ax = x1;
      ax = u * ax;
      ay = u * y1;
      bx = t * x2;
      a.x = ax;
      a.y = ay;
      px = ax + bx;
      y2 = p2->y;
      z2 = p2->z;
      by = t * y2;
      p.x = px;
      bz = t * z2;
      b.x = bx;
      py = ay + by;
      p.y = py;
      b.y = by;
      pz = az + bz;
      p.z = pz;
      b.z = bz;
    }
    else
    {
      spline_point(&p, &w->control[0].pos, &w->control[1].pos, &w->control[2].pos, &w->control[3].pos, w->t);
    }
    {
      RwV3d *tp = &w->target;
      float ty = tp->y;
      float tz = tp->z;
      diff.x = p.x - tp->x;
      diff.y = p.y - ty;
      diff.z = p.z - tz;
    }
    if (w->spline->count == 2)
    {
      RwV3d *p1 = &w->control[1].pos;
      RwV3d *p2 = &w->control[2].pos;
      p.y = p2->y - p1->y;
      p.z = p2->z - p1->z;
      p.x = p2->x - p1->x;
    }
    else
    {
      spline_tangent(&p, &w->control[0].pos, &w->control[1].pos, &w->control[2].pos, &w->control[3].pos, w->t);
    }
    {
      float py;
      float pz;
      float px2;
      float dy2;
      float dz2;
      float dx = diff.x;
      float dy = diff.y;
      float dz = diff.z;
      px2 = p.x;
      py = p.y;
      pz = p.z;
      dy2 = dy * dy;
      dz2 = dz * dz;
      {
        float acc;
        acc = ((dx * dx) + dy2) + dz2;
        dot = ((dx * px2) + (dy * py)) + (dz * pz);
        acc = acc - w->radius2;
        acc = -acc;
        step = acc / (dot + dot);
      }
    }
    spline_advance(w, step);
    length = step;
    if (length < 0.0)
    {
      length = 0.0 - length;
    }
    if (length < ((double) tolerance))
    {
      break;
    }
    i++;
  }
  while (i < 10);
}
