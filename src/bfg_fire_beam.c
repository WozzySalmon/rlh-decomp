/* bfg_fire_beam 0x1069f8: UNCHECKED (match_check.py: NO MATCH, 2 words differ, ours 86 words, original 86; every word matches but the register of the final state store: the original stores the 2 from $v0, ours from $v1 (an allocation choice that no source change moved)).
 * Fires the beam (mode 0) once the charge is 1.0 or more: clears the overcharge, copies the BFG's matrix (the attach
 * point's when attached) and the position of model frame 2 into the beam Prop (data +0x9c), marks it moved, sends it
 * message 1 and enters state 2 (verified: disassembly; roles inferred). */
#include "bfg.h"
#include "gameplay.h"
#include "attach.h"

static __inline__ void copy_vec(RwV3d *dst, RwV3d *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

void bfg_fire_beam(Actor *actor)
{
    BfgData *d = BFG(actor);
    RwV3d pos;
    BfgAlignedMatrix matrix;
    BfgAlignedMatrix *src;
    Actor *beam;

    if (!(d->charge < 1.0f)) {
        d->overcharge = 0.0f;
        bfg_bone_position(&pos, actor, 2);
        if (actor->attach)
            src = (BfgAlignedMatrix *)path_point_position(actor->attach);
        else
            src = (BfgAlignedMatrix *)&actor->right;
        matrix = *src;
        beam = d->beam;
        copy_vec(&beam->right, &matrix.matrix.right);
        copy_vec(&beam->up, &matrix.matrix.up);
        copy_vec(&beam->forward, &matrix.matrix.at);
        beam->flags |= ACTOR_MOVED;
        copy_vec(&beam->pos, &pos);
        actor_send_message(beam, actor, 1, 0, 0);
        ACTOR_STATE(actor) = 2;
    }
}
