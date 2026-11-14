/* pool_destroy: decomp-permuter's try (2026-11-14): 37 words differ from the original's, where src/pool_destroy.c has 38.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void pool_destroy(Pool *pool, int flags)
{
  int new_var2;
  int n;
  int new_var;
  int i;
  pool_free_storage(pool);
  n = pool_count;
  new_var = n;
  i = 0;
  if (new_var > 0)
  {
    new_var2 = i < new_var;
    do
    {
      if (pool_list[i] == pool)
      {
        break;
      }
      i++;
    }
    while (new_var2);
  }
  for (; i < n; i++)
  {
    pool_list[i] = pool_list[i + 1];
  }

  if (pool_list)
  {
    pool_count = n - 1;
  }
  else
  {
    pool_count = n - 1;
  }
  if (flags & 1)
  {
    mem_free_any(pool);
  }
}
