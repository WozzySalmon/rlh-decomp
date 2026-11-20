/* bfg_missile_recoil 0x106720: UNCHECKED (match_check.py: NO MATCH, 66 words differ, ours 114 words, original 116;
 * the forward vector's floats sit in other registers (its x in f2 where the original has f1) and the unit vector
 * is built before the forward vector's y and z copies where the original builds it after; 2026-11-20: was a forced
 * match, its register pin and empty asm dropped by the owner's rule of 2026-11-19). The forced match's notes: the
 * unit vector is filled and read back through a pointer local, the scale is the -4.0 / 2.0 division done at run
 * time, and particle_missile_exhaust is declared with its floats first, as the original writes them.
 * This file goes with the proposed include/ammo.h (floats first) and needs src/particle_missile_exhaust.c's
 * parameter list permuted the same way in its signature only (its body is unchanged; every parameter keeps its
 * register, and its built code is identical, checked with cmp.py).
 * BFG state 3 (missile recoil). While clip 0x99 plays: at the clip's event frame it sets the overcharge-effect
 * handle (+0x98) and the burst (+0x94) to -1 (one store: the original jumps to the tail's store of the value -1);
 * before it (frame below the event frame) it emits a missile-exhaust trail from model frame 4: the unit forward axis
 * (the attach point's, else the actor's) scaled by -4 / 2 is the direction, two colours from 0x40f550 and 0x40f558
 * set the particle colour range, and particle_missile_exhaust adds 4 particles (cone 15, life 2, size 0.1, rate 0.5)
 * into the burst kept at +0x94. Any other clip, or the clip done, returns to state 0 (verified: disassembly; roles
 * inferred). The unit vector is filled and read back through a pointer local, which is what makes the original reload
 * the direction's words from the stack, and the scale is the -4.0 / 2.0 division the original does at run time. */
#include "bfg.h"
#include "gameplay.h"
#include "ammo.h"
#include "attach.h"
#include "maths.h"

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

void bfg_missile_recoil(Actor *actor)
{
    BfgData *d = BFG(actor);
    RwV3d pos;
    BfgColour colour_a, colour_b;
    RwV3d direction;
    RwV3d unit __attribute__((aligned(16)));
    RwV3d *v;
    void *frame;
    int current;
    float x;

    if (actor->anim->clip != 153 || actor_clip_done(actor)) {
        ACTOR_STATE(actor) = 0;
    } else {
        current = actor_clip_frame(actor);
        if (current == actor->anim->record->event_frame) {
            d->spark_effect = -1;
            d->overcharge_effect = -1;
        } else if (current < (int)actor->anim->record->event_frame) {
            frame = anim_find_frame_by_id(actor->anim, 4);
            if (frame) {
                float two = 2.0f;
                float scale;
                frame_world_position(frame, &pos);
                colour_a = bfg_exhaust_colour_a;
                colour_b = bfg_exhaust_colour_b;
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
                scale = -4.0f / two;
                direction.x = direction.x * scale;
                direction.y = direction.y * scale;
                direction.z = direction.z * scale;
                particle_set_colour_range(colour_a.rgba, colour_b.rgba);
                d->spark_effect = particle_missile_exhaust(15.0f, 2.0f, 0.1f, 0.5f, &pos, &direction, 4, d->spark_effect);
            }
        }
    }
}
