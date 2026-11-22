/* soft_voice_alloc: decomp-permuter's try (2026-11-22): 0 words differ from the original's, where src/soft_voice_alloc.c has 5.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
SoundVoice *soft_voice_alloc(void)
{
  SoundVoice *new_var;
  SoundVoice *v = 0;
  if (soft_voice_free_list != 0)
  {
    v = soft_voice_free_list;
    soft_voice_free_list = v->next;
    soft_voice_free_count--;
  }
  if (v != 0)
  {
    soft_voice_init(v);
    v->active = 1;
    if (sound_voice_list == 0)
    {
      v->next = 0;
    }
    else
    {
      new_var = v;
      new_var->next = sound_voice_list;
      sound_voice_list->prev = v;
    }
    v->prev = 0;
    if (1)
    {
      if (1)
      {
        sound_voice_list = v;
      }
      if (v)
      {
        soft_voice_active_count++;
      }
      else
      {
        soft_voice_active_count++;
      }
    }
  }
  sound_system.soft_voices_active = soft_voice_active_count;
  sound_system.soft_voices_free = soft_voice_free_count;
  return v;
}
