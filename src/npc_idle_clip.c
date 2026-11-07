/* npc_idle_clip 0x134108: the clip a character idles in: the playing one if it must not be interrupted, else 0x38 when it holds a gun (other than type 0x132) and its arm state is 0, otherwise 1. */
#include "npc.h"
#include "weapon.h"

int npc_idle_clip(Actor *actor)
{
    Npc *npc = (Npc *)actor;

    if (!npc_clip_interruptible(actor))
        return actor->anim->clip;
    if (!actor_is_weapon(npc->weapon))
        return 1;
    if (npc->held_type == 0x132)
        return 1;
    return npc->arm_state ? 1 : 0x38;
}
