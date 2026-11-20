/* path_step_run 0x1991f8: UNCHECKED (match_check.py: NO MATCH, 71 words differ, ours 131 words, original 132; the
 * barrier kept a branch-likely and the position block's base in v0; without it the branch is plain and the base
 * moves to v1, and one float takes another register; the volatile casts, which went too, held some loads and
 * stores in the original's order; 2026-11-20: was a forced match, its empty asm and three volatile casts dropped
 * by the owner's rule of 2026-11-19).
 * The forced match's notes: the fourth local vector (the scaled velocity stored and
 * read back), the velocity base pointer with volatile zero stores in the near block, to.y from from.y, the clip
 * speed written out twice, and an empty asm keeping the last return's value set at the block's end (so the base
 * takes v0 and the near test is bgezl).
 * Runs the actor toward a path node (at the actor's own height). Within `radius` returns 1 (zeroing the velocity
 * if the stats' turn rate is under 1e-6). Further away: with a turn rate it turns at rate x 3 x speed ramp, raises
 * the ramp, and runs the run clip (0x2a) by min(top speed, distance); without one it sets the velocity straight at
 * the node, top speed per second (verified). Returns 0 while still going. */
#include "npc.h"
#include "attach.h"

int path_step_run(Actor *actor, PathNode *node, float radius)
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
    to.x = node->pos.x;
    to.y = from.y;
    to.z = node->pos.z;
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
        actor_turn_at_rate(actor, &to, 0, stats->turn_rate * 3.0f * ACTOR_SPEED_RAMP(actor));
        actor_speed_scale_add(actor, node, ((Npc *)actor)->stats->run_speed);
        actor_step_run_clip(actor, 42,
                            ((Npc *)actor)->stats->run_speed < dist ? ((Npc *)actor)->stats->run_speed : dist);
        return 0;
    }
    v = &actor->velocity;
    diff.x = to.x - from.x;
    diff.y = to.y - from.y;
    diff.z = to.z - from.z;
    scale = stats->run_speed / dist;
    vel.x = scale * diff.x;
    vel.y = scale * diff.y;
    vel.z = scale * diff.z;
    v->x = vel.x;
    v->y = vel.y;
    v->z = vel.z;
    /* nudge: the empty asm keeps this return's value set at the end of the block, so the
       velocity base takes $v0 as the original's does and the near turn-rate test comes out
       as the original's bgezl. */
    return 0;
}
