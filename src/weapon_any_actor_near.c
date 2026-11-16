/* weapon_any_actor_near 0x14b548: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since the
 * original's VU0 distance operands are one aligned float[8] (the actor's point copied to c, the position to b,
 * both then into the array), and the actor's height is read before the compare so its load fills the branch's
 * delay slot).
 * Whether an actor of the class filter (3 when owner_is_kind7, else 4)
 * is within `radius` of `position`; an actor whose feet are below position is measured from the
 * higher of its feet plus its height and position's height, so a tall one counts level (verified). */
#include "ammo.h"
#include "actor.h"

int weapon_any_actor_near(RwV3d *position, int owner_is_kind7, float radius)
{
    ActorQuery query;
    /* The original's frame, in this order: the actor's point a, a copy c of it, the position copy b, then the VU0
     * distance's operands in one 16-byte-aligned float[8] (c at v[0..2], b at v[4..6]), filled through the
     * pointer pa, which GCC hoists out of the loop (inferred from the words: the stores are sp-relative for v[0]
     * and pa-relative for the rest). */
    RwV3d a, c, b;
    float v[8] __attribute__((aligned(16)));
    float *pa;
    Actor *other;
    int found;

    actor_query_init_ret(&query, 0, position, radius, 360.0f);
    if (owner_is_kind7)
        actor_query_set_filter(&query, 3);
    else
        actor_query_set_filter(&query, 4);
    actor_query_set_options(&query, 1);
    found = 0;
    pa = v;
    while ((other = actor_query_iterate(&query)) != 0 && !found) {
        RwV3d *p = other->attach ? actor_target_position(other->attach) : &other->pos;

        float ground, y, height;   /* height is read before the test: the original's load is in the branch's delay slot */

        a.x = p->x;
        ground = position->y;
        y = p->y;
        a.y = y;
        a.z = p->z;
        height = other->height;
        if (y < ground) {
            float top = y + height;

            a.y = top < ground ? top : ground;
        }
        c.x = a.x; c.y = a.y; c.z = a.z;
        b.x = position->x; b.y = position->y; b.z = position->z;
        v[0] = c.x; pa[1] = c.y; pa[2] = c.z;
        pa[4] = b.x; pa[5] = b.y; pa[6] = b.z;
        {
            float r;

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
            found = r <= radius;
        }
    }
    return found;
}
