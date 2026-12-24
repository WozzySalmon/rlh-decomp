/* trigger_test 0x19e2c0: byte for byte the original's (match_check.py: MATCH, 2026-12-24, since the point tested is
 * a variable of its own beside the parameter, and the tests are combined in one expression).
 * Whether `actor` (at `at`, or its own position) meets every test the trigger has: its flags, its region, its
 * sphere and the actor's view cone. Every test is made before they are combined (verified). The sphere is
 * measured from the trigger's own position, the view cone toward its path point when it has one (verified).
 * The body runs only when the trigger has at least one test. */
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
    RwV3d *pos;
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
        /* a variable of its own, not `at` set again: it decides which registers the flags get */
        pos = at ? at : actor->attach ? actor_target_position(actor->attach) : &actor->pos;
        a.x = trigger->pos.x; a.y = trigger->pos.y; a.z = trigger->pos.z;
        b.x = pos->x; b.y = pos->y; b.z = pos->z;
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
        if (by_region)
            in_region = region_contains_point(pos, height, trigger->region) != 0;
        in_sphere = 0;
        if (by_sphere && distance <= trigger->radius)
            in_sphere = 1;
        facing = 0;
        if (by_facing)
            facing = actor_point_in_facing_cone(trigger->facing, actor, &point, 0) != 0;
        r = (!by_flags || flags_ok) && (!by_region || in_region) && (!by_sphere || in_sphere) && (!by_facing || facing);
    }
    return r;
}
