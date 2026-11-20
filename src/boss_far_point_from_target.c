/* boss_far_point_from_target 0x1074f0: UNCHECKED (match_check.py: NO MATCH, 23 words differ, ours 43 words,
 * original 43; out and target swap s0 and s1 (target's pseudo has the higher allocator priority), and the
 * scheduler moves the epilogue's loads into the last stores (a copy of out in a local, a struct copy and an
 * if/else for the fallback don't fix it); 2026-11-20: was a forced match, its register pin and empty asm dropped
 * by the owner's rule of 2026-11-19). The forced match's notes: boss_ambush_group is the file's own small data,
 * out is pinned to s0, and the empty asm before return keeps the epilogue's loads after the stores.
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
    RwV3d *r;
    RwV3d from, *p;

    p = target->attach ? actor_target_position(target->attach) : &target->pos;
    from.x = p->x; from.y = p->y; from.z = p->z;
    r = path_farthest_clear_point(&from, boss_ambush_group);
    if (!r)
        r = target->attach ? actor_target_position(target->attach) : &target->pos;
    out->x = r->x; out->y = r->y; out->z = r->z;
    return out;
}
