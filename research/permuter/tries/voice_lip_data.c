/* voice_lip_data: decomp-permuter's try (2026-11-16): 34 words differ from the original's, where src/voice_lip_data.c has 37.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
int voice_lip_data(int line, int handle, LipSync *out)
{
  unsigned int new_var;
  int i;
  if ((lip_records == 0) || (lip_record_count <= 0))
  {
    out->levels = 0;
    return 0;
  }
  for (i = 0; i < lip_record_count; i++)
  {
    LipRecord *r = &lip_records[i];
    if (r->line == line)
    {
      new_var = r->length;
      out->levels = r->levels;
      out->length = new_var;
      if (new_var == 0)
      {
        out->length = 99999;
      }
      out->handle = handle;
      out->step = 0;
      sound_lip_data(handle);
      return 1;
    }
  }

  out->levels = 0;
  return 0;
}
