/* npc_hand_position 0x130eb8: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * The world position of a character's hand joint into out (verified: disassembly): hand 1 is joint 11, hand 2 joint 12, any other
 * (0) joint 3; returns 1 with the joint's position. With no such joint it copies the actor's position (the attached path
 * point's when attached) and returns 0. */
#include "npc.h"

int npc_hand_position(Actor *actor, int hand, RwV3d *out)
{
    int joint;
    void *frame;
    RwV3d *pos;

    joint = hand == 1 ? 11 : hand == 2 ? 12 : 3;
    frame = anim_find_frame_by_id(actor->anim, joint);
    if (frame) {
        frame_world_position(frame, out);
        return 1;
    }
    pos = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
    out->x = pos->x;
    out->y = pos->y;
    out->z = pos->z;
    return 0;
}
