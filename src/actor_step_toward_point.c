/* actor_step_toward_point 0x198b50: UNCHECKED (match_check.py: NO MATCH, 20 words differ, ours 63 words, original 64;
 * the whole head through the VU0 normalise is the original's word for word and every instruction of the scale
 * block is there too, but its schedule and one float register differ (the original reads the direction's x back into
 * $f0 and scales each component in place; ours reads it into $f1), and the original builds the velocity address in
 * $v1 for the y and z stores and reloads its scaled z from the block's slot).
 * Sets the actor's per-update movement (velocity, +0xf0) to speed along the unit direction from the actor (or its
 * attachment's position) to the point (verified shape; role inferred). The direction block is the same one
 * actor_turn_toward_point has: the 16-byte block is filled and read back through a pointer the empty asm launders,
 * so two of its words are stored and loaded off that register as in the original (and the aliasing store makes the
 * compiler reload the direction's z for the block's third word). */
#include "npc.h"
#include "path.h"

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

    __asm__("" : "=r"(pa) : "0"(t));
    dx = to->x - pos->x; dy = to->y - pos->y; dz = to->z - pos->z;
    dir->z = dz;
    dir->x = dx;
    dir->y = dy;
    t[0] = dir->x;
    pa[1] = dir->y;
    pa[2] = dir->z;
    normalize_vu0(pa);
    dir->x = t[0];
    dir->y = pa[1];
    dir->z = pa[2];
    t[0] = speed * dir->x;
    t[1] = speed * dir->y;
    t[2] = speed * dir->z;
    actor->velocity.x = t[0];
    actor->velocity.y = t[1];
    actor->velocity.z = pa[2];
}

void actor_step_toward_point(Actor *actor, RwV3d *point, float speed)
{
    RwV3d d;
    RwV3d *me;

    me = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
    step_toward(&d, point, me, speed, actor);
}
