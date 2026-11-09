/* actor_walk_until_distance 0x199710: UNCHECKED (match_check.py: NO MATCH, 21 words differ, ours 58 words, original 59; the
 * original calls actor_speed_scale_add(actor, point, speed) with the point in a1 (the callee ignores it), the header's
 * prototype has two parameters, and with the point passed the matching trial's version of this file is a MATCH: without
 * it the point's loads are scheduled in another order and the tail is one move shorter).
 * 1 when the actor is within `distance` of the point (compared at the actor's own height; verified). Otherwise turns
 * toward it (armour record +0x10 x speed ramp), raises its speed ramp, walks clip 41 at the record's +4 speed, returns 0. */
#include "npc.h"
#include "maths.h"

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
    actor_speed_scale_add(actor, ACTOR_ARMOR(actor)->field_04);
    actor_step_walk_clip(actor, 41, ACTOR_ARMOR(actor)->field_04);
    return 0;
}
