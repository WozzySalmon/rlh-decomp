/* actor_close_in_on_target 0x199b58: UNCHECKED (match_check.py: NO MATCH, 173 words differ, ours 212 words,
 * original 215; the first vector is reached through other registers where the original copies it to a0 first, and
 * the floats and stack slots after it move (the pattern of npc_distance_at_least); 2026-11-20: was a forced match,
 * its register pin dropped by the owner's rule of 2026-11-19). The forced match's notes: the last step and the
 * point ahead read their operands into named float locals before the arithmetic.
 * Closes on a target. With a positive `reach` and the target nearer than it,
 * backs away from it (actor_back_away_step). Otherwise sets the actor's move point (+0x280) to the target's
 * position (mode 2: led ahead by a quarter of the distance along the target's last step, when it moved) and, by
 * mode, turns toward it (0), walks (1, within `radius`) or runs (2); returns that step's result, 0 for another
 * mode. */
#include "npc.h"
#include "attach.h"

/* The VU0 distance as this file inlines it: one 16-byte-aligned float[8], the operands copied into it through a
 * pinned pointer, so the caller's position copies are read back out of their stack slots, and the stores base off
 * the first vector's address. */
static __inline__ float close_in_distance(RwV3d *a, RwV3d *b)
{
    float v[8] __attribute__((aligned(16)));
    float *pa;
    float r;

    pa = v;
    pa[0] = a->x; pa[1] = a->y; pa[2] = a->z;
    pa[4] = b->x; pa[5] = b->y; pa[6] = b->z;
    __asm__ __volatile__(
        "lqc2 $vf4, 0(%1)\n\t"
        "lqc2 $vf5, 0(%2)\n\t"
        "vsub.xyz $vf5, $vf5, $vf4\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vsqrt Q, $vf4x\n\t"
        "vwaitq\n\t"
        "cfc2 $2, $vi22\n\t"
        "mtc1 $2, %0"
        : "=f"(r) : "r"(pa), "r"(v + 4) : "$2", "memory");
    return r;
}

/* The point an actor's position is read from; a fresh local at every use, as the original's per-block
 * registers show. */
static __inline__ RwV3d *actor_point(Actor *a)
{
    return a->attach ? actor_target_position(a->attach) : &a->pos;
}

int actor_close_in_on_target(Actor *actor, Actor *target, float radius, float reach, int mode)
{
    RwV3d a, b;                 /* the two points of the reach test; then the target's last step and the point ahead of it */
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
        if (close_in_distance(&a, &b) < reach)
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
