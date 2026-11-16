/* actor_follow_step 0x19a2c0: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since the file
 * declares its own gp-relative distances (OWN), copies are member-wise floats into one aligned 8-float scratch
 * reached through a pointer, the two run calls and the shared walk block are separate (the two `goto walk` are
 * needed: with the walk block written out at each site the function is 7 words longer), and the VU0 distance is a
 * local asm helper whose transfer register is tied to the first pointer).
 * One step of a follower toward its leader (`leader` is passed as an int by npc_update). Without a line of sight
 * to the leader it follows the path graph (actor_follow_route_to_actor) and returns 1. In sight: returns 0 when
 * the follower is within max(both radii summed, follow_stand_distance) of the leader; when nearer than
 * follow_move_on_distance it moves only if its own answer to message 0x39 is at least 1 (else returns 0); nearer
 * than follow_walk_distance it walks, from follow_run_distance on it runs, and in between it runs only if the
 * answer is at least 2; returns 1 after a step. The step's radius is the stand distance as computed. The distances
 * are 3D, on VU0 (verified). */
#include "npc.h"
#include "cone.h"
#include "path.h"

OWN(0x410168, float follow_move_on_distance);
OWN(0x41016c, float follow_stand_distance);
OWN(0x410170, float follow_run_distance);
OWN(0x410174, float follow_walk_distance);

/* The distance from *a to *b on VU0 (the boss_vu0_distance_in_place of boss.h), with the transfer register left
 * to the compiler. */
static __inline__ float follow_vu0_distance(RwV3d *a, RwV3d *b)
{
    float r;
    int t;
    __asm__ __volatile__(
        "lqc2 $vf4, 0(%1)\n\t"
        "lqc2 $vf5, 0(%3)\n\t"
        "vsub.xyz $vf5, $vf5, $vf4\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vsqrt Q, $vf4x\n\t"
        "vwaitq\n\t"
        "cfc2 %1, $vi22\n\t"
        "mtc1 %1, %0"
        : "=f"(r), "=r"(t) : "1"(a), "r"(b) : "memory");
    return r;
}

int actor_follow_step(Actor *actor, int a1)
{
    Actor *leader = (Actor *)a1;
    RwV3d goal, there, here, dest;
    float vv[8] __attribute__((aligned(16)));
    float *pa;
    float answer;
    float distance, radius;
    RwV3d *p;

    if (line_of_sight(actor, leader, 1, 0)) {
        p = leader->attach ? actor_target_position(leader->attach) : &leader->pos;
        goal.x = p->x; goal.y = p->y; goal.z = p->z;
        p = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
        there.x = p->x; there.y = p->y; there.z = p->z;
        actor_send_message(actor, 0, MSG_MOVE_SPEED, (int)&answer, 0);
        if (fpu_abs(goal.y - there.y) > 0.1f)
            return 0;
        here.x = there.x; here.y = there.y; here.z = there.z;
        dest.x = goal.x; dest.y = goal.y; dest.z = goal.z;
        pa = vv;
        pa[0] = here.x; pa[1] = here.y; pa[2] = here.z;
        pa[4] = dest.x; pa[5] = dest.y; pa[6] = dest.z;
        distance = follow_vu0_distance((RwV3d *)pa, (RwV3d *)(pa + 4));
        radius = actor->bounding_radius + leader->bounding_radius;
        if (radius < follow_stand_distance)
            radius = follow_stand_distance;
        if (distance <= radius)
            return 0;
        if (distance < follow_move_on_distance) {
            if (answer < 1.0f)
                return 0;
            goto walk;
        }
        if (distance < follow_walk_distance)
            goto walk;
        if (distance < follow_run_distance) {
            if (answer < 2.0f) {
walk:
                path_step_walk(actor, &goal, radius);
                return 1;
            }
            path_step_run(actor, (PathNode *)&goal, radius);
            return 1;
        }
        path_step_run(actor, (PathNode *)&goal, radius);
        return 1;
    }
    actor_follow_route_to_actor(actor, leader);
    return 1;
}
