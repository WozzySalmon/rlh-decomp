/* sound_handle_mute: decomp-permuter's try (2026-11-13): 23 words differ from the original's, where src/sound_handle_mute.c has 33.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
int sound_handle_mute(int handle, int ms)
{
  SoundVoice *new_var;
  int new_var2;
  SoundVoice *v;
  if (!(sound_system.flags & 1))
  {
    return -4;
  }
  new_var2 = handle;
  new_var = v;
  v = sound_voice_of_handle(new_var2);
  if (new_var == 0)
  {
    return -3;
  }
  soft_voice_mute(new_var, ms);
  new_var2 = 0;
  return new_var2;
}
