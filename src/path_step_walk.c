/* path_step_walk 0x199500: walks the actor toward a path node (at the actor's own height; the same as path_step_run but for the walk clip, no x3 and the walk speed in the stats-less case). Within `radius` returns 1 (zeroing the velocity if the stats' turn rate is under 1e-6). Further away: with a turn rate it turns at rate x speed ramp, raises the ramp, and runs the walk clip (0x29) by min(top speed, distance); without one it sets the velocity straight at the node, top speed per second (verified). Returns 0 while still going. */
#include "npc.h"
#include "attach.h"

int path_step_walk(Actor *actor, RwV3d *point, float radius)
{
    RwV3d from, to, diff;
    RwV3d *pos;
    NpcStats *stats;
    float dist, scale, step;

    pos = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
    from.x = pos->x;
    from.y = pos->y;
    from.z = pos->z;
    to.x = point->x;
    to.y = pos->y;
    to.z = point->z;
    dist = vec3_distance(&from, &to);
    if (dist <= radius) {
        if ((double)((Npc *)actor)->stats->turn_rate < 1e-6) {
            actor->velocity.x = 0.0f;
            actor->velocity.y = 0.0f;
            actor->velocity.z = 0.0f;
        }
        return 1;
    }
    stats = ((Npc *)actor)->stats;
    if ((double)stats->turn_rate > 1e-6) {
        actor_turn_at_rate(actor, &to, 0, stats->turn_rate * ACTOR_SPEED_RAMP(actor));
        actor_speed_scale_add(actor, point, ((Npc *)actor)->stats->run_speed);
        step = ((Npc *)actor)->stats->run_speed;
        actor_step_walk_clip(actor, 41, step < dist ? step : dist);
        return 0;
    }
    diff.x = to.x - from.x;
    diff.y = to.y - from.y;
    diff.z = to.z - from.z;
    scale = stats->walk_speed / dist;
    actor->velocity.x = scale * diff.x;
    actor->velocity.y = scale * diff.y;
    actor->velocity.z = scale * diff.z;
    return 0;
}
