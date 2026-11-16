/* actor_close_in_on_target 0x199b58: closes on a target. With a positive `reach` and the target nearer than it,
 * backs away from it (actor_back_away_step). Otherwise sets the actor's move point (+0x280) to the target's
 * position (mode 2: led ahead by a quarter of the distance along the target's last step, when it moved) and, by
 * mode, turns toward it (0), walks (1, within `radius`) or runs (2); returns that step's result, 0 for another
 * mode. */
#include "npc.h"
#include "attach.h"

int actor_close_in_on_target(Actor *actor, Actor *target, float radius, float reach, int mode)
{
    RwV3d delta, ahead, here;
    RwV3d *pos;

    if ((double)reach > 1e-6) {
        RwV3d a, b;
        pos = target->attach ? actor_target_position(target->attach) : &target->pos;
        a = *pos;
        pos = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
        b = *pos;
        if (vu0_distance(&a, &b) < reach) {
            pos = target->attach ? actor_target_position(target->attach) : &target->pos;
            return actor_back_away_step(actor, pos, reach);
        }
    }
    pos = target->attach ? actor_target_position(target->attach) : &target->pos;
    delta.x = pos->x - target->last_pos.x;
    delta.y = pos->y - target->last_pos.y;
    delta.z = pos->z - target->last_pos.z;
    if (mode != 2 || vec3_normalize(&delta) == 0.0f) {
        pos = target->attach ? actor_target_position(target->attach) : &target->pos;
        ACTOR_MOVE_TARGET(actor) = *pos;
    } else {
        float lead;

        pos = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
        here = *pos;
        pos = target->attach ? actor_target_position(target->attach) : &target->pos;
        lead = vec3_distance(&here, pos) * 0.25f;
        delta.x *= lead;
        delta.y *= lead;
        delta.z *= lead;
        pos = target->attach ? actor_target_position(target->attach) : &target->pos;
        ahead.x = pos->x + delta.x;
        ahead.y = pos->y + delta.y;
        ahead.z = pos->z + delta.z;
        ACTOR_MOVE_TARGET(actor) = ahead;
    }
    if (mode == 0)
        return actor_turn_toward_point(actor, &ACTOR_MOVE_TARGET(actor), 0);
    if (mode == 1)
        return path_step_walk(actor, &ACTOR_MOVE_TARGET(actor), radius);
    if (mode == 2)
        return path_step_run(actor, (PathNode *)&ACTOR_MOVE_TARGET(actor), radius);
    return 0;
}
