/* letterbox_draw: decomp-permuter's try (2026-11-15): 4 words differ from the original's, where src/letterbox_draw.c has 12.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void letterbox_draw(float amount, float total)
{
  RwIm2DVertex quad[8];
  RwIm2DVertex *top;
  RwIm2DVertex *bottom;
  float rhw;
  float bar;
  float rest;
  int i;
  top = &quad[0];
  bottom = &quad[4];
  rhw = 1.0f / (*((float *) (((char *) game_view) + 0x80)));
  for (i = 3; i >= 0; i--)
  {
    top->z = RwIm2DGetNearScreenZ();
    top->colour[0] = 0.0f;
    top->colour[1] = 0.0f;
    top->colour[2] = 0.0f;
    top->colour[3] = 255.0f;
    top->rhw = rhw;
    bottom->z = RwIm2DGetNearScreenZ();
    bottom->colour[0] = 0.0f;
    bottom->colour[1] = 0.0f;
 do { bottom->colour[2] = 0.0f; bottom->colour[3] = 255.0f; bottom->rhw = rhw; } while (0);
    bottom++;
    top++;
  }

  bar = (amount * 56.0f) / total;
  rest = 448.0f - bar;
  quad[1].y = bar;
  quad[6].y = rest;
  quad[1].x = 512.0f;
  quad[0].y = bar;
  quad[2].x = 512.0f;
  quad[2].y = 0.0f;
  quad[3].x = 0.0f;
  quad[3].y = 0.0f;
  quad[4].x = 0.0f;
  quad[4].y = 448.0f;
  quad[5].x = 512.0f;
  quad[5].y = 448.0f;
  quad[0].x = 0.0f;
  quad[6].x = 512.0f;
  quad[7].x = 0.0f;
  quad[7].y = rest;
  RwRenderStateSet(7, 1);
  RwRenderStateSet(6, 0);
  RwRenderStateSet(8, 0);
  RwRenderStateSet(12, 1);
  RwRenderStateSet(14, 0);
  RwRenderStateSet(1, 0);
  RwIm2DRenderPrimitive(5, quad, 4);
  RwIm2DRenderPrimitive(5, &quad[4], 4);
  RwRenderStateSet(6, 1);
  RwRenderStateSet(8, 1);
  RwRenderStateSet(14, fog_enabled);
}
