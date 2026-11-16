/* actor_move_to_side_of_target 0x199eb8: moves the actor to a point beside the target: the target's position plus
 * `side` (x, z used) turned into the ACTOR's own frame (its forward axis, or the path point's third row when
 * attached). Returns 1 at once if the actor is already nearer the target (flat) than the offset's length;
 * otherwise sets the move point (+0x280) and, by mode, turns toward it (0), walks (1, within `radius`) or runs
 * (2); returns that step's result, 0 for another mode. (verified from the disassembly; the "strafe" role is
 * inferred) */
#include "npc.h"
#include "attach.h"

int actor_move_to_side_of_target(Actor *actor, Actor *target, RwV3d *side, int mode, float radius)
{
    RwV3d t, fwd;
    RwV3d *pos;
    float dx, dz, x, z;

    pos = target->attach ? actor_target_position(target->attach) : &target->pos;
    t = *pos;
    pos = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
    dx = pos->x - t.x;
    dz = pos->z - t.z;
    if (dx * dx + dz * dz < side->x * side->x + side->z * side->z)
        return 1;
    if (actor->attach)
        fwd = *(RwV3d *)((char *)path_point_position(actor->attach) + 0x20);
    else
        fwd = actor->forward;
    x = side->x * fwd.x + side->z * fwd.z;
    z = -side->x * fwd.z + side->z * fwd.x;
    ACTOR_MOVE_TARGET(actor).x = t.x + z;
    ACTOR_MOVE_TARGET(actor).y = t.y + 0.0f;
    ACTOR_MOVE_TARGET(actor).z = t.z + x;
    if (mode == 0)
        return actor_turn_toward_point(actor, &ACTOR_MOVE_TARGET(actor), 0);
    if (mode == 1)
        return path_step_walk(actor, &ACTOR_MOVE_TARGET(actor), radius);
    if (mode == 2)
        return path_step_run(actor, (PathNode *)&ACTOR_MOVE_TARGET(actor), radius);
    return 0;
}
