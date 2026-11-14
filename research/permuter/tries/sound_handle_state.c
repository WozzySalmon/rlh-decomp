/* sound_handle_state: decomp-permuter's try (2026-11-13): 19 words differ from the original's, where src/sound_handle_state.c has 20.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
int sound_handle_state(int handle)
{
  int new_var2;
  SoundVoice *v;
  char new_var;
  if (!(sound_system.flags & 1))
  {
    return -4;
  }
  new_var2 = -1;
  v = sound_voice_of_handle(handle);
  new_var = new_var2;
  if (v == 0)
  {
    return new_var;
  }
  return v->state;
}
