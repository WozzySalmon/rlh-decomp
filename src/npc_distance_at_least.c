/* npc_distance_at_least 0x135828: byte for byte the original's (match_check.py: MATCH, 2026-11-20, in plain C: the
 * VU0 blocks are two u_long128 locals filled through a float pointer, and the VU0 asm leaves $2 off its clobbers).
 * 1 when the distance between the two
 * actors' positions (the attachment's point when it has one) is at least
 * `distance`, measured on VU0. */
#include "npc.h"
#include "creature.h"

int npc_distance_at_least(Actor *actor, Actor *other, float distance)
{
    RwV3d a, b;
    RwV3d *pa = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
    RwV3d *pb;

    a.x = pa->x; a.y = pa->y; a.z = pa->z;
    pb = other->attach ? actor_target_position(other->attach) : &other->pos;
    b.x = pb->x; b.y = pb->y; b.z = pb->z;
    return distance <= point_distance(&a, &b);
}
