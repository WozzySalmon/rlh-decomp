/* npc_muzzle_position 0x134310: byte for byte the original's (match_check.py: MATCH, 2026-11-10, since the change
 * decomp-permuter found (its comment in the code)).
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
    do {   /* a block of its own: with it the actor and the out pointer are saved in the original's registers
              (decomp-permuter, 2026-11-10) */
        out->x = pos->x;
        out->y = pos->y;
        out->z = pos->z;
        return 0;
    } while (0);
}
