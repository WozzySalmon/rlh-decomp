/* region_contains_point: decomp-permuter's try (2026-11-13): 2 words differ from the original's, where src/region_contains_point.c has 31.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
int region_contains_point(float height, RwV3d *point, int index)
{
  Region *region = &region_table[index];
  RwV3d *new_var;
  if (((float) region->max_y) < (point->y - 1.0f))
  {
    return 0;
  }
  if ((point->y + height) < ((float) region->min_y))
  {
    if (region->point_count)
    {
      return 0;
    }
    else
    {
      return 0;
    }
  }
  return region_point_in_polygon(region->points, region->point_count, new_var->x, point->z);
  new_var = point;
}
