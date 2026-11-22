/* pool_take: decomp-permuter's try (2026-11-22): 0 words differ from the original's, where src/pool_take.c has 3.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void *pool_take(Pool *pool)
{
  int next;
  void *element;
  if (pool->count == 0)
  {
    return 0;
  }
  next = pool->next;
  if (next >= pool->count)
  {
    if (pool->refill == 0)
    {
      return 0;
    }
    pool->refill(next);
    if (pool->count <= 0)
    {
      return 0;
    }
    next = pool->next;
  }
  if (next < pool->count)
  {
 do { element = pool->items[next++]; } while (0);
    pool->next = next;
    return element;
  }
  return 0;
}
