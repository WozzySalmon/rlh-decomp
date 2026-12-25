/* npc_target_in_range 0x134970: byte for byte the original's (match_check.py: MATCH, 2026-11-20, since the VU0
 * scratch is two u_long128 locals with a float view of each, which gives the first block's pointer the original's
 * register and keeps the message reply's 16-byte slot).
 * 1 when the character's target is alive and within reach, 0 otherwise.
 * Alive: not null, not flagged 0xc or flags2 bit 0 (read as one 64-bit mask over flags and flags2), health above
 * 0. Within reach: the 3D distance, on VU0, is at most the near range, or at most the far range scaled by the
 * target's answer to message 0x39.
 * The height test compares the actor's own height with itself (always 0), so it never rejects (verified from the
 * disassembly).
 * No goto is left: the early return 0s and the final return 1 are what the original's shared return-0 and
 * return-1 blocks compile to. */
#include "npc.h"
#include "creature.h"
#include "system.h"

int npc_target_in_range(Actor *actor, Actor *target)
{
    Npc *npc = (Npc *)actor;
    RwV3d a, b;
    RwV3d *pa, *pb;
    float va[4] __attribute__((aligned(16)));
    float vb[4] __attribute__((aligned(16)));
    double dy;
    float distance, far_reach, near_reach;
    float reply;

    if (target == 0)
        return 0;
    if (*(unsigned long long *)&target->flags & 0x10000000cULL)
        return 0;
    if (((Npc *)target)->health <= 0)
        return 0;
    pa = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
    a.x = pa->x; a.y = pa->y; a.z = pa->z;
    pb = target->attach ? actor_target_position(target->attach) : &target->pos;
    b.x = pb->x; b.y = pb->y; b.z = pb->z;
    dy = a.y - a.y;            /* the original subtracts the actor's height from itself: always 0, see the top */
    if (dy < 0.0)
        dy = 0.0 - dy;
    if (dy >= 1.0)
        return 0;
    va[0] = a.x; va[1] = a.y; va[2] = a.z;
    vb[0] = b.x; vb[1] = b.y; vb[2] = b.z;
    distance = vec3_distance_inline(va, vb);
    reply = 0.0f;
    far_reach = (float)npc->stats->far_range;
    actor_send_message(target, actor, MSG_MOVE_SPEED, (int)&reply, 0);
    far_reach = far_reach * reply;
    near_reach = (float)npc->stats->near_range;
    if (distance <= near_reach || distance <= far_reach)
        return 1;
    return 0;
}
