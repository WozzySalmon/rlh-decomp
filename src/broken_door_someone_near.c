/* broken_door_someone_near 0x1e6f30: Whether any actor passing filter 0x87 (QUERY_CHARACTERS) lies within the radius
 * of the centre; 0 when the radius is not above zero (verified: disassembly). */
#include "broken_door.h"

int broken_door_someone_near(float radius, Actor *actor, RwV3d *centre)
{
    ActorQuery query;

    if (0.0f < radius) {
        actor_query_init_ret(&query, (int)actor, centre, radius, 0.0f);
        actor_query_set_filter(&query, QUERY_CHARACTERS);
        return actor_query_iterate(&query) != 0;
    }
    return 0;
}
