/* actor_turn_full 0x18c8c0: turns the actor's whole orientation toward `point` (away: from it) by at most `step` radians. The target orientation comes from actor_face_point_full; the angle between the current facing (the attachment's path point +0x20 or the actor's forward) and the direction is compared with `step`: within it the target matrix is copied in and 1 returned, else both orientations become quaternions and are slerped by step/angle (verified from the disassembly). Writes the rows at actor+0x60/0x70/0x80. Returns 0 when actor_face_point_full fails. */
#include "npc.h"
#include "attach.h"

int actor_turn_full(Actor *actor, RwV3d *point, int away, float step)
{
    RwV3d d, F;
    RwMatrix out;
    float q_target[4], q_cur[4], q_out[4];
    RwV3d *src;
    float angle;
    int reached = 0;

    d.x = point->x - actor->pos.x;
    d.y = point->y - actor->pos.y;
    d.z = point->z - actor->pos.z;
    if (away) {
        d.x = -d.x;
        d.y = -d.y;
        d.z = -d.z;
    }
    if (!actor_face_point_full(actor, &out, &d))
        return 0;
    if (actor->attach)
        src = (RwV3d *)((char *)path_point_position(actor->attach) + 0x20);
    else
        src = &actor->forward;
    F = *src;
    angle = vec3_angle_between(&F, &d);
    if (angle < step) {
        reached = 1;
    } else {
        matrix_to_quat(&out, q_target);
        if (actor->attach)
            matrix_to_quat((RwMatrix *)path_point_position(actor->attach), q_cur);
        else
            matrix_to_quat((RwMatrix *)&actor->right, q_cur);
        quat_slerp(q_cur, q_target, q_out, step / angle);
        quat_to_matrix(&out, q_out);
    }
    actor->right = out.right;
    actor->body_pos = out.up;
    actor->forward = out.at;
    return reached;
}
