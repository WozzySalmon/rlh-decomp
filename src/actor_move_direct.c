/* actor_move_direct 0x199ab8: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * 1 when the actor is within `distance` of the point; otherwise steps it straight toward
 * the point by at most its armour record's +4 speed (the distance left if that is less) and returns 0 (inferred
 * from the words; the callee actor_step_toward_point sets the velocity). */
#include "npc.h"
#include "path.h"

int actor_move_direct(Actor *actor, RwV3d *point, float distance)
{
    RwV3d *me;
    float left;
    float speed;

    me = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
    left = vec3_distance(me, point);
    if (left <= distance)
        return 1;
    speed = ACTOR_ARMOR(actor)->walk_speed;
    actor_step_toward_point(actor, point, speed < left ? speed : left);
    return 0;
}
