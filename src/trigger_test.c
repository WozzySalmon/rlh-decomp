/* trigger_test 0x19e2c0: UNCHECKED (match_check.py: NO MATCH, 12 words differ, ours 179 words, original 179;
 * by_flags and flags_ok take s7 and s8 the other way round, and the region call's point is copied into a0 after
 * the height's move to f12, in the jal's delay slot).
 * 2026-11-20: was a forced match, its three register pins dropped by the owner's rule of 2026-11-19. The VU0
 * block is now two u_long128 locals filled through a float pointer, as in npc_distance_at_least, which gives the
 * original's stores and lqc2s without a pin.
 * Whether `actor` (at `at`, or its own position) meets every test the trigger has: its flags, its region, its
 * sphere and the actor's view cone. Every test is made before they are combined (verified). The sphere is
 * measured from the trigger's own position, the view cone toward its path point when it has one (verified).
 * The body runs only when the trigger has at least one test, and the tests' results are combined by one `if` that
 * leaves r at 0. No goto is needed for that. */
#include "actor.h"
#include "cone.h"
#include "trigger.h"
#include "path.h"

#define REGION_TALLEST 1.7f   /* a doubled height over this is used single (known) */

/* The VU0 distance as this file inlines it (verified: the words are the original's): two u_long128 locals,
 * the operands copied into them through a float pointer, so the caller's copies are read back out of their stack
 * slots instead of forwarded, and the stores base off the first vector's address. The asm writes $2 in cfc2
 * without naming it as clobbered, as the original's evidently did, so the pointer takes v0. */
static __inline__ float trigger_distance(RwV3d *a, RwV3d *b)
{
    u_long128 vb, va;
    float *pa, *pb;
    float r;

    pa = (float *)&va;
    pb = (float *)&vb;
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
        : "=f"(r) : "r"(pa), "r"(pb) : "memory");
    return r;
}

int trigger_test(Trigger *trigger, Actor *actor, RwV3d *at)
{
    int by_flags = 0, by_region, by_sphere, by_facing;
    int flags_ok;
    int in_region, in_sphere, facing;
    int r;
    RwV3d point, a, b, *from;
    float distance, height;

    if (trigger->flag_set != TRIGGER_NEVER && trigger->flag_set2 != TRIGGER_NEVER)
        by_flags = trigger->flag_clear != 0;
    by_region = trigger->region != 0;
    by_sphere = trigger->radius > 0.0f;
    by_facing = trigger->facing > 0.0f;
    if (trigger->path_point >= 0)
        from = path_point_by_index(trigger->path_point);
    else
        from = &trigger->pos;
    point.x = from->x;
    point.y = from->y;
    point.z = from->z;
    r = 0;
    if (by_flags || by_region || by_sphere || by_facing) {
        if (!at) {
            at = &actor->pos;
            if (actor->attach)
                at = actor_target_position(actor->attach);
        }
        a.x = trigger->pos.x; a.y = trigger->pos.y; a.z = trigger->pos.z;
        b.x = at->x; b.y = at->y; b.z = at->z;
        distance = trigger_distance(&a, &b);
        height = actor->height + actor->height;
        if (REGION_TALLEST < height)
            height = actor->height;
        flags_ok = 0;
        if (by_flags) {
            if (trigger_get(trigger->flag_set) && trigger_get(trigger->flag_set2))
                flags_ok = !trigger_get(trigger->flag_clear);
        }
        in_region = 0;
        if (by_region) {
            RwV3d *p;
            p = at;
            in_region = region_contains_point(height, p, trigger->region) != 0;
        }
        in_sphere = 0;
        if (by_sphere && distance <= trigger->radius)
            in_sphere = 1;
        facing = 0;
        if (by_facing)
            facing = actor_point_in_facing_cone(trigger->facing, actor, &point, 0) != 0;
        r = 0;   /* the original stores r again here, after the tests' calls (41 words without it) */
        if (!(by_flags && !flags_ok) && !(by_region && !in_region)
            && !(by_sphere && !in_sphere) && !(by_facing && !facing))
            r = 1;
    }
    return r;
}
