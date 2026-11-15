/* sound_handle_lip_frame: decomp-permuter's try (2026-11-15): 23 words differ from the original's, where src/sound_handle_lip_frame.c has 26.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
int sound_handle_lip_frame(int handle)
{
  unsigned int new_var2;
  SoundVoice *v;
  int new_var3;
  unsigned int *new_var;
  new_var = &sound_system.flags;
  new_var2 = handle;
  if (!((*new_var) & 1))
  {
    if (1)
    {
      return -4;
    }
  }
  v = sound_voice_of_handle(new_var2);
  new_var3 = 6;
  if ((v == 0) || (v->state != new_var3))
  {
    return 0;
    return -3;
  }
  v->flags |= 0x100;
}
