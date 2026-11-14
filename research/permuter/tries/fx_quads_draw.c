/* fx_quads_draw: the least of decomp-permuter's try that matches the original word for word (minimise.py), where src/fx_quads_draw.c had 2 words differing.
 * Not a file for src/: the permuter's formatting, macros expanded, no comments. The change it shows is made in the src file
 * by hand (research/permuter/README.md). */
void fx_quads_draw(void)
{
  SmokeStreak *streak;
  void *texture;
  Im3DVertex *run;
  int count;
  int i;
  if ((game_sub_mode + 1U) < 2)
  {
    fx_quads_update();
  }
  RwRenderStateSet(7, 2);
  RwRenderStateSet(6, 1);
  texture = 0;
  RwRenderStateSet(8, 0);
  run = 0;
  count = 0;
  RwRenderStateSet(12, 1);
  RwRenderStateSet(10, 5);
  RwRenderStateSet(11, 6);
  RwRenderStateSet(9, 2);
  RwRenderStateSet(8, 0);
  gs_reg_set(1, 0);
  for (i = 0; i < 0x60; i++)
  {
    streak = &smoke_streaks[i];
    if ((streak->active != 0) && (streak->delay == 0))
    {
      if (streak->texture != texture)
      {
        asm volatile("" : : : "memory");
        if (count > 0)
        {
          if (rw_im3d_transform(run, count, 0, 1))
          {
            RwIm3DRenderPrimitive(3);
            RwIm3DEnd();
          }
        }
        texture = streak->texture;
        count = 0;
        run = (Im3DVertex *) streak->quad;
        RwRenderStateSet(1, (int) texture);
      }
      count += 6;
    }
    else
    {
      texture = 0;
    }
  }

  if (count > 0)
  {
    if (rw_im3d_transform(run, count, 0, 1))
    {
      RwIm3DRenderPrimitive(3);
      RwIm3DEnd();
    }
  }
  gs_reg_set(1, 1);
  RwRenderStateSet(8, 1);
}
