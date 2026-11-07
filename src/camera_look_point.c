/* camera_look_point 0x1108b0: the point a camera looks at on `target`: a joint of it (joint 1000 or more is passed to actor_joint_world_position), else for a character (flags +0x104 & 0x87) its position with y raised by up to its eye height scaled down with the xz distance squared from the viewer (capped at 36), else its model centre. */
#include "camera_scene.h"
#include "path.h"

#define ACTOR_KIND_FLAGS(a) (*(unsigned int *)((char *)(a) + 0x104))   /* 0x87: players, NPCs, creatures, vermin (inferred: QUERY_CHARACTERS) */
#define ACTOR_EYE_HEIGHT(a) (*(float *)((char *)(a) + 0x124))          /* doubled, capped at 1.7 (inferred) */

void camera_look_point(Actor *viewer, Actor *target, int joint, RwV3d *out)
{
    RwV3d *from, *to;
    float dist, height;

    if (joint >= 1000) {
        actor_joint_world_position(target, joint, out);
        return;
    }
    if (!(ACTOR_KIND_FLAGS(target) & 0x87)) {
        actor_model_center(target, out);
        return;
    }
    *out = *(target->attach ? actor_target_position(target->attach) : &target->pos);
    from = viewer->attach ? actor_target_position(viewer->attach) : &viewer->pos;
    to = target->attach ? actor_target_position(target->attach) : &target->pos;
    dist = vec3_distance_squared_xz(from, to);
    if (dist < 0.0f)
        dist = 0.0f;
    else if (dist > 36.0f)
        dist = 36.0f;
    height = ACTOR_EYE_HEIGHT(target) + ACTOR_EYE_HEIGHT(target);
    if (!(height < 1.7f))
        height = 1.7f;
    out->y = out->y + (height - height / 1.7f * 0.6f * dist / 36.0f);
}
