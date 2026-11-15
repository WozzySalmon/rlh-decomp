/* sparks_draw: decomp-permuter's try (2026-11-15): 0 words differ from the original's, where src/sparks_draw.c has 5.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void sparks_draw(void)
{
  int end;
  int burst;
  int new_var;
  Im3DVertex *v;
  int count;
  RwRenderStateSet(7, 2);
  RwRenderStateSet(6, 1);
  RwRenderStateSet(8, 0);
  RwRenderStateSet(12, 1);
  RwRenderStateSet(10, 5);
  RwRenderStateSet(11, 6);
  RwRenderStateSet(9, 2);
  RwRenderStateSet(8, 0);
  gs_reg_set(1, 0);
  burst = (int) spark_bursts;
  end = (new_var = burst);
  end = end + (32 * ((int) (sizeof(SparkBurst))));
  do
  {
    SparkBurst *b = (SparkBurst *) burst;
    if (b->life <= 0)
    {
      continue;
    }
    RwRenderStateSet(1, (int) b->raster);
    v = (Im3DVertex *) b->particle->segments;
    if (!b->mote)
    {
      count = b->active * 8;
    }
    else
    {
      count = b->active * 6;
    }
    if (rw_im3d_transform(v, count, 0, b->raster != 0))
    {
      if (!b->mote)
      {
        RwIm3DRenderPrimitive(1);
      }
      else
      {
        RwIm3DRenderPrimitive(3);
      }
      RwIm3DEnd();
    }
  }
  while ((burst += (int) (sizeof(SparkBurst))) < end);
  gs_reg_set(1, 1);
  RwRenderStateSet(new_var = 8, 1);
}
