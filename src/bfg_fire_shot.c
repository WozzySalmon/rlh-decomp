/* bfg_fire_shot 0x106f30: UNCHECKED (match_check.py: NO MATCH, 3 words differ, ours 112 words, original 112; the
 * forward vector's x is in $f0 where the original keeps it in $f1 (loads at the two arms and its store), and
 * copying the vector whole moves far more; 2026-11-20: was a forced match, its register pin dropped by the owner's
 * rule of 2026-11-19).
 * Fires the shotgun blast (mode 2) once no charge is left (with charge left it returns to state 0): places the shot gun
 * (data +0xa4) at the position of model frame 13 with the BFG's orientation, stops the effects, hitscans with the gun
 * and the shot record (0x411720) at the player, plays clip 0x36 (play-once) at rate 1.0 and enters state 4 (verified:
 * disassembly; roles inferred). The first forward float is read into a register variable in $f1: that is the register
 * the original's allocation puts it in, and tying it there is the only non-C-looking line (no instruction is pasted). */
#include "bfg.h"
#include "gameplay.h"
#include "attach.h"
#include "weapon.h"

static __inline__ void copy_vec(RwV3d *dst, RwV3d *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

void bfg_fire_shot(Actor *actor)
{
    BfgData *d = BFG(actor);
    RwV3d pos;
    RwV3d direction;
    BfgAlignedMatrix matrix;
    BfgAlignedMatrix *src;
    RwV3d *v;
    float x;   /* the forward vector's x */
    Actor *gun;

    if (d->charge > 0.0f) {
        ACTOR_STATE(actor) = 0;
    } else {
        bfg_bone_position(&pos, actor, 13);
        if (actor->attach) {
            v = (RwV3d *)((char *)path_point_position(actor->attach) + 0x20);
            x = v->x;
        } else {
            v = &actor->forward;
            x = v->x;
        }
        direction.x = x;
        direction.y = v->y;
        direction.z = v->z;
        if (actor->attach)
            src = (BfgAlignedMatrix *)path_point_position(actor->attach);
        else
            src = (BfgAlignedMatrix *)&actor->right;
        matrix = *src;
        gun = d->shot_gun;
        copy_vec(&gun->right, &matrix.matrix.right);
        copy_vec(&gun->up, &matrix.matrix.up);
        copy_vec(&gun->forward, &matrix.matrix.at);
        gun->flags |= ACTOR_MOVED;
        copy_vec(&gun->pos, &pos);
        bfg_stop_effects(actor);
        weapon_hitscan((Weapon *)d->shot_gun, &pos, &direction, controlled_actor, (int)&bfg_shot_record);
        actor_start_clip(actor, 54, 2);
        actor->anim->rate = 1.0f;
        ACTOR_STATE(actor) = 4;
    }
}
