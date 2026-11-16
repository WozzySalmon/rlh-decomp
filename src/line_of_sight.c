/* line_of_sight 0x195bd0: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Whether `to` is visible from `from`: the two
 * ends come from messages 0x7f / 0x7e, no wall between them, and no actor
 * the segment search meets. */
#include "path.h"
#include "actor_kind.h"
#include "cone.h"
#include "collision.h"

int line_of_sight(Actor *from, Actor *to, int a2, int a3)
{
    RwV3d start, end;
    SegmentQuery query;
    unsigned int excluded;

    actor_send_message(from, from, MSG_LOOK_POINT, (int)&start, 0);
    actor_send_message(to, from, MSG_AIM_POINT, (int)&end, 0);
    if (!collision_line_clear(&start, &end))
        return 0;
    segment_query_init(&query, &start, &end);
    segment_query_set_categories(&query, 0x20);
    segment_query_set_ignore(&query, from);
    excluded = 0x500;
    if (a2 == 0)
        excluded = 0x540;
    if (a3 != 0)
        excluded |= 0x200;
    if (from->kind == KIND_CREATURE)
        excluded |= 0x800;
    segment_query_set_field_44(&query, excluded);
    segment_query_set_field_60(&query, from->flags2 & 0x800);
    return actor_segment_iterate(&query) == 0;
}
