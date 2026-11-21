/* boss_far_point_from_target 0x1074f0: byte for byte the original's (match_check.py: MATCH, 2026-11-20, since the
 * final stores are a do-while (0) block of their own, a nudge, in place of the pin and empty asm).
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
    /* nudge: a do-while (0) block of its own (it writes no code) gives the original's
     * registers and keeps the epilogue's loads after the stores (verified by match_check). */
    do { out->x = r->x; out->y = r->y; out->z = r->z; } while (0);
    return out;
}
