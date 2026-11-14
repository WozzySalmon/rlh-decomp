/* sound_slot_unlink: the least of decomp-permuter's try that matches the original word for word (minimise.py), where src/sound_slot_unlink.c had 25 words differing.
 * Not a file for src/: the permuter's formatting, macros expanded, no comments. The change it shows is made in the src file
 * by hand (research/permuter/README.md). */
void sound_slot_unlink(ActiveSound *s)
{
  ActiveSound *next = s->next;
  ActiveSound *prev = s->prev;
  int group;
  if (next)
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
