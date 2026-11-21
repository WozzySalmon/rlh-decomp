/* platform_in_reach 0x1cd240: byte for byte the original's (match_check.py: MATCH, 2026-11-21, since the cone
 * branch returns its whole test as one && expression).
 * Both VU0 distances are maths.h's VU0_DISTANCE_T8 on one float[8] among the locals (2026-11-21).
 * Whether the actor is within `reach` of the point (a reach above 0); with `cone` set it must also be inside a 90
 * degree cone of the actor's facing toward the point. */
#include "platform.h"
#include "maths.h"



int platform_in_reach(RwV3d *point, Actor *actor, int cone, float reach)
{
    RwV3d here;
    RwV3d there;
    float t[8] __attribute__((aligned(16)));
    float vu0_dist;
    RwV3d *p;
    float d;
    int r;

    if (!actor)
        return 0;
    if (cone) {
        here.x = point->x; here.y = point->y; here.z = point->z;
        p = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
        there.x = p->x; there.y = p->y; there.z = p->z;
        VU0_DISTANCE_T8(d, t, here, there);
        return 0.0f < reach && d <= reach && actor_point_in_facing_cone(90.0f, actor, point, 0) != 0;
    }
    r = 0;
    if (0.0f < reach) {
        here.x = point->x; here.y = point->y; here.z = point->z;
        p = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
        there.x = p->x; there.y = p->y; there.z = p->z;
        VU0_DISTANCE_T8(vu0_dist, t, here, there);
        if (vu0_dist <= reach)
            r = 1;
    }
    return r;
}
