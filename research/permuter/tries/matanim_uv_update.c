/* matanim_uv_update: decomp-permuter's try (2026-11-22): 0 words differ from the original's, where src/matanim_uv_update.c has 5.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void matanim_uv_update(void)
{
  int s;
  int i;
  for (s = 0; s < 32; s++)
  {
    if (world_sections[s].loaded == 0)
    {
      continue;
    }
    for (i = 0; i < 16; i++)
    {
      MatanimUv *e = &matanim_uvs[s][i];
      int mode;
      float r;
      float a;
      float t;
      float zero;
      float b;
      if (e->delay_min != 0)
      {
        if ((e->countdown != 0) && ((update_counter % e->countdown) != 0))
        {
          continue;
        }
        if (e->delay_range != 0)
        {
          e->countdown = e->delay_min + (rand() % e->delay_range);
        }
      }
      mode = e->mode;
      switch (mode)
      {
        case 1:
          zero = 0.0f;
          r = dptofp(fmod(fptodp(e->u + e->du), 8.0));
          e->u = r;
          if (r < zero)
        {
          e->u = r + 7.0f;
        }
          a = e->v;
          b = e->dv;
          t = a + (t = b);
          break;

        case 2:
          zero = 0.0f;
          r = dptofp(fmod(fptodp(e->u - e->du), 8.0));
          e->u = r;
          if (r < zero)
        {
          e->u = r + 7.0f;
        }
          a = e->v;
          t = e->dv;
          t = a - t;
          break;

        default:
          continue;

      }

      r = dptofp(fmod(fptodp(t), 8.0));
      e->v = r;
      if (r < zero)
      {
        e->v = r + 7.0f;
      }
    }

  }

}
