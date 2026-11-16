/* iris_door_someone_near 0x1b5920: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the
 * centre is copied member by member, the query and centre are declared in that order, and the loop's two kind
 * tests are one if with a logical or, each branching to the one epilogue).
 * Whether an actor within the door's reach
 * (word 11) of its position (the attachment's position when attached)
 * should open it: for an automatic door (word 16) any non-player, else
 * any actor of kind 7. 0 when the reach is not positive. */
#include "iris_door.h"
#include "actor_kind.h"

int iris_door_someone_near(Actor *actor)
{
    DoorData *d = DOOR_DATA(actor);
    RwV3d centre;
    ActorQuery query;
    RwV3d *pos;
    Actor *candidate;

    if (!(0.0f < d->reach))
        return 0;
    pos = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
    centre.x = pos->x;
    centre.y = pos->y;
    centre.z = pos->z;
    actor_query_init_ret(&query, (int)actor, &centre, d->reach, 0.0f);
    actor_query_set_filter(&query, QUERY_CHARACTERS);
    while ((candidate = actor_query_iterate(&query)) != 0) {
        if ((d->automatic && candidate->kind != DOOR_KIND_PLAYER) || candidate->kind == KIND_CREATURE)
            return 1;
    }
    return 0;
}
