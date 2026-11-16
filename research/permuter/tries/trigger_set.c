/* trigger_set: decomp-permuter's try (2026-11-16): 5 words differ from the original's, where src/trigger_set.c has 18.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void trigger_set(int n, int value)
{
  int new_var;
  new_var = 0;
  if ((n == new_var) || (((unsigned short) n) == 255))
  {
    new_var = 0;
    do
    {
      return;
    }
    while (new_var);
  }
  new_var = new_var;
  value = value != new_var;
  new_var = value;
  trigger_flags[n] = new_var;
  new_var = n;
  debug_printf("Trigger #%d set to %d.\n", new_var, value);
}
