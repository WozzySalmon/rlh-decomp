/* segment_query_reset 0x1974a8: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since four of the
 * stores in a block of their own (decomp-permuter, 2026-11-13)).
 * Clears a segment search's filters, mode, current actor and +0x60/+0x64 fields. */
#include "path.h"

void segment_query_reset(SegmentQuery *query)
{
    query->mode = 0;
    *(int *)&query->kind_type_tests[0] = 0;
    *(int *)&query->kind_type_tests[4] = 0;
    *(int *)&query->kind_type_tests[8] = 0;
    do {   /* nudge: a block of its own keeps the original's store order */
        *(int *)&query->kind_type_tests[12] = 0;
        query->categories = 0;
        query->excluded = 0;
        query->current = 0;
    } while (0);
    query->skip_type_102 = 0;
    query->ignore = 0;
}
