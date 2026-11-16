/* segment_query_set_field_44 0x1974f0: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Stores the excluded categories. */
#include "path.h"

void segment_query_set_field_44(SegmentQuery *query, unsigned int value)
{
    query->excluded = value;
}
