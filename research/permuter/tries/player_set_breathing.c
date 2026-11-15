/* player_set_breathing: decomp-permuter's try (2026-11-15): 18 words differ from the original's, where src/player_set_breathing.c has 21.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void player_set_breathing(int on, int interval, int jitter)
{
  int new_var;
  int new_var2;
  breath_on = on;
  breath_interval = interval;
  breath_jitter = jitter;
  new_var = (new_var = new_var2);
  new_var2 = rand_index(jitter * 2);
  breath_next = update_counter + new_var;
  if (breath_next == ((int) update_counter))
  {
    breath_next = breath_next + 1;
  }
}
