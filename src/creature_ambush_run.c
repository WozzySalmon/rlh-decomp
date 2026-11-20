/* creature_ambush_run 0x11a798: UNCHECKED (match_check.py: NO MATCH, 37 words differ, ours 47 words, original 43;
 * GCC passes the creature to path_follow_step in a0 as it came in where the original copies it there from s0, and
 * the last call is a tail call (j) where the original calls it (jal) and returns; returning creature_ambush_pose's
 * result (both declared int) gives the original's ending and leaves only the copy (33 words off, all from that
 * one-word shift), but needs creature_ambush_pose's own file changed too (inferred); 2026-11-20: was a forced
 * match, its two empty asms dropped by the owner's rule of 2026-11-19). The forced match's notes: r071's c4 shape
 * plus an empty asm clobbering $4 before the first path_follow_step, which keeps the original's a0 = s0 copy.
 * A creature running to its ambush spot:
 * with no target it goes to CREATURE_STATE_IDLE; otherwise it follows its
 * route, drops route flag 0x20000000 and the route node, and on reaching the
 * end of the route runs to its move target, then idles and poses
 * (creature_ambush_pose). Route flag 0x40000000 sends it to
 * CREATURE_STATE_IDLE instead. */
#include "creature_update.h"
#include "path.h"

void creature_ambush_run(Creature *creature)
{
    Actor *self = (Actor *)creature;
    char *data = (char *)self + 0x168;
    Actor *target = ((Creature *)self)->target;

    if (!target)
        goto ambush_end;
    *(Actor **)(data + 0xec) = target;
    if (!path_follow_step(self, 0))
        return;
    ((Creature *)self)->route_flags &= ~0x20000000u;
    ((Creature *)self)->route_node = 0;
    if (((Creature *)self)->route_flags & 0x40000000) {
ambush_end:
        ((Creature *)self)->state = 0xd;
        return;
    }
    if (!path_step_run(self, (PathNode *)&((Creature *)self)->move_target, *(float *)(data + 0x68)))
        return;
    actor_start_idle(self);
    creature_ambush_pose((Creature *)self, target);
    return;
}
