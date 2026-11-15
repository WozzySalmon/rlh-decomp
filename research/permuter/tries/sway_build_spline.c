/* sway_build_spline: decomp-permuter's try (2026-11-15): 0 words differ from the original's, where src/sway_build_spline.c has 16.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
int sway_build_spline(int count, RwV3d *vertices, int **remap_out)
{
  int distinct;
  int *first;
  int *remap;
  RwV3d *positions;
  int v;
  int *new_var2;
  int i;
  int found;
  int new_var;
  int *new_var3;
  distinct = 1;
  positions = mem_alloc_tracked(count * 12);
  remap = mem_alloc_tracked(count * 4);
  first = mem_alloc_tracked((2 * count) * 2);
  positions[0] = vertices[0];
  remap[0] = 0;
  new_var = 0;
  first[new_var] = new_var;
  for (v = 1; v < count; v++)
  {
    found = new_var;
    for (i = new_var; i < distinct; i++)
    {
      found = new_var;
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

  new_var2 = first;
  mem_free_tracked(positions);
  mem_free_tracked(new_var2);
  *remap_out = remap;
  return distinct;
}
