/* bfg_bone_position 0x105168: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * The world position of the model frame with the given id (anim_find_frame_by_id on the actor's animation record);
 * when it has no such frame, the actor's own position (the attached point's when attached). Written to *out, which is
 * returned (verified: disassembly). */
#include "bfg.h"
#include "path.h"

RwV3d *bfg_bone_position(RwV3d *out, Actor *actor, int bone)
{
    RwV3d pos;
    void *frame = anim_find_frame_by_id(actor->anim, bone);
    RwV3d *p;

    if (frame) {
        frame_world_position(frame, &pos);
    } else {
        p = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
        pos.x = p->x;
        pos.y = p->y;
        pos.z = p->z;
    }
    out->x = pos.x;
    out->y = pos.y;
    out->z = pos.z;
    return out;
}
