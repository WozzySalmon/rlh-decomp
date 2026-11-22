/* automap_paint: the least of decomp-permuter's try that matches the original word for word (minimise.py), where src/automap_paint.c had 7 words differing.
 * Not a file for src/: the permuter's formatting, macros expanded, no comments. The change it shows is made in the src file
 * by hand (research/permuter/README.md). */
void *automap_paint(void)
{
  AutomapGeometry *geometry = automap_floor_table.floor->geometry;
  unsigned char (*colours)[4];
  int n;
  int i;
  int bit;
  int idx;
  if (geometry == 0)
  {
    return;
  }
  colours = geometry->colours;
  if (colours == 0)
  {
    return;
  }
  n = 0;
  if (RpGeometryLock(geometry, 8) == 0)
  {
    return;
  }
  for (i = 0; i < automap_floor_table.floor->vertex_count; i++)
  {
    automap_floor_table.floor->explored = automap_floor_table.floor->explored;
    idx = i / 32;
    bit = ((int) automap_floor_table.floor->explored[idx]) >> i;
    if (bit & 1)
    {
      colours[i][0] = 0;
      colours[i][1] = 0;
      colours[i][2] = 200;
      colours[i][3] = 255;
      n++;
    }
  }

  debug_printf("Verts colored: %d\n", n);
  return RpGeometryUnlock(automap_floor_table.floor->geometry);
}
