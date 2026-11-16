/* sound_slot_unlink: decomp-permuter's try (2026-11-16): 0 words differ from the original's, where src/sound_slot_unlink.c has 25.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void sound_slot_unlink(ActiveSound *s)
{
  ActiveSound *next = s->next;
  ActiveSound *prev;
  int group;
  if (s->next)
  {
    next->prev = s->prev;
  }
  if (s->prev)
  {
    s->prev->next = s->next;
    group = s->group;
  }
  else
  {
    group = s->group;
    sound_groups[group].head = s->next;
  }
  sound_groups[group].count = sound_groups[group].count - 1;
}
