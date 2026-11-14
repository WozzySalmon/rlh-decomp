/* ambience_update: the least of decomp-permuter's try that matches the original word for word (minimise.py), where src/ambience_update.c had 28 words differing.
 * Not a file for src/: the permuter's formatting, macros expanded, no comments. The change it shows is made in the src file
 * by hand (research/permuter/README.md). */
void ambience_update(Actor *actor)
{
  AmbienceData *d = (AmbienceData *) (((char *) actor) + 0x168);
  int should_be_on = 0;
  if (trigger_get(d->flag_a))
  {
    should_be_on = trigger_get(d->flag_b) != 0;
  }
  if (should_be_on)
  {
    if (!d->on)
    {
      actor_send_message(actor, actor, 1, 0, 0);
      d->on++;
      d->on--;
    }
  }
  else
    if (d->on)
  {
    actor_send_message(actor, actor, 2, 0, 0);
  }
}
