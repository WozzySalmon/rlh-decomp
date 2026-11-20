/* path_step_walk 0x199500: UNCHECKED (match_check.py: NO MATCH, 68 words differ, ours 128 words, original 129; the
 * barrier kept a branch-likely and the position block's base in v0; without it the branch is plain and the base
 * moves to v1, and one float takes another register (as path_step_run); the volatile casts, which went too, held
 * some loads and stores in the original's order; 2026-11-20: was a forced match, its empty asm and three volatile
 * casts dropped by the owner's rule of 2026-11-19). The forced match's notes: r153's shape with
 * r158's nudge from
 * path_step_run: the fourth local vector read back, the velocity base pointer with volatile zero stores, an empty
 * asm holding return 0's set at the block's end.
 * Walks the actor toward a path node (at the actor's own height; the same as path_step_run but for the walk clip,
 * no x3 and the walk speed in the stats-less case). Within `radius` returns 1 (zeroing the velocity if the stats'
 * turn rate is under 1e-6). Further away: with a turn rate it turns at rate x speed ramp, raises the ramp, and
 * runs the walk clip (0x29) by min(top speed, distance); without one it sets the velocity straight at the node,
 * top speed per second (verified). Returns 0 while still going. */
#include "npc.h"
#include "attach.h"

int path_step_walk(Actor *actor, RwV3d *point, float radius)
{
    RwV3d from, to, diff;
    RwV3d vel;
    RwV3d *pos;
    NpcStats *stats;
    RwV3d *v;
    float dist, scale;

    pos = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
    from.x = pos->x;
    from.y = pos->y;
    from.z = pos->z;
    to.x = point->x;
    to.y = from.y;
    to.z = point->z;
    dist = vec3_distance(&from, &to);
    if (dist <= radius) {
        if ((double)((Npc *)actor)->stats->turn_rate < 1e-6) {
            v = &actor->velocity;
            *(float *)&v->x = 0.0f;
            *(float *)&v->z = 0.0f;
            *(float *)&v->y = 0.0f;
        }
        return 1;
    }
    stats = ((Npc *)actor)->stats;
    if ((double)stats->turn_rate > 1e-6) {
        actor_turn_at_rate(actor, &to, 0, stats->turn_rate * ACTOR_SPEED_RAMP(actor));
        actor_speed_scale_add(actor, point, ((Npc *)actor)->stats->run_speed);
        actor_step_walk_clip(actor, 41,
                             ((Npc *)actor)->stats->run_speed < dist ? ((Npc *)actor)->stats->run_speed : dist);
        return 0;
    }
    v = &actor->velocity;
    diff.x = to.x - from.x;
    diff.y = to.y - from.y;
    diff.z = to.z - from.z;
    scale = stats->walk_speed / dist;
    vel.x = scale * diff.x;
    vel.y = scale * diff.y;
    vel.z = scale * diff.z;
    v->x = vel.x;
    v->y = vel.y;
    v->z = vel.z;
    return 0;
}
