/* npc_step_aside_clear 0x1326f0: whether the character can step to `point`: the world line from it is clear and no actor of the categories 0x27 (other than itself) is on the segment. */
#include "npc.h"
#include "creature.h"
#include "collision.h"

int npc_step_aside_clear(Actor *actor, RwV3d *point)
{
    RwV3d from;
    SegmentQuery query;
    RwV3d *p = actor->attach ? actor_target_position(actor->attach) : &actor->pos;

    from = *p;
    if (!collision_line_clear(&from, point))
        return 0;
    segment_query_init(&query, &from, point);
    segment_query_set_categories(&query, 0x27);
    segment_query_set_ignore(&query, actor);
    return actor_segment_iterate(&query) == 0;
}
