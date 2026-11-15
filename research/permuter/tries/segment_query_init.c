/* segment_query_init: decomp-permuter's try (2026-11-15): 22 words differ from the original's, where src/segment_query_init.c has 25.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void segment_query_init(SegmentQuery *query, RwV3d *from, RwV3d *to)
{
  volatile int new_var;
  query->from = *from;
  query->done = (new_var = 0);
  query->to = *to;
  segment_query_reset(query);
}
