/* npc_distance_at_least 0x135828: 1 when the distance between the two
 * actors' positions (the attachment's point when it has one) is at least
 * `distance`, measured on VU0. */
#include "npc.h"
#include "creature.h"

int npc_distance_at_least(Actor *actor, Actor *other, float distance)
{
    RwV3d a, b;
    RwV3d *pa = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
    RwV3d *pb;

    a = *pa;
    pb = other->attach ? actor_target_position(other->attach) : &other->pos;
    b = *pb;
    return distance <= vu0_distance(&a, &b);
}
