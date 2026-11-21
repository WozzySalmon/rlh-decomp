/* path_step_run 0x1991f8: byte for byte the original's (match_check.py: MATCH, 2026-11-20, a shared tail return
 * and the zero stores written in x, y, z order).
 * The scaled velocity is kept in its own vector and read back for the stores; to.y comes from from.y and the
 * clip speed is written out twice. Both return-0 paths share the tail label, which keeps the return value out of
 * the clip call's branch delay slot and gives the near turn-rate test its branch-likely form. The near zero
 * stores are written x, y, z so the compiler emits x, z, y (verified in the disassembly).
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
            *(float *)&v->y = 0.0f;
            *(float *)&v->z = 0.0f;
        }
        return 1;
    }
    stats = ((Npc *)actor)->stats;
    if ((double)stats->turn_rate > 1e-6) {
        actor_turn_at_rate(actor, &to, 0, stats->turn_rate * 3.0f * ACTOR_SPEED_RAMP(actor));
        actor_speed_scale_add(actor, node, ((Npc *)actor)->stats->run_speed);
        actor_step_run_clip(actor, 42,
                            ((Npc *)actor)->stats->run_speed < dist ? ((Npc *)actor)->stats->run_speed : dist);
        goto done;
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
done:
    return 0;
}
