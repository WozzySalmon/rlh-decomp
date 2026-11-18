/* body_head_world_test_alt 0x1a7140: byte for byte the original's (match_check.py: MATCH, 2026-11-17, since the
 * head block is body_head_world_test's own: x, y and z go through dx, dy and dz locals with the frame's x read
 * straight off b->frame, which puts the joint's x, y and z in f8, f7 and f6 and keeps the offset squares and
 * stores in the original's order).
 *
 * Debug twin of body_head_world_test: takes the head joint's (node 1001) world position, the offset from the body frame's position scaled to length 0.1 (vu0_sqrt), and draws a white sphere of radius 0.15 at joint + offset (debug_draw_sphere_white) instead of testing (verified: the words). */
#include "collision.h"
#include "attach.h"
#include "system.h"

void body_head_world_test_alt(Body *b)
{
    RwV3d joint;
    RwV3d offset;
    float dz;
    RwV3d probe;
    RwV3d *fp;
    float dx;
    float scale;
    RwV3d push;
    float dy;

    if (!actor_joint_world_position(b->actor, 1001, &joint))
        return;
    fp = &b->frame->pos;
    dx = joint.x - b->frame->pos.x;
    dy = joint.y - fp->y;
    dz = joint.z - fp->z;
    offset.x = dx; offset.y = dy; offset.z = dz;
    scale = 0.1f / vu0_sqrt(dx * dx + dy * dy + dz * dz);
    push.x = scale * dx;
    push.y = scale * dy;
    push.z = scale * dz;
    probe.x = joint.x + push.x;
    probe.y = joint.y + push.y;
    probe.z = joint.z + push.z;
    debug_draw_sphere_white(&probe, 0.15f);
}
