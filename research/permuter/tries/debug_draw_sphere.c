/* debug_draw_sphere: decomp-permuter's try (2026-11-16): 20 words differ from the original's, where src/debug_draw_sphere.c has 32.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void debug_draw_sphere(RwV3d *centre, unsigned char red, unsigned char green, unsigned char blue, float radius)
{
  Im3DVertex vertices[192];
  short indices[736];
  unsigned char colour[4];
  RwV3d position;
  RwV3d scaled;
  Im3DVertex *new_var;
  RwV3d direction;
  float uv[2];
  int lat;
  float new_var2;
  int seg;
  int new_var3;
  int v;
  int n;
  v = 0;
  n = 0;
  for (lat = 0; lat < 12; lat++)
  {
    int angle = (((lat * 500) / 12) - 230) & 0x7ff;
    float cos_lat = cos_table[angle];
    float sin_lat = sin_table[angle];
    float lift = radius * sin_lat;
    for (seg = 0; seg < 16; seg++)
    {
      int turn = (seg << 7) & 0x7ff;
      new_var2 = cos_lat;
      direction.y = sin_lat;
      direction.x = cos_lat * cos_table[turn];
      direction.z = new_var2 * sin_table[turn];
      scaled.x = radius * direction.x;
      new_var3 = 255;
      scaled.y = radius * direction.y;
      scaled.z = radius * direction.z;
      new_var = &vertices[v];
      position.x = centre->x + scaled.x;
      position.y = scaled.y + centre->y;
      position.z = centre->z + scaled.z;
      colour[0] = red;
      colour[1] = green;
      colour[2] = blue;
      colour[3] = new_var3;
      uv[0] = 0;
      uv[1] = 0;
      debug_line_vertex_set(new_var, colour, &position, uv);
      v++;
      indices[n] = v - 1;
      if (15 > seg)
      {
        indices[n + 1] = v;
      }
      else
      {
        indices[n + 1] = v - 16;
      }
      n += 2;
      if (lat < 11)
      {
        indices[n] = indices[n - 2];
        indices[n + 1] = indices[n - 2] + 16;
        n += 2;
      }
    }

  }

  if (rw_im3d_transform(vertices, 192, 0, 0))
  {
    rw_im3d_render_lines(1, indices, 736);
    RwIm3DEnd();
  }
}
