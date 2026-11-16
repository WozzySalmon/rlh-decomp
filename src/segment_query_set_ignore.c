/* segment_query_set_ignore 0x1974e0: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Stores the actor to ignore. */
#include "path.h"

void segment_query_set_ignore(SegmentQuery *query, void * value)
{
    query->ignore = (Actor *)value;
}
