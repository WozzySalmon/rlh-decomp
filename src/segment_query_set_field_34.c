/* segment_query_set_field_34 0x1974e8: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Sets the second of the query's four kind/type tests, at +0x34: an actor of this kind is skipped (verified use:
 * actor_segment_test); 0 for no such test. */
#include "creature.h"

void segment_query_set_field_34(SegmentQuery *query, int value)
{
    *(int *)&query->kind_type_tests[4] = value;   /* +0x34 */
}
