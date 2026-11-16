/* body_head_world_test_alt 0x1a7140: UNCHECKED (match_check.py: NO MATCH, 18 words differ, ours 59 words, original 59; the offsets in y, x, z order give the original's float registers for the offsets, squares and scale; the joint components are loaded in a different order and land in f6, f7, f5 instead of the original's f8, f7, f6, which moves the three probe adds and stores).
 *
 * Debug twin of body_head_world_test: takes the head joint's (node 1001) world position, the offset from the body frame's position scaled to length 0.1 (vu0_sqrt), and draws a white sphere of radius 0.15 at joint + offset (debug_draw_sphere_white) instead of testing (verified: the words). */
#include "collision.h"
#include "attach.h"
#include "system.h"

void body_head_world_test_alt(Body *b)
{
    RwV3d joint, offset, probe, push;
    float scale;
    RwV3d *frame_pos;

    if (!actor_joint_world_position(b->actor, 1001, &joint))
        return;
    frame_pos = &b->frame->pos;
    offset.y = joint.y - frame_pos->y;
    offset.x = joint.x - frame_pos->x;
    offset.z = joint.z - frame_pos->z;
    scale = 0.1f / vu0_sqrt(offset.x * offset.x + offset.y * offset.y + offset.z * offset.z);
    push.x = scale * offset.x;
    push.y = scale * offset.y;
    push.z = scale * offset.z;
    probe.x = joint.x + push.x;
    probe.y = joint.y + push.y;
    probe.z = joint.z + push.z;
    debug_draw_sphere_white(&probe, 0.15f);
}
