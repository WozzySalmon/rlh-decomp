/* sound_handle_lip_data: decomp-permuter's try (2026-11-14): 23 words differ from the original's, where src/sound_handle_lip_data.c has 26.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
int sound_handle_lip_data(int handle)
{
  int new_var2;
  SoundVoice *new_var;
  SoundVoice *v;
  if (!(sound_system.flags & 1))
  {
    return -4;
  }
  v = sound_voice_of_handle(handle);
  new_var = v;
  new_var2 = 0;
  if ((new_var == new_var2) || (new_var->state == 6))
  {
    return new_var2;
    return -3;
  }
  if (new_var->state)
  {
    v->flags |= 0x80;
  }
  else
  {
    v->flags |= 0x80;
  }
}
