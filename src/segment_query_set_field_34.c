/* segment_query_set_field_34 0x1974e8: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Stores segment-query word +0x34 (the second of the four type / class filters; verified store, meaning open). */
#include "creature.h"

void segment_query_set_field_34(SegmentQuery *query, int value)
{
    *(int *)&query->unknown_30[4] = value;   /* +0x34 */
}
