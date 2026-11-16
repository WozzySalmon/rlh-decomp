/* timer_restart: decomp-permuter's try (2026-11-16): 3 words differ from the original's, where src/timer_restart.c has 11.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void timer_restart(Actor *actor)
{
  TimerData *d = (TimerData *) (((char *) actor) + 0x168);
  if (d->state == 1)
  {
    {
      if (d->count_left)
      {
        d->state = 3;
        d->count_left = d->count_left - 1;
      }
      else
      {
        d->state = 3;
      }
    }
    return;
  }
  d->timer = d->duration;
}
