/* bfg_fire_missile 0x106d48: UNCHECKED (match_check.py: NO MATCH, 3 words differ, ours 122 words, original 122;
 * the forward vector's x is in $f0 where the original keeps it in $f1 (loads at the two arms and its store), and
 * copying the vector whole moves far more (as in bfg_fire_shot); 2026-11-20: was a forced match, its register pin
 * dropped by the owner's rule of 2026-11-19).
 * Fires a missile (mode 3) once the charge is spent (0 or less; with charge left it returns to state 0): places the
 * missile gun (data +0xa8) at the position of model frame 8 with the BFG's orientation, stops the effects, plays clip
 * 0x99 (play-once) at rate 1.0 and hitscans with the gun and the missile record (0x411650) at the player; the
 * projectile it returns is owned by the BFG, gets bfg_missile_free as its free hook (actor +0xcc), raises the in-flight
 * count (+0xac) and the BFG enters state 3; with no projectile it returns to state 0 (verified: disassembly; roles
 * inferred). weapon_hitscan's result is the projectile actor here (its prototype says int). The first forward float
 * is read into a register variable in $f1: that is the register the original's allocation puts it in, and tying it
 * there is the only non-C-looking line (no instruction is pasted). */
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

void bfg_fire_missile(Actor *actor)
{
    BfgData *d = BFG(actor);
    RwV3d pos;
    RwV3d direction;
    BfgAlignedMatrix matrix;
    BfgAlignedMatrix *src;
    RwV3d *v;
    float x;   /* the forward vector's x */
    Actor *gun;
    Actor *missile;

    if (d->charge > 0.0f) {
        ACTOR_STATE(actor) = 0;
    } else {
        bfg_bone_position(&pos, actor, 8);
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
        gun = d->missile_gun;
        copy_vec(&gun->right, &matrix.matrix.right);
        copy_vec(&gun->up, &matrix.matrix.up);
        copy_vec(&gun->forward, &matrix.matrix.at);
        gun->flags |= ACTOR_MOVED;
        copy_vec(&gun->pos, &pos);
        bfg_stop_effects(actor);
        actor_start_clip(actor, 153, 2);
        actor->anim->rate = 1.0f;
        missile = (Actor *)weapon_hitscan((Weapon *)d->missile_gun, &pos, &direction, controlled_actor, (int)&bfg_missile_record);
        if (missile) {
            ACTOR_STATE(actor) = 3;
            missile->destroy = bfg_missile_free;
            missile->owner = actor;
            d->missiles_in_flight++;
        } else {
            ACTOR_STATE(actor) = 0;
        }
    }
}
