/* movie_timer_delta: decomp-permuter's try (2026-11-15): 0 words differ from the original's, where src/movie_timer_delta.c has 6.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
unsigned long long movie_timer_delta(unsigned long long *last)
{
  unsigned long long now = movie_timer_update();
  int new_var;
  unsigned long long before = *last;
  if (now < before)
  {
    *last = now;
  }
  else
  {
    new_var = 0;
    do
    {
      *last = now;
    }
    while (new_var);
    *last = now;
  }
  return now - before;
}
