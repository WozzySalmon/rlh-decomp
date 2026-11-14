/* motion_blur_draw_quad: decomp-permuter's try (2026-11-14): 15 words differ from the original's, where src/motion_blur_draw_quad.c has 31.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void motion_blur_draw_quad(int raster, MotionBlurColour colour)
{
  volatile unsigned char *c = (volatile unsigned char *) (&colour);
  MotionBlurVertex *v0p;
  MotionBlurVertex *v1p;
  MotionBlurVertex *v2p;
  MotionBlurVertex *v3p;
  asm volatile("" : : : "memory");
  v0p = &motion_blur_quad[0];
  v0p->colour[0] = c[0];
  v0p->colour[1] = c[1];
  v0p->colour[2] = c[2];
  v0p->colour[3] = c[3];
  asm volatile("" : : : "memory");
  do
  {
    v1p = &motion_blur_quad[1];
    v1p->colour[0] = c[0];
    v1p->colour[1] = c[1];
    v1p->colour[2] = c[2];
    v1p->colour[3] = c[3];
    asm volatile("" : : : "memory");
 do { v2p = &motion_blur_quad[2]; v2p->colour[0] = c[0]; v2p->colour[1] = c[1]; v2p->colour[2] = c[2]; v2p->colour[3] = c[3]; asm volatile("" : : : "memory"); } while (0);
    v3p = &motion_blur_quad[3];
    v3p->colour[0] = c[0];
    v3p->colour[1] = c[1];
    v3p->colour[2] = c[2];
    v3p->colour[3] = c[3];
    asm volatile("" : : : "memory");
    RwRenderStateSet(9, 1);
    RwRenderStateSet(14, 0);
  }
  while (0);
  RwRenderStateSet(6, 0);
  RwRenderStateSet(8, 0);
  RwRenderStateSet(1, raster);
  RwRenderStateSet(12, 1);
  RwRenderStateSet(10, 5);
  RwRenderStateSet(11, 6);
  RwIm2DRenderIndexedPrimitive(3, motion_blur_quad, 4, motion_blur_quad_indices, 6);
  RwRenderStateSet(14, 0);
  RwRenderStateSet(6, 1);
  RwRenderStateSet(8, 1);
  RwRenderStateSet(1, 0);
  RwRenderStateSet(12, 0);
  RwRenderStateSet(10, 5);
  RwRenderStateSet(11, 6);
}
