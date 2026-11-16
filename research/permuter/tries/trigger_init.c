/* trigger_init: decomp-permuter's try (2026-11-16): 24 words differ from the original's, where src/trigger_init.c has 27.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void trigger_init(Trigger *trigger)
{
  RwV3d low;
  RwV3d high;
  Region *region;
  float *point;
  RwV3d *centre;
  float scaled;
  float x;
  float z;
  float t;
  float t2;
  register unsigned int i asm("$5");
  unsigned int n;
  trigger->inside = 0;
  trigger_set(trigger->output, 0);
  if ((trigger->actor_type == 0) && (trigger->each_actor == 0))
  {
    goto point_only;
  }
  if ((trigger->radius == 0.0f) && (trigger->region == 0))
  {
    goto point_only;
  }
  low.x = 999999.0f;
  low.y = trigger->pos.y;
  low.z = 999999.0f;
  high.x = -999999.0f;
  high.y = trigger->pos.y;
  high.z = -999999.0f;
  if (trigger->radius != 0.0f)
  {
    z = 1.1f;
    scaled = trigger->radius * z;
    low.x = trigger->pos.x - scaled;
    low.z = trigger->pos.z - scaled;
    high.x = trigger->pos.x + scaled;
    high.z = trigger->pos.z + scaled;
  }
  if (trigger->region != 0)
  {
    region = &region_table[trigger->region];
    n = region->point_count;
    point = region->points;
    for (i = 0; i < n; i++, point += 2)
    {
      low.x = (low.x < point[0]) ? (low.x) : (point[0]);
      low.z = (low.z < point[1]) ? (low.z) : (point[1]);
      t = point[0];
      if (t < high.x)
      {
        t = high.x;
      }
      high.x = t;
      t2 = point[1];
      if (t2 < high.z)
      {
        t2 = high.z;
      }
      high.z = t2;
    }

  }
  centre = &trigger->search_centre;
  centre->x = high.x + low.x;
  centre->y = high.y + low.y;
  centre->z = high.z + low.z;
  centre->x = centre->x * 0.5f;
  centre->y = centre->y * 0.5f;
  centre->z = centre->z * 0.5f;
  x = high.x - centre->x;
  z = high.z - centre->z;
  if (z < x)
  {
    z = x;
  }
  trigger->search_radius = z;
  return;
  point_only:
  centre = &trigger->search_centre;

  trigger->search_centre.x = trigger->pos.x;
  centre->y = trigger->pos.y;
  centre->z = trigger->pos.z;
  trigger->search_radius = 0.0f;
}
