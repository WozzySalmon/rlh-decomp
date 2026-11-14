/* movie_timer_delta: the least of decomp-permuter's try that matches the original word for word (minimise.py), where src/movie_timer_delta.c had 6 words differing.
 * Not a file for src/: the permuter's formatting, macros expanded, no comments. The change it shows is made in the src file
 * by hand (research/permuter/README.md). */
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
