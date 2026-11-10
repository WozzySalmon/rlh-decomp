/* sway_build_spline: the least of decomp-permuter's try that matches the original word for word (minimise.py), where src/sway_build_spline.c had 16 words differing.
 * Not a file for src/: the permuter's formatting, macros expanded, no comments. The change it shows is made in the src file
 * by hand (research/permuter/README.md). */
int sway_build_spline(int count, RwV3d *vertices, int **remap_out)
{
  int distinct;
  int *first;
  int *remap;
  RwV3d *positions;
  int v;
  int i;
  int found;
  int *new_var3;
  distinct = 1;
  positions = mem_alloc_tracked(count * 12);
  remap = mem_alloc_tracked(count * 4);
  first = mem_alloc_tracked(count * 4);
  positions[0] = vertices[0];
  remap[0] = 0;
  first[0] = 0;
  for (v = 1; v < count; v++)
  {
    found = 0;
    for (i = 0; i < distinct; i++)
    {
      found = 0;
      if (((double) __builtin_fabsf(vertices[v].x - positions[i].x)) < 1e-6)
      {
        if (((double) __builtin_fabsf(vertices[v].y - positions[i].y)) < 1e-6)
        {
          if (((double) __builtin_fabsf(vertices[v].z - positions[i].z)) < 1e-6)
          {
            found = 1;
          }
        }
      }
      if (found)
      {
        break;
      }
    }

    new_var3 = first;
    if (!found)
    {
      found = i;
      positions[found] = vertices[v];
      distinct++;
      first[i] = v;
    }
    remap[v] = new_var3[i];
  }

  mem_free_tracked(positions);
  mem_free_tracked(first);
  *remap_out = remap;
  return distinct;
}
