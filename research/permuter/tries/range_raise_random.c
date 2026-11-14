/* range_raise_random: decomp-permuter's try (2026-11-14): 7 words differ from the original's, where src/range_raise_random.c has 48.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
int range_raise_random(Actor *range)
{
  int down[16];
  int new_var;
  int n = 0;
  int i;
  int pick;
  new_var = *((int *) 0x4111cc);
  for (i = 0; i < new_var; i++)
  {
    if ((*((int *) (((char *) range_targets[i].actor) + 0x270))) == 0)
    {
      down[n++] = i;
    }
  }

  if (n == 0)
  {
    return 0;
  }
  pick = rand_short() % n;
  actor_send_message(range_targets[down[pick]].actor, range, 1, 0, 0);
  return 1;
}
