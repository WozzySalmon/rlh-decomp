/* actor_start_idle 0x198f00: byte for byte the original's (match_check.py: MATCH, 2026-11-17, since the zero vector copy is a static inline helper, which keeps the two component loads and the epilogue's ld ra in the original's order).
 * Starts the idle clip (1, mode 0x11) unless it is playing, and zeroes the actor's
 * per-update movement offset. */
#include "npc.h"

/* The inlined copy keeps the second component load out of the first one's CSE and lets the epilogue's `ld ra` land
 * before it, as in the original. */
static __inline__ void zero_copy(RwV3d *dst, RwV3d *src)
{
    register float xv asm("$f1");

    xv = src->x;
    dst->x = xv;
    dst->y = xv;
    dst->z = src->z;
}

void actor_start_idle(Actor *actor)
{
    RwV3d zero;

    if (actor->anim->clip != 1)
        actor_start_clip(actor, 1, 0x11);
    zero.x = 0.0f;
    zero.z = 0.0f;
    zero.y = 0.0f;
    zero_copy(&actor->velocity, &zero);
}
