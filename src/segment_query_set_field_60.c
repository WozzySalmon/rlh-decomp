/* segment_query_set_field_60 0x1974f8: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Stores field +0x60. */
#include "path.h"

void segment_query_set_field_60(SegmentQuery *query, int value)
{
    query->skip_type_102 = value;
}
