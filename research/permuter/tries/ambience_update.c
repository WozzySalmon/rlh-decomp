/* ambience_update: decomp-permuter's try (2026-11-13): 0 words differ from the original's, where src/ambience_update.c has 28.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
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
