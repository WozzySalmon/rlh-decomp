/* automap_build_grid: decomp-permuter's try (2026-11-22): 12 words differ from the original's, where src/automap_build_grid.c has 18.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void automap_build_grid(void)
{
  int n;
  for (n = 0; n < automap_floor_table.floor_count; n++)
  {
    AutomapFloor *floor = &automap_floor_table.floors[n];
    AutomapGeometry *geometry = floor->geometry;
    RwV3d *vertices;
    float min_x;
    float max_x;
    float min_y;
    float max_y;
    unsigned int tri_count;
    AutomapTriangle *triangles;
    AutomapTriangle *slot;
    unsigned short count;
    int v;
    int row;
    int col;
    if (geometry == 0)
    {
      debug_printf("Warning: no automap data for map %d\n", n);
      continue;
    }
    vertices = floor->vertices;
    min_x = (max_x = vertices[0].x);
    min_y = (max_y = vertices[0].y);
    {
      int vlimit;
      vlimit = floor->vertex_count;
      for (v = 0; v < vlimit; v++)
      {
        if ((double) (vertices[v].x < min_x))
        {
          min_x = vertices[v].x;
        }
        if (max_x < vertices[v].x)
        {
          max_x = vertices[v].x;
        }
        if (vertices[v].y < min_y)
        {
          min_y = vertices[v].y;
        }
        if (max_y < vertices[v].y)
        {
          max_y = vertices[v].y;
        }
      }

    }
    tri_count = *((volatile unsigned int *) (&((RpGeometry *) geometry)->numTriangles));
    *((volatile float *) (&floor->min_x)) = min_x;
    *((volatile float *) (&floor->max_x)) = max_x;
    *((volatile float *) (&floor->min_z)) = min_y;
    *((volatile float *) (&floor->max_z)) = max_y;
    *((volatile float *) (&floor->origin_x)) = min_x;
    *((volatile float *) (&floor->origin_z)) = min_y;
    *((volatile float *) (&floor->cell_width)) = ((max_x - min_x) / 10.0f) + 0.5f;
    triangles = *((AutomapTriangle * volatile *) (&geometry->triangles));
    floor->cell_height = ((max_y - min_y) / 10.0f) + 0.5f;
    count = 0;
    slot = triangles;
    slot = triangles;
    if (floor->cell_triangles)
    {
      mem_free_tracked(floor->cell_triangles);
      floor->cell_triangles = 0;
    }
    floor->cell_triangles = mem_alloc_tracked(tri_count * 8);
    for (row = 0; row < 10; row++)
    {
      for (col = 0; col < 10; col++)
      {
        RwV2d box_min;
        RwV2d box_max;
        int ti;
        box_min.x = floor->origin_x + (floor->cell_width * row);
        box_min.y = floor->origin_z + (floor->cell_height * col);
        box_max.x = box_min.x + floor->cell_width;
        box_max.y = box_min.y + floor->cell_height;
        floor->cells[row][col].first = count;
        for (ti = 0; ti < tri_count; ti++)
        {
          if (automap_tri_box(&floor->vertices[slot[ti].vertex[0]], &floor->vertices[slot[ti].vertex[1]], &floor->vertices[slot[ti].vertex[2]], &box_min, &box_max) && (count < (tri_count * 4)))
          {
            floor->cell_triangles[count] = ti;
            count++;
          }
        }

        floor->cells[row][col].end = count;
      }

    }

    floor->cell_triangles = mem_realloc_tracked(floor->cell_triangles, count * 2);
  }

}
