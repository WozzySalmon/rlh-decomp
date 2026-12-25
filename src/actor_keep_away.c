/* actor_keep_away 0x199408: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since a named local
 * for me->y keeps its load before the two point-> fields, with the stores still in x, y, z order).
 * 1 when the actor is at least `distance` from the point (compared at the actor's own height). Otherwise turns it
 * away from the point (rate: the armour record's +0x10 x 3 x the speed ramp), raises its speed ramp by the
 * record's +8, runs the clip 42 at that speed, and returns 0 (verified). */
#include "actor.h"
#include "npc.h"
#include "path.h"

int actor_keep_away(Actor *actor, RwV3d *point, float distance)
{
    RwV3d there;
    RwV3d *me;
    float y;

    me = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
    y = me->y;                          /* the original loads me->y before the two point fields */
    there.x = point->x;
    there.y = y;
    there.z = point->z;
    me = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
    if (distance <= vec3_distance(me, &there))
        return 1;
    actor_turn_at_rate(actor, &there, 1, ACTOR_ARMOR(actor)->turn_rate * 3.0f * ACTOR_SPEED_RAMP(actor));
    actor_speed_scale_add(actor, point, ACTOR_ARMOR(actor)->run_speed);
    actor_step_run_clip(actor, ACTOR_ARMOR(actor)->run_speed, 42);
    return 0;
}
