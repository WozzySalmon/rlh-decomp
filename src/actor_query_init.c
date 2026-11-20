/* actor_query_init 0x196e90: UNCHECKED (match_check.py: NO MATCH, 13 words differ, ours 54 words, original 54; the
 * cone value and the constant sit in other float registers (f0, f1 and f2 rotated); 2026-11-20: was a forced
 * match, its two register pins and empty asm dropped by the owner's rule of 2026-11-19). The forced match's notes:
 * the wrapped angle reaches the second loop in $f1 and the difference in $f0, and the clears are the original's
 * sibling routine at 0x196f40 (a static function reached by a tail call) with the last store in the return delay
 * slot.
 * Starts an actor search at a centre with a radius and a cone angle (degrees, wrapped
 * into 0..360); every filter is cleared. The original's clears are the sibling routine at 0x196f40, inside this
 * function's export range: it is a static function here, reached by the tail call. */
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
    if (360.0f <= query->cone) {
        float c = query->cone;
        float d;

        do {
            d = c - 360.0f;
            c = d;
        } while (360.0f <= d);
        query->cone = d;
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
    query->skip = 0;
}
