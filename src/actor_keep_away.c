/* actor_keep_away 0x199408: 1 when the actor is at least `distance` from the point (compared at the actor's own height). Otherwise turns it away from the point (rate: the armour record's +0x10 x 3 x the speed ramp), raises its speed ramp by the record's +8, runs the clip 42 at that speed, and returns 0 (verified). */
#include "actor.h"
#include "npc.h"
#include "path.h"

int actor_keep_away(Actor *actor, RwV3d *point, float distance)
{
    RwV3d there;
    RwV3d *me;

    me = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
    there.x = point->x;
    there.y = me->y;
    there.z = point->z;
    me = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
    if (distance <= vec3_distance(me, &there))
        return 1;
    actor_turn_at_rate(actor, &there, 1, ACTOR_ARMOR(actor)->field_10 * 3.0f * ACTOR_SPEED_RAMP(actor));
    actor_speed_scale_add(actor, point, ACTOR_ARMOR(actor)->field_08);
    actor_step_run_clip(actor, 42, ACTOR_ARMOR(actor)->field_08);
    return 0;
}
