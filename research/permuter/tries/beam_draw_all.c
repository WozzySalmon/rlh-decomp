/* beam_draw_all: decomp-permuter's try (2026-11-16): 0 words differ from the original's, where src/beam_draw_all.c has 5.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void beam_draw_all(void)
{
  int saved;
  Beam *beam;
  int i;
  int offset;
  int textured;
  Im3DVertex *strip;
  if (((unsigned int) (game_sub_mode + 1)) < 2)
  {
    beam_update_all();
  }
  RwRenderStateGet(20, &saved);
  RwRenderStateSet(20, 1);
  RwRenderStateSet(7, 2);
  RwRenderStateSet(6, 1);
  RwRenderStateSet(8, 0);
  RwRenderStateSet(12, 1);
  RwRenderStateSet(10, 5);
  RwRenderStateSet(11, 6);
  RwRenderStateSet(9, 2);
  RwRenderStateSet(2, 1);
  gs_reg_set(1, 0);
  for (i = 0; i < 32; i++)
  {
    beam = &beams[i];
    offset = i * 800;
    if (beam->life <= 0)
    {
      continue;
    }
    textured = beam->texture_raster != 0;
    if (beam->wide)
    {
      RwRenderStateSet(1, (int) beam->particle_raster);
      strip = (Im3DVertex *) ((((char *) beams) + 140) + offset);
      if (rw_im3d_transform(strip, 12, 0, textured))
      {
        RwIm3DRenderPrimitive(3);
        RwIm3DEnd();
      }
    }
    RwRenderStateSet(1, (int) beam->texture_raster);
    strip = (Im3DVertex *) ((((char *) beams) + 572) + offset);
    if (rw_im3d_transform(strip, 6, 0, textured))
    {
      RwIm3DRenderPrimitive(3);
      RwIm3DEnd();
    }
  }

  gs_reg_set(1, 1);
  RwRenderStateSet(8, 1);
  RwRenderStateSet(20, saved);
}
