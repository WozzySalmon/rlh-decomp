/* npc_look_for_target 0x134298: if the character may look (flags2 0x40), finds a target within 999.9 over 360 degrees (preferring its current target when a1 is nonzero) and sets it. Returns npc_set_target's answer, 0 when it may not look. */
#include "npc.h"

Actor *actor_find_target(Actor *actor, int cls, Actor *prefer, int flag, float angle, float range);   /* 0x196048 (player.h types its first argument Player *) */

int npc_look_for_target(Actor *actor, int a1)
{
    Npc *npc = (Npc *)actor;
    Actor *found;

    if (!(actor->flags2 & 0x40))
        return 0;
    found = actor_find_target(actor, 4, a1 ? npc->target : 0, a1 ? 0x31 : 0x30, 360.0f, 999.9f);
    return npc_set_target(actor, found);
}
