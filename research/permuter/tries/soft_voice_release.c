/* soft_voice_release: decomp-permuter's try (2026-11-22): 1 words differ from the original's, where src/soft_voice_release.c has 11.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
int soft_voice_release(SoundVoice *v)
{
  if (v != 0)
  {
    v->active = 0;
    if (v->next == 0)
    {
      if (v->prev == 0)
      {
        sound_voice_list = 0;
      }
      else
      {
        v->prev->next = 0;
      }
    }
    else
      if (v->prev == 0)
    {
      v->next->prev = 0;
      sound_voice_list = v->next;
    }
    else
    {
      v->prev->next = v->next;
      v->next->prev = v->prev;
    }
    if (soft_voice_free_list == 0)
    {
      soft_voice_free_list = v;
      v->next = 0;
    }
    else
    {
      v->next = soft_voice_free_list;
      soft_voice_free_list->prev = v;
      v->prev = 0;
    }
    soft_voice_free_count++;
    soft_voice_active_count--;
    soft_voice_free_list = v;
    sound_system.soft_voices_free = soft_voice_free_count;
    sound_system.soft_voices_active = soft_voice_active_count;
    return 1;
  }
  return 0;
}
