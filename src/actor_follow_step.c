/* actor_follow_step 0x19a2c0: one step of a follower toward its leader (`leader` is passed as an int by npc_update). Without a line of sight to the leader it follows the path graph (actor_follow_route_to_actor) and returns 1. In sight: returns 0 when the follower is within max(both radii summed, follow_stand_distance) of the leader; when nearer than follow_move_on_distance it moves only if its own answer to message 0x39 is at least 1 (else returns 0); nearer than follow_walk_distance it walks, from follow_run_distance on it runs, and in between it runs only if the answer is at least 2; returns 1 after a step. The step's radius is the stand distance as computed. The distances are 3D, on VU0 (verified). */
#include "npc.h"
#include "cone.h"
#include "path.h"

int actor_follow_step(Actor *actor, int a1)
{
    Actor *leader = (Actor *)a1;
    RwV3d goal, there, here;
    float answer;
    float distance, radius;
    RwV3d *p;

    if (!line_of_sight(actor, leader, 1, 0)) {
        actor_follow_route_to_actor(actor, leader);
        return 1;
    }
    p = leader->attach ? actor_target_position(leader->attach) : &leader->pos;
    goal = *p;
    p = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
    there = *p;
    actor_send_message(actor, 0, 0x39, (int)&answer, 0);
    if (fpu_abs(goal.y - there.y) > 0.1f)
        return 0;
    here = there;
    distance = vu0_distance(&here, &goal);
    radius = actor->bounding_radius + leader->bounding_radius;
    if (radius < follow_stand_distance)
        radius = follow_stand_distance;
    if (distance <= radius)
        return 0;
    if (distance < follow_move_on_distance) {
        if (answer < 1.0f)
            return 0;
        path_step_walk(actor, &goal, radius);
    } else if (distance < follow_walk_distance) {
        path_step_walk(actor, &goal, radius);
    } else if (distance < follow_run_distance && answer < 2.0f) {
        path_step_walk(actor, &goal, radius);
    } else {
        path_step_run(actor, (PathNode *)&goal, radius);
    }
    return 1;
}
