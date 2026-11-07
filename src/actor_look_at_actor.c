/* actor_look_at_actor 0x19a518: turns the actor to face another. The directions are flat (y zeroed) between the two body-centre points (message 0x7e). Facing within 0.999 of exactly returns 1 after starting the idle clip; otherwise, when the facing is outside the `degrees` tolerance or a turn clip (0x11 / 0x12) is playing, turns toward the target (actor_close_in_on_target mode 0) and returns 1 (idling) once that turn reaches it; else 0. (verified from the disassembly; the roles are inferred) */
#include "npc.h"
#include "attach.h"
#include "camera_actor.h"

#define MSG_CENTRE_A 0x7e

int actor_look_at_actor(Actor *actor, Actor *target, float degrees)
{
    RwV3d from = {0.0f, 0.0f, 0.0f}, to = {0.0f, 0.0f, 0.0f}, dir;
    RwV3d *fwd;
    float cos_tolerance, dot;
    int clip;

    cos_tolerance = cos_table[(int)(degrees * 2048.0f / 360.0f) & TURN_MASK];
    actor_send_message(actor, actor, MSG_CENTRE_A, (int)&from, 0);
    actor_send_message(target, actor, MSG_CENTRE_A, (int)&to, 0);
    dir.x = to.x - from.x;
    dir.y = 0.0f;
    dir.z = to.z - from.z;
    camera_vu0_normalize(&dir);
    fwd = actor->attach ? (RwV3d *)((char *)path_point_position(actor->attach) + 0x20) : &actor->forward;
    dot = dir.x * fwd->x;
    fwd = actor->attach ? (RwV3d *)((char *)path_point_position(actor->attach) + 0x20) : &actor->forward;
    dot += dir.y * fwd->y;
    fwd = actor->attach ? (RwV3d *)((char *)path_point_position(actor->attach) + 0x20) : &actor->forward;
    dot += dir.z * fwd->z;
    if ((double)dot > 0.999) {
        actor_start_idle(actor);
        return 1;
    }
    clip = actor->anim->clip;
    if (dot < cos_tolerance || clip == 18 || clip == 17) {
        if (actor_close_in_on_target(actor, target, 1.0f, 0.0f, 0)) {
            actor_start_idle(actor);
            return 1;
        }
    }
    return 0;
}
