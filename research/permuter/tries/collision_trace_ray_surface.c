/* collision_trace_ray_surface: decomp-permuter's try (2026-11-13): 6 words differ from the original's, where src/collision_trace_ray_surface.c has 42.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
int collision_trace_ray_surface(RwV3d *from, RwV3d *to, RwV3d *out_point, RwV3d *out_normal, float *out_t, int *out_surface, int world_only, int start)
{
  LineHit hit;
  float new_var;
  RwV3d a;
  RwV3d b;
  int found = 0;
  unsigned int i;
  hit.hit = 0;
  i = 0;
  if (!world_only)
  {
    if (start != (-1))
    {
      i = start;
      if ((world_sections[i].flags & 0x8) && world_sections[i].world)
      {
        a.x = from->x;
        a.y = from->y;
        a.z = from->z;
        b.x = to->x;
        b.y = to->y;
        new_var = to->z;
        b.z = new_var;
        found = collision_line_hit_point(world_sections[i].world, &a, &b, &hit);
      }
      if (!found)
      {
        i = 0;
      }
    }
    if (!found)
    {
      while ((!found) && (i < 30))
      {
        if ((world_sections[i].flags & 0x8) && world_sections[i].world)
        {
          a.x = from->x;
          a.y = from->y;
          a.z = from->z;
          b.x = to->x;
          b.y = to->y;
          b.z = to->z;
          found = collision_line_hit_point(world_sections[i].world, &a, &b, &hit);
        }
        if (!found)
        {
          i++;
        }
      }

    }
  }
  if (!found)
  {
    a.x = from->x;
    a.y = from->y;
    a.z = from->z;
    b.x = to->x;
    b.y = to->y;
    b.z = to->z;
    found = collision_line_hit_point(world_sections[31].world, &a, &b, &hit);
    {
      return 0;
    }
  }
  out_normal->x = hit.tri_vec.x;
  out_normal->y = hit.tri_vec.y;
  out_normal->z = hit.tri_vec.z;
  out_point->x = hit.point.x;
  out_point->y = hit.point.y;
  out_point->z = hit.point.z;
  if (out_t)
  {
    *out_t = hit.t;
  }
  if (out_surface)
  {
    *out_surface = hit.surface;
  }
  return 1;
}
