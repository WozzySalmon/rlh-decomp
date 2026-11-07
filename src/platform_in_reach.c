/* platform_in_reach 0x1cd240: whether the actor is within `reach` of the point (a reach above 0); with `cone` set it must also be inside a 90 degree cone of the actor's facing toward the point. */
#include "platform.h"
#include "maths.h"

int platform_in_reach(RwV3d *point, Actor *actor, int cone, float reach)
{
    RwV3d here;
    RwV3d there;

    if (!actor)
        return 0;
    if (cone) {
        here = *point;
        there = *(actor->attach ? actor_target_position(actor->attach) : &actor->pos);
        if (!(0.0f < reach) || !(vu0_distance(&here, &there) <= reach))
            return 0;
        return actor_point_in_facing_cone(90.0f, actor, point, 0) != 0;
    }
    if (0.0f < reach) {
        here = *point;
        there = *(actor->attach ? actor_target_position(actor->attach) : &actor->pos);
        if (vu0_distance(&here, &there) <= reach)
            return 1;
    }
    return 0;
}
