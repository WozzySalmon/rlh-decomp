/* actor_look_at_actor 0x19a518: UNCHECKED (match_check.py: NO MATCH, 92 words differ, ours 155 words, original
 * 158, ours 155 words, original
 * 158; the axis copies come back from registers where the original reads the stack, and the direction operands
 * take other float registers).
 * The forced match's notes: the direction is
 * normalised in place through a helper that fills its aligned block through a pointer register, the forward axis
 * is copied by a macro that reads the axis x inside each arm of the attach test and reads the copy back from the
 * stack, from.x is pinned to f2 and the axis x to f1, and the turn-clip word is read inside the test rather than
 * before it.
 * Turns the actor to face another. The directions are flat (y zeroed) between the two body-centre points (message
 * 0x7e). Facing within 0.999 of exactly returns 1 after starting the idle clip; otherwise, when the facing is
 * outside the `degrees` tolerance or a turn clip (0x11 / 0x12) is playing, turns toward the target
 * (actor_close_in_on_target mode 0) and returns 1 (idling) once that turn reaches it; else 0. (verified from the
 * disassembly; the roles are inferred) */
#include "npc.h"
#include "attach.h"
#include "camera_actor.h"

/* The direction's own unit vector on VU0, filled through a float pointer to an aligned block that shares its
 * stack slot with the first forward-axis copy (the original's block is at the same address as that copy).
 * The fourth word of the block is left unwritten (verified from the disassembly). */
/* The actor's forward axis (the attach matrix's row at +0x20 of the path point, else the actor's forward
 * axis at +0x80) copied to a vector of its own and one component of it read back. The x is read inside
 * each arm of the choice, as the original's loads show (verified: one lwc1 per arm). */
#define FORWARD_EXPR(comp) \
    ({ \
        RwV3d t; \
        RwV3d *p; \
        float x; \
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
 \
        t.comp; \
    })

int actor_look_at_actor(Actor *actor, Actor *target, float degrees)
{
    RwV3d from, to, dir;
    /* The aligned VU0 block and the first forward-axis copy share one stack slot, as in the original. */
    union { u_long128 b; RwV3d v; } blk;
    float cos_tolerance, dot;
    float fx;

    cos_tolerance = cos_table[(int)(degrees * 2048.0f / 360.0f) & TURN_MASK];
    actor_send_message(actor, actor, MSG_AIM_POINT, (int)&from, 0);
    actor_send_message(target, actor, MSG_AIM_POINT, (int)&to, 0);
    fx = from.x;
    dir.x = to.x - fx;
    dir.y = 0.0f;
    dir.z = to.z - from.z;
    {
        float *np = (float *)&blk;
        np[0] = dir.x;
        np[1] = dir.y;
        np[2] = dir.z;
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
            : : "r"(np) : "memory");
        dir.x = np[0];
        dir.y = np[1];
        dir.z = np[2];
    }
    {
        RwV3d *p;
        float x;
        if (actor->attach) {
            p = (RwV3d *)((char *)path_point_position(actor->attach) + 32);
            x = p->x;
        } else {
            p = &actor->forward;
            x = p->x;
        }
        blk.v.y = p->y;
        blk.v.x = x;
        blk.v.z = p->z;
        dot = dir.x * blk.v.x;
    }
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
