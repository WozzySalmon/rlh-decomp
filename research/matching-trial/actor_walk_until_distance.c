/* actor_walk_until_distance 0x199710: matching trial (MATCH, 2026-11-08). 1 when the actor is within `distance` of the point (compared at the actor's own height). Otherwise turns toward it (armour record +0x10 x speed ramp), raises its speed ramp, walks the clip 41 at the record's +4 speed, returns 0. */
#include "actor.h"
#include "maths.h"

/* 0x198f98: the original call also passes the point in a1 (the callee ignores it). */
void actor_speed_scale_add(Actor *actor, RwV3d *point, float speed);

int actor_walk_until_distance(Actor *actor, RwV3d *point, float distance)
{
    RwV3d there;
    RwV3d *me;
    float height;

    me = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
    height = me->y;

    there.x = point->x;
    there.y = height;
    there.z = point->z;
    me = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
    if (distance <= vec3_distance(me, &there))
        return 1;
    actor_turn_at_rate(actor, &there, 0, ACTOR_ARMOR(actor)->field_10 * ACTOR_SPEED_RAMP(actor));
    actor_speed_scale_add(actor, point, ACTOR_ARMOR(actor)->field_04);
    actor_step_walk_clip(actor, 41, ACTOR_ARMOR(actor)->field_04);
    return 0;
}
