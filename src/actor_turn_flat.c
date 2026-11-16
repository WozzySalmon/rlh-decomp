/* actor_turn_flat 0x18c580: turns the actor's facing about y toward `point` (away: from it) by at most `step`
 * radians. The wanted direction D is the flat, normalised offset (the opposite when away); the current F is the
 * flat forward of the attachment's path point or of the actor. Within `step` of D it takes D and returns 1; else F
 * is rotated by +-step (sign from F x D's y) through the sin/cos tables. The new facing goes through
 * actor_face_direction with up = +y and its three rows are copied into actor+0x60/0x70/0x80 (verified from the
 * disassembly; the +0x70 row is the matrix's up row, named `up` in actor.h). */
#include "npc.h"
#include "attach.h"
#include "camera_actor.h"
#include "chase.h"

int actor_turn_flat(Actor *actor, RwV3d *point, int away, float step)
{
    RwV3d D, F, dir, up;
    RwMatrix out;
    RwV3d *src;
    int reached = 0;
    int ok;

    D.x = point->x - actor->pos.x;
    D.y = 0.0f;
    D.z = point->z - actor->pos.z;
    camera_vu0_normalize(&D);
    if (actor->attach)
        src = (RwV3d *)((char *)path_point_position(actor->attach) + 0x20);
    else
        src = &actor->forward;
    F.x = src->x;
    F.y = 0.0f;
    F.z = src->z;
    if (away) {
        D.x = -D.x;
        D.y = -D.y;
        D.z = -D.z;
    }
    if (vec3_angle_between(&F, &D) < step) {
        reached = 1;
        F = D;
    } else {
        float cy = -(F.x * D.z - D.x * F.z);
        float sign = (0.0f <= cy) ? 1.0f : -1.0f;
        int idx = (int)(sign * step * 2048.0f / 6.2831855f) & TURN_MASK;
        float s = sin_table[idx];
        float c = cos_table[idx];
        float nx = c * F.x + s * F.z;
        float ny = c * F.y + s * 0.0f;
        float nz = c * F.z + s * -F.x;
        F.x = nx;
        F.y = ny;
        F.z = nz;
    }
    dir = F;
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    ok = actor_face_direction(&out, &dir, &up);
    if (!ok)
        return 0;
    actor->right = out.right;
    actor->up = out.up;
    actor->forward = out.at;
    return reached;
}
