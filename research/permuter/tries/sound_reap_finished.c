/* sound_reap_finished: decomp-permuter's try (2026-11-14): 37 words differ from the original's, where src/sound_reap_finished.c has 44.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void sound_reap_finished(void)
{
  unsigned int i = 0;
  int new_var;
  new_var = 0;
  while (i < ((unsigned int) active_sound_count))
  {
    ActiveSound *s = active_sounds[i];
    ActiveSound *last;
    int n;
    if (sound_handle_status(s->handle) != new_var)
    {
      i++;
      continue;
    }
    sound_slot_unlink(active_sounds[i]);
    n = active_sound_count - 1;
    active_sound_count = n;
    last = active_sounds[n];
    active_sounds[n] = active_sounds[i];
    active_sounds[i] = last;
  }

}
