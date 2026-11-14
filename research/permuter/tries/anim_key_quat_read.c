/* anim_key_quat_read: the least of decomp-permuter's try that matches the original word for word (minimise.py), where src/anim_key_quat_read.c had 9 words differing.
 * Not a file for src/: the permuter's formatting, macros expanded, no comments. The change it shows is made in the src file
 * by hand (research/permuter/README.md). */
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
