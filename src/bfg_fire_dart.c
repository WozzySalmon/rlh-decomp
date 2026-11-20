/* bfg_fire_dart 0x106b50: UNCHECKED (match_check.py: NO MATCH, 12 words differ, ours 125 words, original 125; the
 * forward vector's x is in f0 where the original has f1, and the up vector's setup (with its 1.0) comes before the
 * forward vector's z copy where the original has it after; 2026-11-20: was a forced match, its register pin and
 * empty asm dropped by the owner's rule of 2026-11-19). The forced match's notes: one pointer local holds the
 * forward vector and then the unit vector, and an empty asm (a compiler nudge, no instruction) keeps the up
 * vector's setup after the forward vector's y and z copies.
 * The forward float is a register variable in $f1 for the reason bfg_fire_shot gives: that is the register the
 * original's allocation puts it in (no instruction is pasted).
 * Fires one dart burst (mode 1) when the charge is at least 1 / darts_per_charge: aims along the forward axis
 * (the attach point's, else the actor's) flattened to the ground plane and normalised on VU0, builds a matrix looking
 * along it, places the dart gun (data +0xa0) with it at the position of model frame 2, lowers the charge by that
 * share, hitscans with the gun and the dart record (0x411580) at the player (controlled_actor) and enters state 1
 * (verified: disassembly; roles inferred). */
#include "bfg.h"
#include "gameplay.h"
#include "attach.h"
#include "weapon.h"
#include "camera_actor.h"

static __inline__ void copy_vec(RwV3d *dst, RwV3d *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static __inline__ void set_vec(RwV3d *p, float x, float y, float z)
{
    p->x = x;
    p->y = y;
    p->z = z;
}

/* v must be 16-byte aligned with 16 bytes of room (lqc2 / sqc2 move all four words). */
static __inline__ void unit_vector(RwV3d *v)
{
    __asm__ __volatile__(
        "lqc2 $vf5, 0(%0)\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vrsqrt Q, $vf0w, $vf4x\n\t"
        "vwaitq\n\t"
        "vmulq.xyz $vf5, $vf5, Q\n\t"
        "vnop\n\t"
        "sqc2 $vf5, 0(%0)\n\t"
        : : "r"(v) : "memory");
}

void bfg_fire_dart(Actor *actor)
{
    BfgData *d = BFG(actor);
    RwV3d pos;
    RwV3d direction;
    RwV3d up;
    RwV3d unit __attribute__((aligned(16)));
    RwV3d *v;
    Actor *gun;
    float cost;
    float x;   /* the forward vector's x (the original keeps it in f1) */

    if (!(d->charge < 1.0f / (float)d->darts_per_charge)) {
        bfg_bone_position(&pos, actor, 2);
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
        v = &unit;
        set_vec(&up, 0.0f, 1.0f, 0.0f);
        direction.y = 0.0f;
        {
            RwV3d *u = v;

            u->x = direction.x;
            u->y = direction.y;
            u->z = direction.z;
        }
        unit_vector(v);
        {
            RwV3d *u = v;

            direction.x = u->x;
            direction.y = u->y;
            direction.z = u->z;
        }
        {
        RwMatrix matrix;

        actor_matrix_look_along(&matrix, &direction, &up);
        gun = d->dart_gun;
        copy_vec(&gun->right, &matrix.right);
        gun->flags |= ACTOR_MOVED;
        copy_vec(&gun->up, &matrix.up);
        copy_vec(&gun->forward, &matrix.at);
        copy_vec(&gun->pos, &pos);
        }
        cost = 1.0f / (float)d->darts_per_charge;
        d->charge = d->charge - cost;
        weapon_hitscan((Weapon *)gun, &pos, &direction, controlled_actor, (int)&bfg_dart_record);
        ACTOR_STATE(actor) = 1;
    }
}
