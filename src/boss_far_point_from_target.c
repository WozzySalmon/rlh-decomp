/* boss_far_point_from_target 0x1074f0: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since
 * boss_ambush_group is the file's own small data, out is pinned to s0 with the call's result in v0, and the empty
 * asm before return keeps the epilogue's loads after the stores).
 * A path point of the ambush group that is clear and farthest from
 * `target`, into `out`; the target's own position when there is none.
 * Returns out (verified). */
#include "boss.h"
#include "creature_update.h"

/* gp-0x7a0c in the original: this file's own small data, so ps2eeas writes
 * one gp-relative load (a plain AT builds the address, two words). */
OWN(0x40f564, int boss_ambush_group);

RwV3d *boss_far_point_from_target(RwV3d *out, Actor *target)
{
    register RwV3d *o asm("$16") = out;   /* the original keeps `out` in s0 and `target` in s1;
                                            `target` has the higher allocator priority, so unpinned
                                            `out` takes s1 (verified with -dg) */
    register RwV3d *r asm("$2");          /* the call's result stays in v0, as the original tests and
                                            copies through v0 with no move */
    RwV3d from, *p;

    p = target->attach ? actor_target_position(target->attach) : &target->pos;
    from.x = p->x; from.y = p->y; from.z = p->z;
    r = path_farthest_clear_point(&from, boss_ambush_group);
    if (!r)
        r = target->attach ? actor_target_position(target->attach) : &target->pos;
    o->x = r->x; o->y = r->y; o->z = r->z;
    asm("");        /* compiler barrier: without it the post-reload scheduler
                       hoists the epilogue loads into these stores and puts
                       v0 = out before the last one (verified) */
    return o;
}
