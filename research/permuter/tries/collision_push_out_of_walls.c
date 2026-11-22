/* collision_push_out_of_walls: decomp-permuter's try (2026-11-22): 14 words differ from the original's, where src/collision_push_out_of_walls.c has 20.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
int collision_push_out_of_walls(XzCircle *c, WallList *walls)
{
  XzPoint push;
  XzPoint old;
  XzPoint d;
  WallSegment *w;
  int pass;
  int hits;
  int i;
  i = 0;
  if (walls->count > 0)
  {
    pass = 1;
    next:
    if (collision_circle_vs_wall(&walls->seg[i], c, &push, 0))
    {
      c->x += push.x;
      c->z += push.z;
    }

    i++;
    if (i < walls->count)
    {
      goto next;
    }
    goto head;
  }
  pass = 1;
  goto head;
  for (;;)
  {
    pass++;
    if (hits < 2)
    {
      if (w)
      {
        return hits > 0;
      }
      else
      {
        return hits > 0;
      }
    }
    head:
    old.x = c->x;

    old.z = c->z;
    hits = 0;
    for (i = 0, w = walls->seg; i < walls->count; i++, w++)
    {
      if (collision_circle_vs_wall(w, c, &push, 1))
      {
        hits++;
        c->x += push.x;
        c->z += push.z;
      }
    }

    if (hits)
    {
      d.x = c->x - old.x;
      d.z = c->z - old.z;
      if (((double) ((d.x * d.x) + (d.z * d.z))) < 1e-6)
      {
        return 0;
      }
    }
    if (pass >= 6)
    {
      break;
    }
  }

  return hits > 0;
}
