/* segment_query_reset: decomp-permuter's try (2026-11-16): 0 words differ from the original's, where src/segment_query_reset.c has 10.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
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
