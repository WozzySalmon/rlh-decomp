/* actor_query_around 0x196de8: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * An actor search centred on an actor (its path point's target position when attached, else its position). */
#include "actor_update.h"

ActorQuery *actor_query_around(ActorQuery *query, Actor *actor, float radius, float cone)
{
    RwV3d *centre;

    if (actor->attach)
        centre = actor_target_position(actor->attach);
    else
        centre = &actor->pos;
    actor_query_init(query, (int)actor, centre, radius, cone);
    return query;
}
