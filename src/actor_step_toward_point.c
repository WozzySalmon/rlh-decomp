/* actor_step_toward_point 0x198b50: UNCHECKED (match_check.py: NO MATCH, 39 words differ, ours 63 words, original
 * 64; the step vector's stack copy and its three stores to the actor are in another order and other slots;
 * 2026-11-20: was a forced match, its empty asm dropped by the owner's rule of 2026-11-19). The forced match's
 * notes: the direction is read back out of the block and scaled into the velocity in one inlined helper, whose x
 * product is held in a local and stored back into the block only after the z product (so it stays in $f0 across
 * the other two multiplies and the z product takes $f3 as the original's) and whose velocity z is read back out of
 * the block's slot.
 * Sets the actor's per-update movement (velocity, +0xf0) to speed along the unit
 * direction from the actor (or its attachment's position) to the point (verified shape; role inferred). The direction
 * block is the same one actor_turn_toward_point has: the 16-byte block is filled and read back through a pointer the
 * empty asm launders, so two of its words are stored and loaded off that register as in the original (and the
 * aliasing store makes the compiler reload the direction's z for the block's third word). */
#include "npc.h"
#include "path.h"

/* The scale half: the three directions are read back out of the block first (the products overwrite the same slots),
 * then the products are scaled into the velocity, the x one kept in $f0 until after the z one and stored back into
 * the block last, and the velocity's z read back out of the block. */
static __inline__ void step_scale(RwV3d *vel, float speed, RwV3d *dir, float *t, float *pa)
{
    float px;

    dir->x = t[0];
    dir->y = pa[1];
    px = speed * dir->x;
    vel->x = px;
    dir->z = pa[2];
    t[1] = speed * dir->y;
    t[2] = speed * dir->z;
    t[0] = px;
    vel->y = t[1];
    vel->z = t[2];
}

static __inline__ void normalize_vu0(float *pa)
{
    __asm__ __volatile__(
        "lqc2 $vf5, 0(%0)\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vrsqrt Q, $vf0w, $vf4x\n\t"
        "vwaitq\n\t"
        "vmulq.xyz $vf5, $vf5, Q\n\t"
        "vnop\n\t"
        "sqc2 $vf5, 0(%0)"
        : : "r"(pa) : "memory");
}

static __inline__ void step_toward(RwV3d *dir, RwV3d *to, RwV3d *pos, float speed, Actor *actor)
{
    float t[4] __attribute__((aligned(16)));
    float *pa;
    float dx, dy, dz;

    pa = t;
    dx = to->x - pos->x; dy = to->y - pos->y; dz = to->z - pos->z;
    dir->z = dz;
    dir->x = dx;
    dir->y = dy;
    t[0] = dir->x;
    pa[1] = dir->y;
    pa[2] = dir->z;
    normalize_vu0(pa);
    step_scale(&actor->velocity, speed, dir, t, pa);
}

void actor_step_toward_point(Actor *actor, RwV3d *point, float speed)
{
    RwV3d d;
    RwV3d *me;

    me = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
    step_toward(&d, point, me, speed, actor);
}
