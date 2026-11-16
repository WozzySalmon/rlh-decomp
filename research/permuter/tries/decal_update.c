/* decal_update: decomp-permuter's try (2026-11-16): 0 words differ from the original's, where src/decal_update.c has 5.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void decal_update(void)
{
  Decal *decal;
  unsigned char colour[4];
  DecalVertex *vertex;
  unsigned char *out;
  float blend;
  int i;
  int k;
  for (i = 0; i < 256; i++)
  {
    decal = &decal_slots[i];
    if (decal->second_scale > 0.0f)
    {
      decal->second_scale -= 0.033333335f;
      if (decal->second_scale <= 0.0f)
      {
        decal->second_scale = 0.0f;
        memcpy(colour, decal->colour_b, 4);
      }
      else
      {
        blend = 1.0f - (decal_slots[i].second_scale * 0.5f);
        colour[2] = (int) ((((float) decal->colour_a[2]) + (((float) (decal->colour_b[2] - decal->colour_a[2])) * blend)) + 0.5f);
        colour[1] = (int) ((((float) decal->colour_a[1]) + (((float) (decal->colour_b[1] - decal->colour_a[1])) * blend)) + 0.5f);
        colour[0] = (int) ((((float) decal->colour_a[0]) + (((float) (decal->colour_b[0] - decal->colour_a[0])) * blend)) + 0.5f);
        colour[3] = (int) ((((float) decal->colour_a[3]) + (((float) (decal->colour_b[3] - decal->colour_a[3])) * blend)) + 0.5f);
      }
      vertex = decal_vertices[i];
      for (k = 0; k < 6; k++)
      {
        out = vertex[k].colour;
        out[0] = colour[2];
        out[1] = colour[1];
        out[2] = colour[0];
 do { } while (0);
        out[3] = colour[3];
      }

    }
  }

}
