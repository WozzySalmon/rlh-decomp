/* npc_target_in_range 0x134970: 1 when the character's target is alive
 * (not flagged 0xc / flags2 bit 0, health above 0) and within reach: the
 * 3D distance (on VU0) is at most the near range, or at most the far range
 * scaled by the target's answer to message 0x39. The height test the
 * original makes compares the actor's own height with itself (always 0), so
 * it never rejects (verified from the disassembly). */
#include "npc.h"
#include "creature.h"
#include "system.h"

int npc_target_in_range(Actor *actor, Actor *target)
{
    Npc *npc = (Npc *)actor;
    RwV3d a, b;
    RwV3d *pa, *pb;
    float dy, distance, scale, far_reach, near_reach;
    float reply;

    if (target == 0)
        return 0;
    if ((target->flags & 0xc) || (target->flags2 & 1))
        return 0;
    if (((Npc *)target)->health <= 0)
        return 0;
    pa = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
    a = *pa;
    pb = target->attach ? actor_target_position(target->attach) : &target->pos;
    b = *pb;
    dy = a.y - a.y;
    if (dy < 0.0f)
        dy = -dy;
    if (dy >= 1.0f)
        return 0;
    distance = vu0_distance(&a, &b);
    reply = 0.0f;
    far_reach = (float)npc->stats->far_range;
    actor_send_message(target, actor, 0x39, (int)&reply, 0);
    far_reach = far_reach * reply;
    near_reach = (float)npc->stats->near_range;
    if (distance <= near_reach)
        return 1;
    return distance <= far_reach;
}
