/* npc_muzzle_position 0x134310: UNCHECKED (match_check.py: NO MATCH, 12 words differ, ours 45 words, original 45; same code, only the saved registers are swapped: the original keeps the actor in s1 and the output pointer in s0, ours the reverse; tried an alias of out, hoisting the joint choice)
 * The world position of the gun's muzzle joint into out (verified: disassembly; roles inferred from the port's note): joint 3001
 * for which != 0, 3002 for 0, returning 1; with no animation or no such joint it copies the actor's position (the attached
 * path point's when attached) and returns 0. The original repeats the position choice for the no-animation case. */
#include "npc.h"

int npc_muzzle_position(Actor *actor, int which, RwV3d *out)
{
    void *frame;
    RwV3d *pos;

    if (actor->anim == 0) {
        pos = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
    } else {
        if (which != 0)
            frame = anim_find_frame_by_id(actor->anim, 3001);
        else
            frame = anim_find_frame_by_id(actor->anim, 3002);
        if (frame) {
            frame_world_position(frame, out);
            return 1;
        }
        pos = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
    }
    out->x = pos->x;
    out->y = pos->y;
    out->z = pos->z;
    return 0;
}
