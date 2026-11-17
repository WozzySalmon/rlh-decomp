/* segment_query_init 0x197440: byte for byte the original's (match_check.py: MATCH, 2026-11-16, since it returns
 * the query pointer, so the reset call has its own epilogue instead of being a sibling call, and copies from and to
 * one field at a time through the struct's from and to pointers).
 * Starts a search for actors along the segment `from` -> `to`, with every filter cleared. */
#include "path.h"

SegmentQuery *segment_query_init(SegmentQuery *query, RwV3d *from, RwV3d *to)
{
    RwV3d *qfrom = &query->from;
    RwV3d *qto = &query->to;

    qfrom->x = from->x;
    qfrom->y = from->y;
    qfrom->z = from->z;
    query->done = 0;
    qto->x = to->x;
    qto->y = to->y;
    qto->z = to->z;
    segment_query_reset(query);
    return query;
}
