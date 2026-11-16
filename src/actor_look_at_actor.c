/* actor_look_at_actor 0x19a518: byte for byte the original's (match_check.py: MATCH, 2026-11-14, since the
 * direction is normalised in place through a helper that fills its aligned block through a pointer register, the
 * forward axis is copied by a macro that reads the axis x inside each arm of the attach test and reads the copy
 * back from the stack, from.x is pinned to f2 and the axis x to f1, and the turn-clip word is read inside the test
 * rather than before it).
 * Turns the actor to face another. The directions are flat (y zeroed) between the two body-centre points (message
 * 0x7e). Facing within 0.999 of exactly returns 1 after starting the idle clip; otherwise, when the facing is
 * outside the `degrees` tolerance or a turn clip (0x11 / 0x12) is playing, turns toward the target
 * (actor_close_in_on_target mode 0) and returns 1 (idling) once that turn reaches it; else 0. (verified from the
 * disassembly; the roles are inferred) */
#include "npc.h"
#include "attach.h"
#include "camera_actor.h"

#define MSG_CENTRE_A 0x7e

/* dir = its own unit vector on VU0, as camera_vu0_normalize does, but filling the 16-byte block through
 * a pointer register and leaving the block's fourth word unwritten (verified: the original does both). */
static __inline__ void normalize_dir(RwV3d *dir)
{
    float t[4] __attribute__((aligned(16)));
    float *pa;

    __asm__("" : "=r"(pa) : "0"(t)); /* nudge: the original fills the block through v0; GCC must not fold its address */
    t[0] = dir->x;
    pa[1] = dir->y;
    pa[2] = dir->z;
    __asm__ __volatile__(
        "lqc2 $vf5, 0(%0)\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vrsqrt Q, $vf0w, $vf4x\n\t"
        "vwaitq\n\t"
        "vmulq.xyz $vf5, $vf5, Q\n\t"
        "vnop\n\t"
        "sqc2 $vf5, 0(%0)"
        : : "r"(pa) : "memory");
    dir->x = t[0];
    dir->y = pa[1];
    dir->z = pa[2];
}

/* The actor's forward axis (the attach matrix's row at +0x20 of the path point, else the actor's forward
 * axis at +0x80) copied to a vector of its own and one component of it read back. The x is read inside
 * each arm of the choice, as the original's loads show (verified: one lwc1 per arm). */
#define FORWARD_EXPR(comp) \
    ({ \
        RwV3d t; \
        RwV3d *p; \
        register float x asm("$f1"); /* nudge: the original keeps the axis x in f1 */ \
        if (actor->attach) { \
            p = (RwV3d *)((char *)path_point_position(actor->attach) + 32); \
            x = p->x; \
        } else { \
            p = &actor->forward; \
            x = p->x; \
        } \
        t.x = x; \
        t.y = p->y; \
        t.z = p->z; \
        asm volatile("" : "+m"(t)); /* nudge: the original reads the copy back from the stack, not the pointers */ \
        t.comp; \
    })

int actor_look_at_actor(Actor *actor, Actor *target, float degrees)
{
    RwV3d from, to, dir;
    float cos_tolerance, dot;
    register float fx asm("$f2"); /* nudge: the original loads from.x into f2 */

    cos_tolerance = cos_table[(int)(degrees * 2048.0f / 360.0f) & TURN_MASK];
    actor_send_message(actor, actor, MSG_CENTRE_A, (int)&from, 0);
    actor_send_message(target, actor, MSG_CENTRE_A, (int)&to, 0);
    fx = from.x;
    dir.x = to.x - fx;
    dir.y = 0.0f;
    dir.z = to.z - from.z;
    normalize_dir(&dir);
    dot = dir.x * FORWARD_EXPR(x);
    dot += dir.y * FORWARD_EXPR(y);
    dot += dir.z * FORWARD_EXPR(z);
    if ((double)dot > 0.999) {
        actor_start_idle(actor);
        return 1;
    }
    if (dot < cos_tolerance || actor->anim->clip == 18 || actor->anim->clip == 17) {
        if (actor_close_in_on_target(actor, target, 1.0f, 0.0f, 0)) {
            actor_start_idle(actor);
            return 1;
        }
    }
    return 0;
}
