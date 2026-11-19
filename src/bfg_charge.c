/* bfg_charge 0x1060f8: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * The export's range also holds the next routine, bfg_beam_update (state 2, 0x106218), written below.
 * BFG state 1 (charging). Raises the charge (data +0x88) by 1/30 s over the charge fill time (beam_charge_time in
 * mode 0, else other_charge_time), at most to 1.0; while the overcharge (+0x8c) is above 0 and below 1.0 raises it by
 * 1/30 s over the beam_charge_time; keeps clip 0x98 running at a rate equal to the charge and updates the glow (a tail
 * call of bfg_glow) (verified: disassembly; roles inferred). */
#include "bfg.h"
#include "gameplay.h"
#include "camera_actor.h"

void bfg_charge(Actor *actor)
{
    BfgData *d = BFG(actor);

    if (d->charge < 1.0f) {
        if (d->mode == 0)
            d->charge = d->charge + FRAME_TIME / d->beam_charge_time;
        else
            d->charge = d->charge + FRAME_TIME / d->other_charge_time;
        if (d->charge > 1.0f)
            d->charge = 1.0f;
    }
    if (d->overcharge > 0.0f && d->overcharge < 1.0f)
        d->overcharge = d->overcharge + FRAME_TIME / d->beam_charge_time;
    if (actor->anim->clip != 152)
        actor_start_clip(actor, 152, 1);
    actor->anim->rate = d->charge;
    bfg_glow(actor);
}

static __inline void bfg_v3_copy(RwV3d *d, RwV3d *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline void bfg_v3_set(RwV3d *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

/* bfg_beam_update 0x106218 (no export entry: the export folds it into bfg_charge's range, so it is written here,
 * right after it, and compared as part of it). BFG state 2, the beam firing. While the charge is above 0 it drains
 * it by 1/30 s over beam_time, keeps clip 0x98 running at twice the charge and updates the glow. Once the charge is
 * spent it tells the beam to stop (message 1), clears the charge and goes back to state 1. Otherwise it points the
 * beam: from bone 2, along the actor's (or its attachment's) forward axis made level and unit length on VU0, with
 * up as the world's y (verified from the words; roles inferred). */
void bfg_beam_update(Actor *actor)
{
    BfgData *d = BFG(actor);
    RwV3d pos, dir, up;
    float t[4] __attribute__((aligned(16)));
    RwMatrix m;
    float *p;
    Actor *beam;

    if (0.0f < d->charge) {
        d->charge = d->charge - FRAME_TIME / d->beam_time;
        if (actor->anim->clip != 152)
            actor_start_clip(actor, 152, 1);
        actor->anim->rate = d->charge + d->charge;
        bfg_glow(actor);
        if (d->charge <= 0.0f) {
            register int state __asm__("$2");   /* nudge: the original builds the 1 in v0 */

            actor_send_message(d->beam, actor, 1, 0, 0);
            state = 1;
            d->charge = 0.0f;
            ACTOR_STATE(actor) = state;
        } else {
            bfg_bone_position(&pos, actor, 2);
            if (actor->attach)
                bfg_v3_copy(&dir, (RwV3d *)((char *)path_point_position(actor->attach) + 32));
            else
                bfg_v3_copy(&dir, &actor->forward);
            bfg_v3_set(&up, 0.0f, 1.0f, 0.0f);
            dir.y = 0.0f;
            p = t;
            bfg_v3_copy((RwV3d *)p, &dir);
            __asm__ __volatile__(
                "lqc2 $vf5, 0(%2)\n\t"
                "vmul.xyz $vf4, $vf5, $vf5\n\t"
                "vaddy.x $vf4, $vf4, $vf4\n\t"
                "vaddz.x $vf4, $vf4, $vf4\n\t"
                "vrsqrt Q, $vf0w, $vf4x\n\t"
                "vwaitq\n\t"
                "vmulq.xyz $vf5, $vf5, Q\n\t"
                "vnop\n\t"
                "sqc2 $vf5, 0(%2)\n\t"
                : "=m"(*(Vec4f *)t) : "0"(*(Vec4f *)t), "r"(p));
            bfg_v3_copy(&dir, (RwV3d *)p);
            actor_matrix_look_along(&m, &dir, &up);
            beam = d->beam;
            bfg_v3_copy(&beam->right, &m.right);
            beam->flags |= 0x2000000;
            bfg_v3_copy(&beam->up, &m.up);
            bfg_v3_copy(&beam->forward, &m.at);
            bfg_v3_copy(&beam->pos, &pos);
        }
    }
}
