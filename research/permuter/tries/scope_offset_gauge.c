/* scope_offset_gauge: decomp-permuter's try (2026-11-22): 9 words differ from the original's, where src/scope_offset_gauge.c has 12.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void scope_offset_gauge(float offset)
{
  int i;
  if (scope_bearing_geometry)
  {
    unsigned char *first;
    float six = 6.0f;
    float scaled = offset * six;
    float reach = six - scaled;
    int reach_index = (int) reach;
    unsigned char *base;
    unsigned char full;
    first = scope_bearing_materials[0];
    base = (unsigned char *) (&((RpMaterial *) first)->color);
    i = 0;
    full = 255;
    for (; i < 12; i++)
    {
      unsigned char *material = scope_bearing_materials[i];
      Rgba c;
      int alpha;
      c.r = base[0];
      c.b = base[2];
      c.g = base[1];
      if ((1.0f < offset) || (offset < (-1.0f)))
      {
        alpha = 32;
      }
      else
        if (fabsf(scaled) < 1.0f)
      {
        if (((float) i) == six)
        {
          c.g = full;
          alpha = 255;
          c.b = full;
          c.r = full;
        }
        else
          if (((float) i) == 5.0f)
        {
          c.g = full;
          alpha = 255;
          c.b = full;
          c.r = full;
        }
        else
        {
          alpha = 32;
        }
      }
      else
        if (0.0f < offset)
      {
        if ((((float) i) >= six) || (i < reach_index))
        {
          alpha = 32;
        }
        else
        {
          alpha = 128;
        }
      }
      else
        if ((((float) i) < six) || (reach < ((float) i)))
      {
        alpha = 32;
      }
      else
        if (material || i)
      {
        alpha = 128;
      }
      else
      {
        alpha = 128;
      }
      c.a = alpha;
      *((Rgba *) (&((RpMaterial *) material)->color)) = c;
    }

  }
}
