/* segment_query_set_categories 0x1974d8: byte for byte the original's (match_check.py: MATCH, 2026-11-10,
 * adopted).
 * Stores the categories an actor must share. */
#include "path.h"

void segment_query_set_categories(SegmentQuery *query, int value)
{
    query->categories = value;
}
