/* camera_look_point 0x1108b0: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the out copy
 * is three member assignments, the two caps are conditional expressions, the model-centre call is the kind check's
 * else with a return and the y adjustment follows the if, the 0.6 factor is a local, and two nudges pin it to
 * $f1).
 * The point a camera looks at on `target`: a joint of it (joint 1000 or more is passed to actor_joint_world_position), else for a character (flags +0x104 & 0x87) its position with y raised by up to its eye height scaled down with the xz distance squared from the viewer (capped at 36), else its model centre.
 * The shapes the original's words show (verified from the disassembly): out is copied
 * member by member (lwc1/swc1, not a block move); the two caps are conditional
 * expressions; the y adjustment comes after the kind check's if/else, so the
 * model-centre tail call sits between the cap's arms and it; and the 0.6 factor is
 * a local. */
#include "camera_scene.h"
#include "path.h"

#define ACTOR_KIND_FLAGS(a) (*(unsigned int *)((char *)(a) + 0x104))   /* 0x87: players, NPCs, creatures, vermin (inferred: QUERY_CHARACTERS) */
#define ACTOR_EYE_HEIGHT(a) (*(float *)((char *)(a) + 0x124))          /* doubled, capped at 1.7 (inferred) */

void camera_look_point(Actor *viewer, Actor *target, int joint, RwV3d *out)
{
    RwV3d *from, *to;
    float dist, height, h;
    register float k asm("$f1");      /* nudge: the original's 0.6 factor is in $f1 */
    register float rise asm("$f1");   /* nudge: and that dead register takes the rise */

    if (joint >= 1000) {
        actor_joint_world_position(target, joint, out);
        return;
    }
    if (ACTOR_KIND_FLAGS(target) & 0x87) {
        to = target->attach ? actor_target_position(target->attach) : &target->pos;
        out->x = to->x;
        out->y = to->y;
        out->z = to->z;
        from = viewer->attach ? actor_target_position(viewer->attach) : &viewer->pos;
        to = target->attach ? actor_target_position(target->attach) : &target->pos;
        dist = vec3_distance_squared_xz(from, to);
        dist = dist < 0.0f ? 0.0f : (dist > 36.0f ? 36.0f : dist);
        h = ACTOR_EYE_HEIGHT(target) + ACTOR_EYE_HEIGHT(target);
        if (!(h < 1.7f))
            height = 1.7f;
        else
            height = h;
    } else {
        actor_model_center(target, out);
        return;
    }
    k = 0.6f;
    rise = height - height / 1.7f * k * dist / 36.0f;
    out->y = out->y + rise;
}
