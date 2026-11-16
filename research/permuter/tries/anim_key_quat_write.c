/* anim_key_quat_write: decomp-permuter's try (2026-11-16): 0 words differ from the original's, where src/anim_key_quat_write.c has 21.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void anim_key_quat_write(float *in, char *anim, int index)
{
  char *new_var3;
  short *q;
  float new_var;
  int new_var2;
  new_var3 = anim + 0x5c;
  ((short *) (new_var3 + (index * 0x18)))[4] = (int) (in[0] * 16384.0f);
  new_var = 16384.0f;
  new_var2 = 0x18;
  ((short *) (new_var3 + (index * new_var2)))[5] = (int) (in[1] * new_var);
  ((short *) (new_var3 + (index * 0x18)))[6] = (int) (in[2] * new_var);
  ((short *) (new_var3 + (index * 0x18)))[7] = (int) (in[3] * 16384.0f);
}
