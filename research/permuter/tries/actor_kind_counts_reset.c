/* actor_kind_counts_reset: decomp-permuter's try (2026-11-10): 5 words differ from the original's, where src/actor_kind_counts_reset.c has 16.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void actor_kind_counts_reset(void)
{
  KindLimit *limits;
  KindLimit *limit;
  int i;
  int new_var;
  limits = kind_limits;
  i = 0;
  limit = limits;
  new_var = 27;
  for (; i < 81; i++)
  {
    if (i == new_var)
    {
      limits[new_var].mode = 2;
      limits[new_var].max = 8;
    }
    else
      if (i == 59)
    {
      limits[59].mode = 2;
      limits[59].max = 25;
    }
    else
    {
      limit->mode = 1;
      limit->max = 400;
    }
    *((int *) limit->unknown_08) = i;
  }

  limit++;
}
