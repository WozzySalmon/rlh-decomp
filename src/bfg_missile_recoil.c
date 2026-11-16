/* bfg_missile_recoil 0x106720: UNCHECKED (match_check.py: NO MATCH, 68 words differ, ours 109 words, original 116;
 * the control flow, calls, constants and the colour copies are the original's; the forward vector is scaled by
 * -4.0 / 2.0 where the original divides at run time, the unit vector is built from different loads (the original
 * reloads the three floats from the stack and addresses its copy through a register), and the first float of the
 * vector is loaded in $f0 where the original uses $f1).
 * BFG state 3 (missile recoil). While clip 0x99 plays: at the clip's event frame it sets the overcharge-effect handle
 * (+0x98) to -1; before it (frame below the event frame) it emits a missile-exhaust trail from model frame 4: the
 * unit forward axis (the attach point's, else the actor's) scaled by -2 is the direction, two colours from 0x40f550
 * and 0x40f558 set the particle colour range, and particle_missile_exhaust adds 4 particles (cone 15, life 2, size 0.1,
 * rate 0.5) into the burst kept at +0x94. Any other clip, or the clip done, returns to state 0 (verified:
 * disassembly; roles inferred). */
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

    if (actor->anim->clip != 153 || actor_clip_done(actor)) {
        ACTOR_STATE(actor) = 0;
    } else {
        current = actor_clip_frame(actor);
        if (current == actor->anim->record->event_frame) {
            d->overcharge_effect = -1;
        } else if (current < (int)actor->anim->record->event_frame) {
            frame = anim_find_frame_by_id(actor->anim, 4);
            if (frame) {
                frame_world_position(frame, &pos);
                colour_a = bfg_exhaust_colour_a;
                colour_b = bfg_exhaust_colour_b;
                if (actor->attach) {
                    v = (RwV3d *)((char *)path_point_position(actor->attach) + 0x20);
                    direction.x = v->x;
                } else {
                    v = &actor->forward;
                    direction.x = v->x;
                }
                direction.y = v->y;
                direction.z = v->z;
                unit.x = direction.x;
                unit.y = direction.y;
                unit.z = direction.z;
                unit_vector(&unit);
                direction.x = unit.x;
                direction.y = unit.y;
                direction.z = unit.z;
                direction.x = direction.x * (-4.0f / 2.0f);
                direction.y = direction.y * (-4.0f / 2.0f);
                direction.z = direction.z * (-4.0f / 2.0f);
                particle_set_colour_range(colour_a.rgba, colour_b.rgba);
                d->spark_effect = particle_missile_exhaust(&pos, &direction, 4, d->spark_effect, 15.0f, 2.0f, 0.1f, 0.5f);
            }
        }
    }
}
