/* voice_fx_on: decomp-permuter's try (2026-11-14): 19 words differ from the original's, where src/voice_fx_on.c has 31.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
int voice_fx_on(int handle)
{
  SoundVoice *v;
  if (!(sound_system.flags & 1))
  {
    return -4;
  }
 do { v = voice_of_handle(handle); } while (0);
  if (v == 0)
  {
    return -3;
  }
  sound_fx_on(v->voice);
  if ((v->bits_88 >> 1) & 1)
  {
    sound_fx_on(v->voice2);
  }
  return 0;
}
