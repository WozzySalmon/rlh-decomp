/* debug_line_vertex_set: decomp-permuter's try (2026-11-22): 7 words differ from the original's, where src/debug_line_vertex_set.c has 16.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void debug_line_vertex_set(Im3DVertex *vertex, unsigned char *colour, RwV3d *position, float *uv)
{
  RwV3d copy;
  unsigned char *c = vertex->colour;
  unsigned char red;
  unsigned char green;
  unsigned char blue;
 do { } while (0);
  red = colour[0];
  green = colour[1];
  blue = colour[2];
  vertex->colour[0] = red;
  c[1] = green;
  c[2] = blue;
  c[3] = 255;
  {
    float vv;
    float xx;
    float yy;
    float zz;
    vertex->u = uv[0];
    vv = uv[1];
    vertex->v = vv;
    xx = position->x;
    yy = position->y;
    zz = position->z;
    copy.x = xx;
    copy.y = yy;
    copy.z = zz;
    vertex->position = copy;
  }
}
