/* segment_query_reset: the least of decomp-permuter's try that matches the original word for word (minimise.py), where src/segment_query_reset.c had 10 words differing.
 * Not a file for src/: the permuter's formatting, macros expanded, no comments. The change it shows is made in the src file
 * by hand (research/permuter/README.md). */
void segment_query_reset(SegmentQuery *query)
{
  query->mode = 0;
  *((int *) (&query->unknown_30[0])) = 0;
  *((int *) (&query->unknown_30[4])) = 0;
  *((int *) (&query->unknown_30[8])) = 0;
 do { *((int *) (&query->unknown_30[12])) = 0; query->categories = 0; query->excluded = 0; query->current = 0; } while (0);
  query->field_60 = 0;
  query->ignore = 0;
}
