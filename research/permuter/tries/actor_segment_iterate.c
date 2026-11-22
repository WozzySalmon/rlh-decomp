/* actor_segment_iterate: the least of decomp-permuter's try that matches the original word for word (minimise.py), where src/actor_segment_iterate.c had 18 words differing.
 * Not a file for src/: the permuter's formatting, macros expanded, no comments. The change it shows is made in the src file
 * by hand (research/permuter/README.md). */
void *actor_segment_iterate(SegmentQuery *query)
{
  if (query->current == 0)
  {
    if ((query->done == 0) && (trigger_zone_actor != 0))
    {
      query->current = trigger_zone_actor;
      if (actor_segment_test(query))
      {
        query->current = 0;
        query->done = 1;
        return trigger_zone_actor;
      }
      start_grid(query, 0);
    }
    else
    {
      start_grid(query, 1);
    }
  }
  else
  {
    query->current = query->current->grid_next;
    if (query->current == 0)
    {
      query->current = actor_grid_next(&actor_grid, &query->grid_state);
    }
  }
  if (query->current != 0)
  {
 do { for (;;) { if (actor_segment_test(query)) { return query->current; } query->current = query->current->grid_next; if (query->current != 0) { continue; } query->current = actor_grid_next(&actor_grid, &query->grid_state); if (query->current == 0) { break; } } } while (0);
  }
  return 0;
}
