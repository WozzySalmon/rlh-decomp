/* actor_step_toward_point 0x198b50: UNCHECKED (match_check.py: NO MATCH, 3 words differ, ours 64 words, original
 * 64; the three scale words that store the y and z products into the block and reload z use v0 where the original
 * uses sp).
 * The forced match's pins and empty asm are gone: the block is a u_long128
 * local filled through a float pointer, which makes its VU0 loads and stores use v0 as the original's do, and
 * keeping the z product in its own local forms it from the value read from the block instead of reloading the
 * direction. The x product is stored back into the block before the y and z products.
 * Sets the actor's per-update movement (velocity, +0xf0) to speed along the unit
 * direction from the actor (or its attachment's position) to the point (verified shape; role inferred). The direction
 * block is the same one actor_turn_toward_point has. */
#include "npc.h"
#include "path.h"

/* The scale half: the three directions are read back out of the block before the products overwrite their slots.
 * The z product is a named local, so it multiplies the value just read instead of a reload of dir->z. The x product
 * goes back into the block before the y and z products, and the velocity's z is read back out of the block. */
static __inline__ void step_scale(RwV3d *vel, float speed, RwV3d *dir, float *t, float *pa)
{
    float px, pz;

    dir->x = t[0];
    dir->y = pa[1];
    px = speed * dir->x;
    vel->x = px;
    pz = speed * pa[2];
    dir->z = pa[2];
    t[0] = px;
    t[1] = speed * dir->y;
    t[2] = pz;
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
    u_long128 t;
    float *pa;
    float dx, dy, dz;

    pa = (float *)&t;
    dx = to->x - pos->x; dy = to->y - pos->y; dz = to->z - pos->z;
    dir->z = dz;
    dir->x = dx;
    dir->y = dy;
    pa[0] = dir->x;
    pa[1] = dir->y;
    pa[2] = dir->z;
    normalize_vu0(pa);
    step_scale(&actor->velocity, speed, dir, pa, pa);
}

void actor_step_toward_point(Actor *actor, RwV3d *point, float speed)
{
    RwV3d d;
    RwV3d *me;

    me = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
    step_toward(&d, point, me, speed, actor);
}
