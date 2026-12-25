/* actor_step_toward_point 0x198b50: byte for byte the original's (match_check.py: MATCH, 2026-12-23, since the
 * direction, its unit vector and the step go through inline helpers, the unit vector maths.h's inline VU0 helper,
 * with its volatile scratch buffer).
 * Sets the actor's per-update movement (velocity, +0xf0) to speed along the unit
 * direction from the actor (or its attachment's position) to the point (verified shape; role inferred). The direction
 * block is the same one actor_turn_toward_point has. */
#include "npc.h"
#include "path.h"
#include "maths.h"

void actor_step_toward_point(Actor *actor, RwV3d *point, float speed)
{
    RwV3d d;
    RwV3d *me;

    me = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
    sub_vec3(&d, point, me);
    vec3_normalize_inline(&d);
    set_scaled(&actor->velocity, &d, speed);
}
