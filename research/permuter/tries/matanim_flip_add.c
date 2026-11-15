/* matanim_flip_add: decomp-permuter's try (2026-11-15): 34 words differ from the original's, where src/matanim_flip_add.c has 36.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
int matanim_flip_add(MatanimFlip *entry, int section)
{
  void **new_var;
  int i;
  int j;
  int result = 0;
  void **src = entry->rasters;
  MatanimFlip *f = &matanim_flips[section][0];
  void **dst = f->rasters;
  i = 0;
  do
  {
    if (f->texture == 0)
    {
      *((int *) f->unknown_4c) = *((int *) entry->unknown_4c);
      f->texture = entry->texture;
      result = 1;
      f->index = entry->index;
      new_var = dst++;
      f->period = entry->period;
      f->state = entry->state;
      f->count = entry->count;
      for (j = 15; j >= 0; j--)
      {
        *new_var = *(src++);
      }

      break;
    }
    i++;
    f++;
    dst += 21;
  }
  while (i < 16);
  return result;
}
