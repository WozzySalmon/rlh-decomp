/* actor_look_at_actor 0x19a518: byte for byte the original's (match_check.py: MATCH).
 * Turns the actor to face another. The directions are flat (y zeroed) between the two body-centre points (message
 * 0x7e). Facing within 0.999 of exactly returns 1 after starting the idle clip; otherwise, when the facing is
 * outside the `degrees` tolerance or a turn clip (0x11 / 0x12) is playing, turns toward the target
 * (actor_close_in_on_target mode 0) and returns 1 (idling) once that turn reaches it; else 0. (verified from the
 * disassembly; the roles are inferred) */
#include "npc.h"
#include "attach.h"
#include "camera_actor.h"

static __inline__ void copy_vec3(RwV3d *dst, RwV3d *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

/* The actor's forward axis (the attach matrix's row at +0x20 of the path point, else the actor's forward
 * axis at +0x80) copied into *out. Writing the copy in both arms lets jump2 merge the shared tail while
 * keeping the stack reloads after the merge (verified). */
static __inline__ void get_forward(Actor *actor, RwV3d *out)
{
    if (actor->attach) {
        copy_vec3(out, &((RwMatrix *)path_point_position(actor->attach))->at);
    } else {
        copy_vec3(out, &actor->forward);
    }
}

int actor_look_at_actor(Actor *actor, Actor *target, float degrees)
{
    RwV3d from, to, dir;
    /* The aligned VU0 block and the first forward-axis copy share one stack slot, as in the original. */
    union { u_long128 b; RwV3d v; } blk;
    RwV3d fwd_y, fwd_z;
    float cos_tolerance, dot;

    cos_tolerance = cos_table[(int)(degrees * 2048.0f / 360.0f) & TURN_MASK];
    actor_send_message(actor, actor, MSG_AIM_POINT, (int)&from, 0);
    actor_send_message(target, actor, MSG_AIM_POINT, (int)&to, 0);
    dir.x = to.x - from.x;
    dir.y = 0.0f;
    dir.z = to.z - from.z;
    {
        float *np = (float *)&blk;
        np[0] = dir.x;
        np[1] = dir.y;
        np[2] = dir.z;
        VU0_NORMALIZE_AT(np);
        dir.x = np[0];
        dir.y = np[1];
        dir.z = np[2];
    }
    get_forward(actor, &blk.v);
    dot = dir.x * blk.v.x;
    get_forward(actor, &fwd_y);
    dot += dir.y * fwd_y.y;
    get_forward(actor, &fwd_z);
    dot += dir.z * fwd_z.z;
    if ((double)dot > 0.999) {
        actor_start_idle(actor);
        return 1;
    }
    if (dot < cos_tolerance || actor->anim->clip == 18 || actor->anim->clip == 17) {
        if (actor_close_in_on_target(actor, target, 1.0f, 0, 0.0f)) {
            actor_start_idle(actor);
            return 1;
        }
    }
    return 0;
}
