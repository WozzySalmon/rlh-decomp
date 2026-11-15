/* screen_quad_draw_textured: decomp-permuter's try (2026-11-15): 7 words differ from the original's, where src/screen_quad_draw_textured.c has 9.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void screen_quad_draw_textured(int texture, RwV3d *p0, RwV3d *p1, RwV3d *p2, RwV3d *p3, const unsigned char *colour, float u0, float v0, float u1, float v1)
{
  RwRGBA fallback;
  ShadowQuadVertex quad[4];
  const unsigned char *c;
  float rhw;
  fallback = screen_line_colour;
  rhw = 1.0f / ((RwCamera *) game_view)->near_plane;
  RwRenderStateSet(14, 0);
  quad[0].position.z = RwIm2DGetNearScreenZ();
  quad[1].position.z = RwIm2DGetNearScreenZ();
  quad[2].position.z = RwIm2DGetNearScreenZ();
  quad[3].position.z = RwIm2DGetNearScreenZ();
  c = (colour != 0) ? (colour) : ((const unsigned char *) (&fallback));
  quad[0].colour[0] = (float) c[0];
  quad[0].colour[1] = (float) c[1];
  quad[0].colour[2] = (float) c[2];
  quad[0].colour[3] = (float) c[3];
  quad[1].colour[0] = (float) c[0];
  quad[1].colour[1] = (float) c[1];
  quad[1].colour[2] = (float) c[2];
  quad[1].colour[3] = (float) c[3];
  quad[2].colour[0] = (float) c[0];
  quad[2].colour[1] = (float) c[1];
  quad[2].colour[2] = (float) c[2];
  quad[2].colour[3] = (float) c[3];
  quad[3].colour[0] = (float) c[0];
  quad[3].colour[1] = (float) c[1];
  quad[3].colour[2] = (float) c[2];
  quad[3].colour[3] = (float) c[3];
  quad[0].rhw = rhw;
  asm volatile("" : : : "memory");
  quad[1].rhw = rhw;
  quad[2].rhw = rhw;
  quad[3].rhw = rhw;
  quad[0].position.x = p2->x;
  quad[0].position.y = p2->y;
  quad[0].u = u0;
  quad[0].v = v1;
  quad[1].position.x = p3->x;
  quad[1].position.y = p3->y;
  quad[1].u = u1;
  quad[1].v = v1;
  quad[2].position.x = p1->x;
  quad[2].position.y = p1->y;
  quad[2].u = u1;
  quad[2].v = v0;
  quad[3].position.x = p0->x;
  quad[3].position.y = p0->y;
  quad[3].u = u0;
  quad[3].v = v0;
  RwRenderStateSet(7, 1);
  RwRenderStateSet(6, 0);
  RwRenderStateSet(8, 0);
  RwRenderStateSet(12, 1);
  RwRenderStateSet(9, 2);
  if (texture != 0)
  {
    do
    {
      RwRenderStateSet(1, texture);
    }
    while (0);
  }
  else
  {
    RwRenderStateSet(1, 0);
  }
  gs_reg_set(1, 0);
  RwIm2DRenderPrimitive(5, quad, 4);
  RwRenderStateSet(6, 1);
  RwRenderStateSet(8, 1);
  gs_reg_set(1, 1);
  if (fog_enabled)
  {
    RwRenderStateSet(14, 1);
  }
}
