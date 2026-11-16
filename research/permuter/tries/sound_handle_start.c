/* sound_handle_start: decomp-permuter's try (2026-11-16): 19 words differ from the original's, where src/sound_handle_start.c has 28.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
int sound_handle_start(int handle)
{
  SoundVoice *new_var;
  SoundVoice *v;
  if (!(sound_system.flags & 1))
  {
    return -4;
  }
  v = sound_voice_of_handle(handle);
  if (v == 0)
  {
    soft_voice_release(0);
    return -3;
  }
  if (new_var || v)
  {
    new_var = v;
    new_var->flags |= 0x10;
  }
  else
  {
    new_var = v;
    new_var->flags |= 0x10;
    return 0;
    return 0;
  }
}
