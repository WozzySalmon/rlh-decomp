/* npc_step_aside_clear 0x1326f0: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the clear
 * case is the if's body with return 0 after it, and the point is copied member by member).
 * Whether the character can step to `point`: the world line from it is clear and no actor of the categories 0x27
 * (other than itself) is on the segment. */
#include "npc.h"
#include "creature.h"
#include "collision.h"

int npc_step_aside_clear(Actor *actor, RwV3d *point)
{
    RwV3d from;
    SegmentQuery query;
    RwV3d *p = actor->attach ? actor_target_position(actor->attach) : &actor->pos;

    /* member by member: the original copies with lwc1/swc1 (verified). */
    from.x = p->x;
    from.y = p->y;
    from.z = p->z;
    /* the clear case is the if's body: the original puts the return 0 after it
     * (verified: its beq v0,zero jumps past the query code). */
    if (collision_line_clear(&from, point)) {
        segment_query_init(&query, &from, point);
        segment_query_set_categories(&query, 0x27);
        segment_query_set_ignore(&query, actor);
        return actor_segment_iterate(&query) == 0;
    }
    return 0;
}
