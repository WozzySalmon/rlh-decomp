/* actor_close_in_on_target 0x199b58: byte for byte the original's (match_check.py: MATCH, 2026-11-21, in plain C:
 * the VU0 distance is written out with maths.h's VU0_DISTANCE_T8 on an aligned float[8] among the locals, every write
 * in bounds; before, it wrote the second point past the end of a 16-byte block).
 * The forced match's notes: the last step and the
 * point ahead read their operands into named float locals before the arithmetic.
 * Closes on a target. With a positive `reach` and the target nearer than it,
 * backs away from it (actor_back_away_step). Otherwise sets the actor's move point (+0x280) to the target's
 * position (mode 2: led ahead by a quarter of the distance along the target's last step, when it moved) and, by
 * mode, turns toward it (0), walks (1, within `radius`) or runs (2); returns that step's result, 0 for another
 * mode. */
#include "npc.h"
#include "attach.h"


/* The point an actor's position is read from; a fresh local at every use, as the original's per-block
 * registers show. */
static __inline__ RwV3d *actor_point(Actor *a)
{
    return a->attach ? actor_target_position(a->attach) : &a->pos;
}

int actor_close_in_on_target(Actor *actor, Actor *target, float radius, float reach, int mode)
{
    RwV3d a, b;                 /* the two points of the reach test; then the target's last step and the point ahead of it */
    float t[8] __attribute__((aligned(16)));
    float vu0_dist;
    RwV3d *mt;
    float px, py, pz, lx, ly, lz;   /* the last step's operands, read out before the three subtractions (verified: the original's block loads them all first) */

    if ((double)reach > 1e-6) {
        {
            RwV3d *p = actor_point(target);
            a.x = p->x; a.y = p->y; a.z = p->z;
        }
        {
            RwV3d *q = actor_point(actor);
            b.x = q->x; b.y = q->y; b.z = q->z;
        }
        VU0_DISTANCE_T8(vu0_dist, t, a, b);
        if (vu0_dist < reach)
            return actor_back_away_step(actor, actor_point(target), reach);
    }
    {
        RwV3d *p = actor_point(target);
        RwV3d *last = &target->last_pos;

        px = p->x;
        py = p->y;
        pz = p->z;
        ly = last->y;
        lx = last->x;
        lz = last->z;
        a.x = px - lx;
        a.y = py - ly;
        a.z = pz - lz;
    }
    if (mode != 2 || vec3_normalize(&a) == 0.0f) {
        RwV3d *p = actor_point(target);
        mt = &ACTOR_MOVE_TARGET(actor);
        mt->x = p->x;
        mt->y = p->y;
        mt->z = p->z;
    } else {
        RwV3d *here = actor_point(actor);
        RwV3d *p;
        float lead;
        float px, py, pz;

        p = actor_point(target);
        lead = vec3_distance(here, p) * 0.25f;
        a.x *= lead;
        a.y *= lead;
        a.z *= lead;
        p = actor_point(target);
        px = p->x;
        py = p->y;
        pz = p->z;
        b.x = px + a.x;
        b.y = py + a.y;
        b.z = pz + a.z;
        mt = &ACTOR_MOVE_TARGET(actor);
        mt->x = b.x;
        mt->y = b.y;
        mt->z = b.z;
    }
    if (mode == 0)
        return actor_turn_toward_point(actor, mt, 0);
    if (mode == 1)
        return path_step_walk(actor, mt, radius);
    if (mode == 2)
        return path_step_run(actor, (PathNode *)mt, radius);
    return 0;
}
