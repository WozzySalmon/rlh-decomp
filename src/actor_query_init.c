/* actor_query_init 0x196e90: byte for byte the original's (match_check.py: MATCH, 2026-11-21, since the second
 * loop's difference has a zero start value and the last clear is a do-while).
 * Starts an actor search at a centre with a radius and a cone angle (degrees, wrapped
 * into 0..360); every filter is cleared. The original's clears are the sibling routine at 0x196f40, inside this
 * function's export range: it is a static function here, reached by the tail call.
 * The second loop's difference is declared with a zero start value it never uses, which ties it to the zero
 * constant's register (verified: match_check.py MATCH). The last clear is a do-while so its store lands in the
 * sibling routine's return delay slot. */
#include "actor.h"

static void query_clear_filters(ActorQuery *query);

void actor_query_init(ActorQuery *query, int a1, RwV3d *centre, float radius, float cone)
{
    RwV3d *to = &query->centre;

    query->viewer = (Actor *)a1;
    to->x = centre->x;
    to->y = centre->y;
    to->z = centre->z;
    query->radius = radius;
    query->cone = cone;
    {
        float zero = 0.0f;

        if (cone < zero) {
            do
                cone += 360.0f;
            while (cone < zero);
            query->cone = cone;
        }
    }
    {
        float c = query->cone;
        float d = 0.0f;

        if (360.0f <= c) {
            do {
                d = c - 360.0f;
                c = d;
            } while (360.0f <= d);
            query->cone = d;
        }
    }
    query_clear_filters(query);
}

static void query_clear_filters(ActorQuery *query)
{
    query->options = 0;
    query->kind = 0;
    query->kind_excluded = 0;
    query->type = 0;
    query->type_excluded = 0;
    query->class_any = 0;
    query->class_none = 0;
    query->current = 0;
    /* nudge: the one-statement block keeps the last store where the original schedules it (9 words without) */
    do { query->skip = 0; } while (0);
}
