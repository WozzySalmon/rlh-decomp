/* sound_occlusion_update: decomp-permuter's try (2026-11-15): 1 words differ from the original's, where src/sound_occlusion_update.c has 5.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void sound_occlusion_update(SoundVoice *v)
{
  unsigned int count;
  float target;
  register long long bits asm("$2");
  char new_var;
  register long long old asm("$4");
  register unsigned short flags asm("$3");
  if (v == 0)
  {
    return;
  }
  if ((sound_system.flags >> 8) & 1)
  {
    float gain;
    SoundSystem *ss = &sound_system;
    count = v->update_count;
    if ((count % ss->occlusion_interval) == 0)
    {
      gain = 0.0f;
      if (sound_occlusion_test(&sound_listener_position, &v->position, &gain))
      {
        if (v->state != 4)
        {
          *((long long *) (&v->bits_88)) |= 0x200;
          v->occlusion_gain = gain;
          goto fade_step;
        }
        old = *((long long *) (&v->bits_88));
        if (((int) (old >> 9)) & 1)
        {
          goto fade_step;
        }
        flags = v->flags;
        asm volatile("" : : : "memory");
        bits = old | 0x200;
        target = gain;
      }
      else
      {
        old = *((long long *) (&v->bits_88));
        if (((unsigned) (((int) (old >> 9)) & 1)) != 1)
        {
          goto fade_step;
        }
        flags = v->flags;
        asm volatile("" : : : "memory");
        bits = old & (~0x200);
        asm volatile("" : : : "memory");
        target = 1.0f;
      }
      v->flags = flags | 0x8000;
      *((long long *) (&v->bits_88)) = bits;
      v->occlusion_total = ss->occlusion_fade;
      new_var = ss->occlusion_fade;
      v->occlusion_to = target;
      v->occlusion_left = new_var;
      v->occlusion_from = v->occlusion_gain;
    }
  }
  fade_step:
  count = v->update_count;

  if (v->flags & 0x8000)
  {
    float t;
    unsigned short left = v->occlusion_left;
    if (v->occlusion_left <= 0)
    {
      v->flags &= 0x7fff;
      t = 0.0f;
    }
    else
    {
      t = ((float) v->occlusion_left) / ((float) ((short) v->occlusion_total));
    }
    v->occlusion_left = left - sound_system.tick;
    v->occlusion_gain = (v->occlusion_from * t) + (v->occlusion_to * (1.0f - t));
  }
  v->update_count = count + 1;
}
