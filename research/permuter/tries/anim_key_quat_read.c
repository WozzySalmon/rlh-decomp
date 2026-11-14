/* anim_key_quat_read: decomp-permuter's try (2026-11-14): 0 words differ from the original's, where src/anim_key_quat_read.c has 9.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void anim_key_quat_read(float *out, char *anim, int index)
{
  char *new_var;
  short *q;
  new_var = anim + 0x5c;
  out[0] = ((short *) (new_var + (index * 0x18)))[4] * (1.0f / 16384.0f);
  out[1] = ((short *) (new_var + (index * 0x18)))[5] * (1.0f / 16384.0f);
  out[2] = ((short *) (new_var + (index * 0x18)))[6] * (1.0f / 16384.0f);
  out[3] = ((short *) (new_var + (index * 0x18)))[7] * (1.0f / 16384.0f);
}
