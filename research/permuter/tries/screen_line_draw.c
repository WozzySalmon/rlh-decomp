/* screen_line_draw: decomp-permuter's try (2026-11-16): 20 words differ from the original's, where src/screen_line_draw.c has 59.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void screen_line_draw(int x0, int y0, int x1, int y1, const unsigned char *colour)
{
  RwRGBA default_colour;
  const unsigned char *c;
  RwIm2DVertex *v;
  RwIm2DVertex *w;
  float rhw;
  default_colour = screen_line_colour;
  c = (const unsigned char *) (&default_colour);
  if (colour)
  {
    c = colour;
  }
  rhw = 1.0f / (*((float *) (((char *) game_view) + 0x80)));
  v = &screen_line_vertices[0];
  v->x = (float) x0;
  v->y = (float) y0;
  v->z = RwIm2DGetNearScreenZ();
  v->colour[0] = c[0];
  v->colour[1] = c[1];
  v->colour[2] = c[2];
  v->colour[3] = c[3];
  do
  {
    v->rhw = rhw;
    w = v + 1;
    w->x = (float) x1;
    w->y = (float) y1;
 do { w->z = RwIm2DGetNearScreenZ(); w->colour[0] = c[0]; w->colour[1] = c[1]; w->colour[2] = c[2]; w->colour[3] = c[3]; } while (0);
    w->rhw = rhw;
    RwRenderStateSet(7, 1);
    RwRenderStateSet(6, 0);
    RwRenderStateSet(8, 0);
    RwRenderStateSet(12, 1);
    RwRenderStateSet(9, 2);
    RwRenderStateSet(1, 0);
    RwIm2DRenderLine(v, 2, 0, 1);
  }
  while (0);
  RwRenderStateSet(6, 1);
  RwRenderStateSet(8, 1);
}
