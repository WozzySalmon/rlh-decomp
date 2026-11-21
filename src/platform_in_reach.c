/* platform_in_reach 0x1cd240: UNCHECKED (match_check.py: NO MATCH, 2 words differ, ours 136 words, original 136;
 * the cone branch's two tests branch to different places where the original's share one target; 2026-11-21: both
 * VU0 distances are maths.h's VU0_DISTANCE_T8 on one float[8] among the locals, 17 -> 2).
 * The forced match's notes: the VU0 distance copies
 * its operands into one aligned float[8] through a pinned pointer, the point and target copies are member by
 * member, and the cone branch tests 0 < reach && d <= reach in one positive condition.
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
        if (0.0f < reach && d <= reach)
            return actor_point_in_facing_cone(90.0f, actor, point, 0) != 0;
        return 0;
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
