/* sound_play_descriptor: decomp-permuter's try (2026-11-22): 0 words differ from the original's, where src/sound_play_descriptor.c has 7.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
int sound_play_descriptor(SoundDescriptor *desc, int a1, RwV3d *position, int owner)
{
  SoundGroupRule *rules = 0;
  unsigned int i;
  int handle;
  ActiveSound *slot;
  if (sound_bank != 0)
  {
    rules = sound_bank->rules;
  }
  for (i = 0; i < ((unsigned int) active_sound_count); i++)
  {
    while ((i < ((unsigned int) active_sound_count)) && (sound_handle_status(active_sounds[i]->handle) == 0))
    {
      ActiveSound *last;
      sound_slot_unlink(active_sounds[i]);
      active_sound_count--;
      last = active_sounds[active_sound_count];
      active_sounds[active_sound_count] = active_sounds[i];
      active_sounds[i] = last;
    }

    if ((i < ((unsigned int) active_sound_count)) && (desc->flags & 4))
    {
      slot = active_sounds[i];
      if ((slot->owner == owner) && ((*((int *) (&slot->key_low))) == desc->key))
      {
        return slot->handle;
      }
    }
  }

  if (rules != 0)
  {
    SoundGroup *group = &sound_groups[desc->group];
    SoundGroupRule *rule = &rules[desc->group];
    short old;
    short volume;
    if (((unsigned int) group->count) >= rule->max_playing)
    {
      return 0;
    }
    if (rule->chance != 0)
    {
      if ((rand() % 100) > rule->chance)
      {
        return 0;
      }
    }
    old = desc->volume;
    desc->volume += rule->volume_offset;
    desc->volume = (desc->volume < (-46)) ? (-46) : ((desc->volume < 7) ? (desc->volume) : (6));
    handle = sound_play(desc, a1);
    desc->volume = old;
  }
  else
  {
    handle = sound_play(desc, a1);
  }
  if (handle < 0)
  {
    return 0;
  }
  if (position != 0)
  {
    sound_handle_set_param(handle, 3, position);
  }
  if (desc->flags & 8)
  {
    for (i = 0; i < ((unsigned int) active_sound_count);)
    {
      slot = active_sounds[i];
 do { } while (0);
      i++;
      if (slot->handle == handle)
      {
        slot->owner = owner;
        if (slot->group == desc->group)
        {
          return handle;
        }
        sound_slot_unlink(slot);
        sound_slot_link(slot, desc->group);
        return handle;
      }
    }

  }
  if (((unsigned int) active_sound_count) < 0x4b)
  {
    slot = active_sounds[active_sound_count];
    active_sound_count = active_sound_count + 1;
    slot->owner = owner;
    slot->handle = handle;
    *((int *) (&slot->key_low)) = desc->key;
    sound_slot_link(slot, desc->group);
  }
  return handle;
}
