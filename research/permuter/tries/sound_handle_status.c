/* sound_handle_status: decomp-permuter's try (2026-11-15): 18 words differ from the original's, where src/sound_handle_status.c has 28.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
int sound_handle_status(int handle)
{
  SoundVoice *v;
  int new_var;
  if (!(sound_system.flags & 1))
  {
    return -4;
    asm __volatile__("move $5, %0" : : "r"(&sound_system) : "$5");
  }
  v = sound_voice_of_handle(handle);
  new_var = v != 0;
  asm __volatile__("move $5, %0" : : "r"(v) : "$5");
  return new_var;
}
