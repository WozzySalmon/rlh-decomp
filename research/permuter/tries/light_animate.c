/* light_animate: the least of decomp-permuter's try that matches the original word for word (minimise.py), where src/light_animate.c had 18 words differing.
 * Not a file for src/: the permuter's formatting, macros expanded, no comments. The change it shows is made in the src file
 * by hand (research/permuter/README.md). */
void light_animate(Actor *actor)
{
  LightData *d = (LightData *) (((char *) actor) + 0x168);
  RwV3d cur;
  RwV3d full;
  RwV3d dim;
  RwV3d out;
  RwV3d amb_a;
  RwV3d amb_b;
  RwV3d diff;
  float duration;
  float intensity;
  float t;
  float k;
  float mix;
  int old_phase;
  int advance;
  int type;
  Actor *linked;
  char *cont;
  RwV3d *pos;
  if (!d->anim)
  {
    return;
  }
  if ((actor->type == 0x59) && (!d->on))
  {
    return;
  }
  duration = light_phase_duration(d->anim, d);
  d->phase_time = d->phase_time + 0.033333335f;
  if (duration < d->phase_time)
  {
    if (d->on && d->one_shot)
    {
      if (d->off_sound)
      {
        actor_play_sound(d->off_sound, actor, 0, 0.0f, 0.0f, 0);
      }
      actor_send_message(actor, actor, 0x02, 0, 0);
      if (d->link < 0)
      {
        return;
      }
      linked = actor_by_decl_index(d->link);
      if (!linked)
      {
        return;
      }
      actor_send_message(linked, actor, 0x01, 0, 0);
    }
    advance = 1;
    if (d->flicker)
    {
      advance = !(rand_int_range(0, 100) < 96);
    }
    if (advance)
    {
      d->phase_time = 0.0f;
      old_phase = d->anim;
      d->anim = light_next_phase(actor);
      duration = light_phase_duration(d->anim, d);
      if (d->on)
      {
        if ((old_phase == 2) || ((old_phase == 1) && (d->anim != 2)))
        {
          if (d->off_sound)
          {
            if (d->sound_handle)
            {
              actor_sound_stop(d->sound_handle, 0.5f);
              d->sound_handle = 0;
            }
            actor_play_sound(d->off_sound, actor, 0, 0.0f, 0.0f, 0);
          }
        }
        if ((d->anim == 1) || ((d->anim == 2) && (old_phase != 1)))
        {
          if (d->on_sound)
          {
            d->sound_handle = actor_play_sound(d->on_sound, actor, 0, 0.0f, 0.0f, 0);
          }
          if (d->start_effect && effect_container)
          {
            cont = ((char *) effect_container) + 0x168;
            pos = (actor->attach) ? (actor_target_position(actor->attach)) : (&actor->pos);
            effect_start(actor, *((int *) (cont + 0x2c)), pos, 0, 0.0f, 0);
          }
        }
      }
    }
    else
    {
      d->phase_time = d->phase_time - 0.033333335f;
    }
  }
  intensity = light_phase_intensity(actor, duration);
  light_current_colour(&cur, d->colour, intensity);
  light_current_colour(&full, d->colour, 1.0f);
  light_current_colour(&dim, d->colour2, 1.0f);
  t = (intensity < 1.0f) ? (intensity) : (1.0f);
  light_mix_colour(&full, &dim, &cur, d->exclude_word37 == 0x30, t, d->intensity, d->min_brightness);
  if (d->world_light)
  {
    RpLightSetColor(d->world_light, &cur);
  }
  type = actor->type;
  d->packed_colour = ((((int) (cur.x * 255.0f)) & 0xff) + ((((int) (cur.y * 255.0f)) & 0xff) << 8)) + ((((int) (cur.z * 255.0f)) & 0xff) << 16);
  if ((type != 0x59) || (!d->on))
  {
    return;
  }
  light_current_colour(&amb_a, d->colour, 1.0f);
  light_current_colour(&amb_b, d->colour2, 1.0f);
  k = d->min_brightness;
  mix = 1.0f - k;
  diff.x = amb_a.x - amb_b.x;
  diff.y = amb_a.y - amb_b.y;
  diff.z = amb_a.z - amb_b.z;
  mix = mix * intensity;
  ;
  out.x = (amb_b.x + (diff.x * intensity)) * (k + mix);
  out.y = (amb_b.y + (diff.y * intensity)) * (k + mix);
  out.z = (amb_b.z + (diff.z * intensity)) * (k + mix);
  set_ambient_colour(0, out.x, out.y, out.z);
}
