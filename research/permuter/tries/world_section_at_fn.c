/* world_section_at_fn: decomp-permuter's try (2026-11-22): 37 words differ from the original's, where src/world_section_at_fn.c has 41.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
int world_section_at_fn(RwV3d *point, int hint)
{
  RwV3d end;
  RwV3d p;
  int found[30];
  int i;
  int best = -1;
  int flagged;
  unsigned int count = 0;
  float best_dist;
  float dist;
  void *saved;
  end.x = 0.0f;
  end.z = end.x;
  end.x = (0, point->x - end.x);
  end.y = point->y - 100.0f;
  end.z = point->z - end.z;
  p.x = point->x;
  p.y = point->y;
  p.z = point->z;
  for (i = 0; i < 30; i++)
  {
    if (world_sections[i].world == 0)
    {
      continue;
    }
    if (world_sections[i].flags & 0x10)
    {
      continue;
    }
    if (RwBBoxContainsPoint(&world_sections[i].box_min, &p) == 0)
    {
      continue;
    }
    if (collision_line_hits_world(world_sections[i].world, &p, &end) == 0)
    {
      continue;
    }
    found[count++] = i;
  }

  if (count == 1)
  {
    best = found[0];
    goto done;
  }
  if (count < 2)
  {
    goto done;
  }
  saved = *((void **) (&collision_world));
  best_dist = 1000.0f;
  count--;
  flagged = 0;
  if (count == 0xffffffff)
  {
    goto restore;
  }
  do
  {
    flagged = 0;
  }
  while (flagged);
  next:
  collision_world = world_sections[found[count]].world;

  if (collision_line_test(&p, &end, 0, &dist) == 0)
  {
    goto skip;
  }
  if (world_sections[found[count]].flags & (0x2 | 0x8))
  {
    if ((dist < best_dist) || (!flagged))
    {
      best = found[count];
      best_dist = dist;
      flagged = 1;
    }
  }
  else
    if ((dist < best_dist) && (!flagged))
  {
    best = found[count];
    best_dist = dist;
  }
  skip:
  count--;

  if (count != 0xffffffff)
  {
    goto next;
  }
  restore:
  collision_world = saved;

  done:
  return best;

}
