/* creature_ambush_run 0x11a798: byte for byte the original's (match_check.py: MATCH, 2026-11-17, r071's c4 shape
 * plus an empty asm clobbering $4 before the first path_follow_step, which keeps the original's a0 = s0 copy).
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
    /* nudge: the empty asm writes no instruction; clobbering a0 stops GCC
       from reusing the incoming argument register for the first call and
       deleting the original's copy of self into it. */
    asm volatile("" ::: "$4");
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
    asm volatile("" ::: "memory");
    return;
}
