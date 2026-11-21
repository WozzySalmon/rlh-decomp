/* trigger_test 0x19e2c0: UNCHECKED (match_check.py: NO MATCH, 2 words differ, ours 179 words, original 179;
 * the last two tests branch on flags_ok/by_flags instead of by_flags/flags_ok (2026-11-21: reading flags_ok first
 * in the flags test put the two long-lived flags in the original's s7 and s8, 12 -> 4; by_flags first, in any of
 * five forms of the combined test, gives the branches but swaps s7 and s8, 10; region_contains_point's point
 * before its height, 4 -> 2)).
 * 2026-11-20: was a forced match, its three register pins dropped by the owner's rule of 2026-11-19.
 * 2026-11-21: the VU0 distance is written out with maths.h's VU0_DISTANCE_T8 on an aligned float[8] among the
 * locals (the same 12 words), so every write is in bounds; before, it wrote the second point past the end of a
 * 16-byte block.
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


int trigger_test(Trigger *trigger, Actor *actor, RwV3d *at)
{
    int by_flags = 0, by_region, by_sphere, by_facing;
    int flags_ok;
    int in_region, in_sphere, facing;
    int r;
    RwV3d point, a, b, *from;
    float t[8] __attribute__((aligned(16)));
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
        VU0_DISTANCE_T8(distance, t, a, b);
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
            in_region = region_contains_point(p, height, trigger->region) != 0;
        }
        in_sphere = 0;
        if (by_sphere && distance <= trigger->radius)
            in_sphere = 1;
        facing = 0;
        if (by_facing)
            facing = actor_point_in_facing_cone(trigger->facing, actor, &point, 0) != 0;
        r = 0;   /* the original stores r again here, after the tests' calls (41 words without it) */
        if (!(!flags_ok && by_flags) && !(by_region && !in_region)
            && !(by_sphere && !in_sphere) && !(by_facing && !facing))
            r = 1;
    }
    return r;
}
